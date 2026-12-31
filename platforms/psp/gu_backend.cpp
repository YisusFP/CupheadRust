#include "native.h"
#include "mug_pose.h"
#include "diagnostic.h"
#include <pspgu.h>
#include <pspkernel.h>
#include <cstdio>
#include <cstring>
#include <pspge.h>
#include <pspdisplay.h>
#include <pspdebug.h>
#include <cmath>
#include <algorithm>
#include <psppower.h>
#include "hud_history.h"
extern bool lab_vfpu;
extern int lab_margin;
extern unsigned lab_tail;
unsigned hud_volatile_kib();
unsigned hud_vram_kib();
namespace perf { unsigned hud_frame_us(); }
void cache_ge_finished();
void psp_player_hold_reserve();
namespace { namespace panel { void init(); } }

namespace {
alignas(64) unsigned commands[65536];
constexpr int frameBytes = 512 * 272 * 2;
constexpr int thirdFrame = 1605632; // gu_assets.cpp comprueba que no pise ninguna hoja.
constexpr float sx = 480.f / 1280.f, sy = 272.f / 720.f;
int drawOffset, shownOffset = frameBytes, queuedOffset = frameBytes, lastBlend;
#include "frame_pacer.h"
pacer::Policy pace;
bool paced=true; // Falso: dos buferes, como antes.
bool levelFrame=false; // El cuadro actual dibujo un nivel. Menus y mapa siguen con dos buferes.
uint32_t drawing_started;
struct Vertex { float u,v; uint32_t color; float x,y,z; };
struct Solid { uint32_t color; float x,y,z; };
uint32_t rgba(SDL_Color c) { return GU_RGBA(c.r,c.g,c.b,c.a); }
// Un punto de 1280x720 con la camara inclinada (gu_tilt).
void lean(const SDL_Renderer* r,float& x,float& y){
    const float dx=x-640.f,dy=y-360.f;
    x=640.f+dx*r->tilt_c-dy*r->tilt_s;
    y=360.f+dx*r->tilt_s+dy*r->tilt_c;
}

void blend(SDL_BlendMode m) {
    if (m == lastBlend) return;
    lastBlend = m;
    if (m == SDL_BLENDMODE_NONE) sceGuDisable(GU_BLEND);
    else {
        sceGuEnable(GU_BLEND);
        // MOD y SCREEN no miran el alfa (la miel de la abeja). Factor 0 de origen: el color del destino.
        if (m == SDL_BLENDMODE_MOD) sceGuBlendFunc(GU_ADD,GU_OTHER_COLOR,GU_FIX,0,0);                             // s*d
        else if (m == SDL_BLENDMODE_SCREEN) sceGuBlendFunc(GU_ADD,GU_FIX,GU_ONE_MINUS_OTHER_COLOR,0xffffff,0); // s+d*(1-s)
        else sceGuBlendFunc(GU_ADD,GU_SRC_ALPHA,m == SDL_BLENDMODE_ADD ? GU_FIX : GU_ONE_MINUS_SRC_ALPHA,0,0xffffff);
    }
}
// sceGuStart vuelve a poner el bufer que cree sceGu. El turno de los tres se lleva aqui.
void start_list(){
    sceGuStart(GU_DIRECT,commands);
    sceGuDrawBufferList(GU_PSM_5650,(void*)(intptr_t)drawOffset,512);
}
void flip(int offset,int when){
    sceDisplaySetFrameBuf(static_cast<unsigned char*>(sceGeEdramGetAddr())+offset,512,PSP_DISPLAY_PIXEL_FORMAT_565,when);
}
void submit_pending();
void finish() {
    submit_pending();
    sceGuFinish();
    perf::Timer wait(perf::frame.gpu);
    if(sceGuSync(GU_SYNC_FINISH,GU_SYNC_WHAT_DONE)==0)cache_ge_finished();
}
void room() {
    if (sceGuCheckList() > (int)sizeof(commands)-2048) gu_flush();
}
}

#include "occlusion.h"
namespace {void submit_pending(){if(occ::mode==occ::Group && !occ::emitting)occ::flush();}}
bool gu_culling(){return occ::enabled;}
void gu_toggle_culling(){occ::enabled=!occ::enabled;}
// Para fondos hechos de muchos trozos: mientras dure, los sprites pequenos tampoco parten el grupo.
void gu_group_hold(bool on){occ::held=on;}
void gu_world_begin(bool layered){
    occ::itemCount=occ::pointCount=0;
    occ::mode=occ::enabled && !layered?occ::Group:occ::Off;
    occ::held=false;
}
void gu_hold_group(bool on){occ::held=on;}
void gu_world_end(){
    levelFrame=true;
    if(occ::mode!=occ::Group)return;
    occ::flush();
    occ::mode=occ::Off;
    invalidate_texture_binding(); // La ultima hoja pedida pudo no llegar al GE.
}
void gu_kick(){submit_pending();}
void gu_bind(const SDL_Texture* t,const void* image,const uint32_t* palette){
    if(occ::mode==occ::Group){
        static unsigned serial=0;
        occ::current={image,palette,t->cover,t->tw,t->th,++serial};
        return;
    }
    sceGuClutLoad(32,palette);
    sceGuTexImage(0,t->tw,t->th,t->tw,image);
}
// Decorado por capas: gu_layers_begin, gu_layers_mark(pieza) antes de cada dibujo, gu_layers_solve y,
// en su turno, gu_layers_draw(pieza). Si no cabe, solve devuelve false y se dibuja como siempre.
bool gu_layers_begin(){
    if(!occ::enabled)return false;
    occ::mode=occ::Record;
    occ::itemCount=occ::pointCount=occ::cursor=0;
    occ::full=false;
    return true;
}
void gu_layers_mark(int id){occ::layerId=id;}
// Al cargar: gu_bake_open, y por cada pieza girada gu_bake_begin, dibujarla suelta y gu_bake_end.
void gu_bake_close(){occ::drop_baked();}
bool gu_bake_open(int count){
    using namespace occ;
    drop_baked();
    if(count<=0 || !coverSerial_ready())return false;
    const unsigned bytes=count*sizeof(Baked);
    if(sceKernelMaxFreeMemSize()<bytes+1024*1024)return false; // Sin esto solo se pierde velocidad.
    bakedBlock=sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER,"gu_turned",PSP_SMEM_Low,bytes,nullptr);
    if(bakedBlock<0)return false;
    bakedRows=static_cast<Baked*>(sceKernelGetBlockHeadAddr(bakedBlock));
    bakedRoom=bakedRows?count:0;
    return bakedRoom>0;
}
void gu_bake_begin(int id){
    occ::mode=occ::Record;
    occ::itemCount=occ::pointCount=0;
    occ::layerId=id;
    occ::full=false;
}
void gu_bake_end(){
    using namespace occ;
    mode=Off;
    if(itemCount==1 && items[0].kind==Rotated)bake(items[0],cover_load(items[0].tex));
    itemCount=pointCount=0;
}
bool gu_layers_solve(){
    occ::mode=occ::Off;
    if(occ::full)return false;
    occ::solve();
    return true;
}
void gu_layers_draw(int id){
    using namespace occ;
    for(;cursor<itemCount && items[cursor].id<=id;++cursor){
        const auto& it=items[cursor];
        if(it.id!=id || it.vis==-2)continue;
        room();
        if(cache_bind(it.tex,it.top,it.bottom))emit(it);
    }
}

// During loading gu_present has completed sceGuSync and the next gu_begin
// waits for the presenter. Reuse list storage instead of reserving more RAM.
unsigned char* loading_storage() {
    static_assert(sizeof(commands)>=249772);
    return reinterpret_cast<unsigned char*>(commands);
}
// La pantalla de carga alterna los dos primeros buferes. Empieza en uno que no se este viendo.
int& loading_draw_offset() {
    if(pace.ahead){
        sceDisplayWaitVblankStart();
        shownOffset=queuedOffset;
        pace.ahead=false;
    }
    drawOffset=shownOffset==0?frameBytes:0;
    return drawOffset;
}
void loading_flip() {
    sceDisplayWaitVblankStart();
    flip(drawOffset,PSP_DISPLAY_SETBUF_IMMEDIATE);
    shownOffset=queuedOffset=drawOffset;
    drawOffset=drawOffset==0?frameBytes:0;
}

namespace {
bool nearest_filter = false;
void apply_texture_filter() {
    const int filter = nearest_filter ? GU_NEAREST : GU_LINEAR;
    sceGuTexFilter(filter,filter);
}
}
bool gu_nearest_filter() { return nearest_filter; }
void gu_toggle_filter() { nearest_filter = !nearest_filter; }

#include "hud_trial.h"
#include "film_grain.h"
void gu_init() {
    hud_trial::init();
    psp_player_hold_reserve();
    pspDebugScreenInitEx(sceGeEdramGetAddr(), PSP_DISPLAY_PIXEL_FORMAT_565, 0);
    sceGuInit();
    panel::init();
    sceGuStart(GU_DIRECT,commands);
    sceGuDrawBuffer(GU_PSM_5650,nullptr,512);
    sceGuDispBuffer(480,272,(void*)frameBytes,512);
    sceGuOffset(2048-240,2048-136);
    sceGuViewport(2048,2048,480,272);
    sceGuScissor(0,0,480,272);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuDisable(GU_CULL_FACE);
    sceGuDisable(GU_DEPTH_TEST);
    sceGuDepthMask(GU_TRUE);
    sceGuEnable(GU_TEXTURE_2D);
    sceGuTexMode(GU_PSM_T8,0,0,GU_TRUE);
    sceGuClutMode(GU_PSM_8888,0,0xff,0);
    apply_texture_filter();
    sceGuTexWrap(GU_CLAMP,GU_CLAMP);
    sceGuTexFunc(GU_TFX_MODULATE,GU_TCC_RGBA);
    sceGuShadeModel(GU_SMOOTH); // Los colores de los vertices se mezclan (las luces de Djimmi). Los sprites no cambian.
    sceGuClearColor(0xff000000);
    sceGuClear(GU_COLOR_BUFFER_BIT);
    finish();
    film_grain::load();
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);
}

void gu_begin() {
    drawing_started=sceKernelGetSystemTimeLow();
    start_list();
    apply_texture_filter();
    lastBlend = -1;
    cache_frame();
}
void gu_flush() {
    finish();
    start_list();
}
void gu_tilt(SDL_Renderer* r,float degrees){
    const float a=degrees*0.01745329252f;
    r->tilt=degrees;
    r->tilt_c=degrees?cosf(a):1.f;
    r->tilt_s=degrees?sinf(a):0.f;
}
namespace {
#include "performance_panel.h"
bool first_sample;
uint32_t sample_start,frames,draw_total,swap_total;
bool last_sync;

struct Sample { unsigned level, duration, frames, ticks, draw, swap; };
constexpr unsigned capacity=120;
Sample samples[capacity];
unsigned recorded, ticks, stage;
void save_samples(){
    if(!recorded)return;
    FILE *out=std::fopen("fps-gu.csv","w");
    if(!out)return;
    std::fputs("level,interval_us,frames,ticks,draw_us_total,swap_us_total\n",out);
    for(unsigned i=recorded>capacity?recorded-capacity:0;i<recorded;++i){
        const Sample &s=samples[i%capacity];
        std::fprintf(out,"%u,%u,%u,%u,%u,%u\n",s.level,s.duration,s.frames,s.ticks,s.draw,s.swap);
    }
    std::fclose(out);
}
void sample_metrics(bool sync, uint32_t draw_us, uint32_t swap_start){
    const uint32_t now=sceKernelGetSystemTimeLow();
    if(first_sample || last_sync!=sync){
        first_sample=false;
        last_sync=sync;
        sample_start=now;
        ticks=0;
        frames=draw_total=swap_total=0;

        return;
    }
    const uint32_t duration=now-sample_start;
    ++frames;
    draw_total+=draw_us;
    swap_total+=now-swap_start;
    if(duration>=500000){
        if(!sync) samples[recorded++%capacity]={stage,duration,frames,ticks,draw_total,swap_total};
        ticks=frames=draw_total=swap_total=0;
        sample_start=now;
    }
}
}
void gu_count_tick(unsigned level){stage=level; ++ticks;}
unsigned gu_panel_mode(){return panel::mode;}
void gu_toggle_stats(){
    panel::mode=(panel::mode+1)%4;
    panel::reset();
    frames=0;
    first_sample=true;
}
void hud_new_attempt(){
    panel::attempt={};
    panel::reset();
    panel::skip=true;
    first_sample=true;
}
void hud_pause_frame(bool summary){
    panel::paused=true;
    panel::summary=summary;
    first_sample=true;
}
#ifdef CUPHEAD_LIVE
#include <pspiofilemgr.h>
#include <cstring>
namespace live_pad {
static unsigned shotId,shotAttempt,shotTick,shotChecksum;
static int recFd=-1;
static unsigned recId=0,recEvery=2,recCounter=0,recFrames=0,recBytes=0,recStartUs=0,recSkipped=0;
static constexpr unsigned recMaxFrames=1800;
void request_tick(unsigned attempt,unsigned tick,unsigned checksum){
    shotId=tick;shotAttempt=attempt;shotTick=tick;shotChecksum=checksum;
}
void request_shot(unsigned id){shotId=id;}
static bool write_all(int fd,const void* data,int len){
    const auto* p=static_cast<const unsigned char*>(data);
    int done=0;
    while(done<len){
        const int n=sceIoWrite(fd,p+done,len-done);
        if(n<=0)return false;
        done+=n;
    }
    return true;
}
static void finish_rec(bool error){
    if(recFd<0)return;
    const int fd=recFd;
    recFd=-1;
    const bool closed=sceIoClose(fd)>=0;
    const unsigned elapsed=perf::now()-recStartUs;
    std::printf("CHREC,%04X,%s,%u,%u,%u\n",recId,(!error && closed)?"STOP":"ERROR",
                recFrames,recBytes,elapsed);
    std::fflush(stdout);
    recId=recFrames=recBytes=recCounter=recSkipped=0;
}
void stop_rec(){finish_rec(false);}
void request_rec(unsigned id,unsigned every){
    if(recFd>=0)finish_rec(false);
    recEvery=every?every:1;
    recId=id;
    recCounter=recFrames=recBytes=recSkipped=0;
    recStartUs=perf::now();
    char path[64];
    std::snprintf(path,sizeof path,"host0:/rec_%04X.crec",id);
    const int fd=sceIoOpen(path,PSP_O_WRONLY|PSP_O_CREAT|PSP_O_TRUNC,0666);
    if(fd<0){
        std::printf("CHREC,%04X,ERROR,0,0,0\n",id);
        std::fflush(stdout);
        return;
    }
    const unsigned hdr[4]={0x43455243u,480u,272u,recEvery}; // "CREC" LE
    if(!write_all(fd,hdr,sizeof hdr)){
        sceIoClose(fd);
        std::printf("CHREC,%04X,ERROR,0,0,0\n",id);
        std::fflush(stdout);
        return;
    }
    recFd=fd;
    recBytes=sizeof hdr;
    std::printf("CHREC,%04X,START,%u,%u\n",id,recEvery,recStartUs);
    std::fflush(stdout);
}
static void rec_frame(){
    if(recFd<0)return;
    if((recCounter++%recEvery)!=0){++recSkipped;return;}
    constexpr int bytes=480*272*2;
    static_assert(sizeof(commands)>=bytes);
        const unsigned now=perf::now();
    auto* dst=reinterpret_cast<unsigned char*>(commands);
    const auto* src=reinterpret_cast<const unsigned char*>(
        reinterpret_cast<uintptr_t>(sceGeEdramGetAddr())|0x40000000u)+drawOffset;
    for(int y=0;y<272;++y)std::memcpy(dst+y*960,src+y*1024,960);
    const unsigned fhdr[4]={recFrames,now,recSkipped,unsigned(bytes)};
    if(!write_all(recFd,fhdr,sizeof fhdr) || !write_all(recFd,dst,bytes)){
        finish_rec(true);
        return;
    }
    recBytes+=sizeof fhdr+bytes;
    ++recFrames;
    recSkipped=0;
    if(recFrames>=recMaxFrames)finish_rec(false);
}
static void capture(){
    const unsigned start=perf::now();
    const unsigned id=shotId;
    shotId=0;
    // GU is finished. Reuse command memory until the next sceGuStart.
    constexpr int bytes=480*272*2;
    static_assert(sizeof(commands)>=bytes);
    bool ok=false;
    {
        auto* dst=reinterpret_cast<unsigned char*>(commands);
        const auto* src=reinterpret_cast<const unsigned char*>(
            reinterpret_cast<uintptr_t>(sceGeEdramGetAddr())|0x40000000u)+drawOffset;
        for(int y=0;y<272;++y)std::memcpy(dst+y*960,src+y*1024,960);
        char path[64];
        std::snprintf(path,sizeof path,"host0:/shot_%04X.raw",id);
        const int fd=sceIoOpen(path,PSP_O_WRONLY|PSP_O_CREAT|PSP_O_TRUNC,0666);
        if(fd>=0){
            int done=0;
            while(done<bytes){
                const int n=sceIoWrite(fd,dst+done,bytes-done);
                if(n<=0)break;
                done+=n;
            }
            ok=sceIoClose(fd)>=0 && done==bytes;
        }
    }
    if(shotTick){
        std::printf("CHTICK,%04X,%s,%u,%u,%u,%u,%08X\n",id,ok?"OK":"ERROR",start,
                    perf::now()-start,shotAttempt,shotTick,shotChecksum);
        shotTick=0;
    }else std::printf("CHSHOT,%04X,%s,%u,%u\n",id,ok?"OK":"ERROR",start,perf::now()-start);
    std::fflush(stdout);
}
}
#endif
// Deja el cuadro en pantalla (o en cola) y elige donde dibujar el siguiente.
static void present_frame(bool sync,bool playing){
    const unsigned entered=sceDisplayGetVcount();
    if(pace.ahead && (!sync || !playing || !paced)){
        // Vaciar la cola antes de volver a dos buferes.
        if(entered<pace.queued)sceDisplayWaitVblankStart();
        shownOffset=queuedOffset;
        pace.ahead=false;
    }
    if(!pace.ahead && sync && playing && paced && pace.late(entered) && entered-pace.queued<4){
        pace.ahead=true;
        pace.easy=0;
    }
    if(!pace.ahead){
        if(sync)sceDisplayWaitVblankStart();
        flip(drawOffset,PSP_DISPLAY_SETBUF_IMMEDIATE);
        pace.show(sceDisplayGetVcount());
        const int hidden=shownOffset;
        shownOffset=queuedOffset=drawOffset;
        drawOffset=hidden==thirdFrame?(shownOffset==0?frameBytes:0):hidden;
        return;
    }
    // Si el cuadro anterior aun espera su refresco, el bufer visible y el de la cola siguen ocupados.
    const unsigned start=sceKernelGetSystemTimeLow();
    if(entered<pace.queued)sceDisplayWaitVblankStart();
    const unsigned waited=entered<pace.queued?sceKernelGetSystemTimeLow()-start:0;
    shownOffset=queuedOffset;
    flip(drawOffset,PSP_DISPLAY_SETBUF_NEXTFRAME);
    queuedOffset=drawOffset;
    pace.show(sceDisplayGetVcount()+1);
    // Libre: el que no se ve ni espera.
    drawOffset=0+frameBytes+thirdFrame-shownOffset-queuedOffset;
    pace.waited(waited);
    if(!pace.ahead){
        sceDisplayWaitVblankStart();
        shownOffset=queuedOffset;
        if(drawOffset==thirdFrame)drawOffset=shownOffset==0?frameBytes:0;
    }
}
unsigned gu_paced_elapsed(unsigned measured){return paced?pace.elapsed(measured):measured;}
bool gu_pacing(){return paced;}
void gu_toggle_pacing(){paced=!paced;}
void gu_present(const char* menu, const char* stats, bool sync) {
    if(!menu){gu_film_grain();PERF_PROF(PROF_PANEL);panel::render();}
    film_grain::drawn=false;
    finish();
    const uint32_t draw_us=sceKernelGetSystemTimeLow()-drawing_started;
    pspDebugScreenSetOffset(drawOffset);
    if (menu || stats) {
        pspDebugScreenSetBackColor(0xff16131c);
        pspDebugScreenSetTextColor(0xffabdeff);
        if (menu) { pspDebugScreenSetXY(0,0); pspDebugScreenPuts(menu); }

        if (stats) { pspDebugScreenSetXY(0,32); pspDebugScreenPuts(stats); }
    }
#ifdef CUPHEAD_LIVE
    if(live_pad::shotId)live_pad::capture();
    if(live_pad::recFd>=0)live_pad::rec_frame();
#endif
    const uint32_t swap_start=sceKernelGetSystemTimeLow();
    present_frame(sync,levelFrame && !menu);
    levelFrame=false;

    perf::frame.draw=draw_us;
    perf::frame.swap=perf::now()-swap_start;
    if(panel::mode && !panel::paused && !menu)sample_metrics(sync,draw_us,swap_start);
    if(!menu)panel::sample(sync);
}
// Cuadro completo de film.h: 1024 bytes de paleta y 480x272 en swizzle. Va 1:1, sin filtro, y en franjas
// de 32 para que cada una quepa en la cache de texturas del GE.
void gu_film_frame(const unsigned char* data,int alpha){
    if(alpha<=0)return;
    submit_pending();
    room();
    blend(alpha<255?SDL_BLENDMODE_BLEND:SDL_BLENDMODE_NONE);
    sceGuClutLoad(32,data);
    sceGuTexImage(0,512,512,480,data+1024);
    sceGuTexFilter(GU_NEAREST,GU_NEAREST);
    constexpr int strips=15;
    auto* v=(Vertex*)sceGuGetMemory(2*strips*sizeof(Vertex));
    const uint32_t color=0x00ffffffu|(uint32_t(alpha>255?255:alpha)<<24);
    for(int i=0;i<strips;++i){
        const float x=i*32.f;
        v[2*i]={x,0,color,x,0,0};
        v[2*i+1]={x+32,272,color,x+32,272,0};
    }
    ++perf::frame.calls; sceGuDrawArray(GU_SPRITES,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,
                   2*strips,nullptr,v);
    apply_texture_filter();
    invalidate_texture_binding();
}
// Un cuadro de dune_film.h: 480 de ancho desde la fila `top`, `soft` filas en DXT5 y `solid` en DXT1, un texel por
// pixel. `lost` (de 255, cada 8 filas) es lo que oscurece el degradado de Unity, y va en los vertices.
void gu_dune_frame(const unsigned char* data,int top,int soft,int solid,const unsigned char* lost,float shade){
    submit_pending();
    if(sceGuCheckList()>int(sizeof(commands))-32768)gu_flush();
    sceGuTexFilter(GU_NEAREST,GU_NEAREST);
    const int k=int(shade*256);
    const auto light=[&](int row){return (0xff000000u)|unsigned(255-lost[row]*k/256)*0x010101u;};
    constexpr int strips=15,wide=480/strips;
    for(int part=0;part<2;++part){
        const int first=part?soft/8:0,rows=(part?solid:soft)/8;
        blend(part?SDL_BLENDMODE_NONE:SDL_BLENDMODE_BLEND);
        sceGuTexMode(part?GU_PSM_DXT1:GU_PSM_DXT5,0,0,GU_FALSE);
        sceGuTexImage(0,512,256,480,part?data+480*soft:data);
        const int n=strips*(2*(rows+1)+2)-2;
        auto* v=(Vertex*)sceGuGetMemory(n*sizeof(Vertex));
        int i=0;
        for(int s=0;s<strips;++s){
            const float x=float(s*wide);
            for(int r=0;r<=rows;++r){
                const float y=float(top+(first+r)*8);
                const unsigned c=light(first+r);
                if(!r && s){v[i]={x,0,c,x,y,0};++i;}
                v[i++]={x,float(r*8),c,x,y,0};
                v[i++]={x+wide,float(r*8),c,x+wide,y,0};
                if(r==rows && s+1<strips){v[i]=v[i-1];++i;}
            }
        }
        ++perf::frame.calls;
        sceGuDrawArray(GU_TRIANGLE_STRIP,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,n,nullptr,v);
    }
    sceGuTexMode(GU_PSM_T8,0,0,GU_TRUE);
    apply_texture_filter();
    invalidate_texture_binding();
}
// TouchFuzzy: keep the displayed buffer untouched. Prefetch each strip before
// rendering its neighbour so the overlap always contains the original colours.
void gu_pollen_effect(float remaining) {
    submit_pending();
    const float t=std::max(0.f,2.2f-remaining);
    const float amp=std::min(1.f,std::max(0.f,(1.7f-t)*2.f));
    const float phase=std::sin(t*8.f)*15.f*(272.f/1080.f)*amp; // amount va en pixeles de 1080 lineas
    const float blur=std::min(1.f,remaining)*0.48f;
    if(sceGuCheckList()>int(sizeof(commands))-24576)gu_flush();
    auto* base=static_cast<unsigned char*>(sceGeEdramGetAddr());
    auto* src=base+drawOffset;
    auto* scratch=base+1920*1024;
    auto first=[](int y){return std::max(0,std::min(208,y-8));};
    auto copy=[&](int y,int slot){
        sceGuCopyImage(GU_PSM_5650,0,first(y),480,64,512,src,0,0,512,scratch+slot*65536);
        sceGuTexSync();
    };
    sceGuEnable(GU_TEXTURE_2D);
    sceGuTexMode(GU_PSM_5650,0,0,GU_FALSE);
    sceGuTexFilter(GU_LINEAR,GU_LINEAR);
    sceGuTexFunc(GU_TFX_REPLACE,GU_TCC_RGB);
    sceGuEnable(GU_BLEND);
    copy(0,0);
    int slot=0;
    for(int y=0;y<272;y+=48,slot^=1){
        int end=std::min(y+48,272);
        if(end<272)copy(end,slot^1);
        sceGuTexImage(0,512,64,512,scratch+slot*65536);
        sceGuTexFlush();
        for(int ch=0;ch<3;++ch){
            unsigned mask=0xffu<<(8*ch);
            sceGuBlendFunc(GU_ADD,GU_FIX,GU_FIX,mask,0xffffff^mask);
            float shift=(ch==0?phase:ch==1?phase*.5f:-phase)+blur;
            float v=float(y-first(y))+shift;
#ifdef CUPHEAD_PSP_OPT
            // Narrow strips improve texture cache locality on the GE.
            constexpr int n=2*(480/32);
            auto* strip=static_cast<Vertex*>(sceGuGetMemory(n*sizeof(Vertex)));
            for(int i=0;i<n;i+=2){
                float x=float(i*16);
                strip[i]={x,v,0xffffffff,x,float(y),0.f};
                strip[i+1]={x+32,v+float(end-y),0xffffffff,x+32,float(end),0.f};
            }
            sceGuDrawArray(GU_SPRITES,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,n,nullptr,strip);
#else
            auto* p=static_cast<Vertex*>(sceGuGetMemory(2*sizeof(Vertex)));
            p[0]={0.f,v,0xffffffff,0.f,float(y),0.f};
            p[1]={480.f,v+float(end-y),0xffffffff,480.f,float(end),0.f};
            sceGuDrawArray(GU_SPRITES,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,2,nullptr,p);
#endif
            ++perf::frame.calls;
        }
    }
    sceGuTexMode(GU_PSM_T8,0,0,GU_TRUE);
    sceGuTexFunc(GU_TFX_MODULATE,GU_TCC_RGBA);
    apply_texture_filter();
    lastBlend=-1;
    blend(SDL_BLENDMODE_BLEND);
}

void gu_stop() { sceGuTerm(); save_samples(); }

int SDL_RenderClear(SDL_Renderer* r) {
    if(occ::mode==occ::Group){
        occ::flush();
        occ::add(occ::Clear,0,0,480,272,rgba(r->color),SDL_BLENDMODE_NONE,{});
        return 0;
    }
    sceGuClearColor(rgba(r->color));
    sceGuClear(GU_COLOR_BUFFER_BIT);
    return 0;
}

static int solid(SDL_Renderer* r,float x,float y,float x2,float y2,int kind) {
    PERF_PROF(PROF_PRIM);
    if(r->tilt && kind==GU_LINES){lean(r,x,y);lean(r,x2,y2);}
    if(occ::mode==occ::Group){
        const bool wait=kind==GU_SPRITES && occ::wide(x*sx,y*sy,x2*sx,y2*sy);
        if(!wait || !occ::room_for(0))occ::flush();
        if(wait){
            occ::add(occ::Flat,x*sx,y*sy,x2*sx,y2*sy,rgba(r->color),r->mode,{});
            return 0;
        }
    }
    room();
    blend(r->mode);
    sceGuDisable(GU_TEXTURE_2D);
    auto v = (Solid*)sceGuGetMemory(2*sizeof(Solid));
    v[0] = {rgba(r->color),x*sx,y*sy,0};
    v[1] = {rgba(r->color),x2*sx,y2*sy,0};
    ++perf::frame.calls; sceGuDrawArray(kind,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,2,nullptr,v);
    sceGuEnable(GU_TEXTURE_2D);
    return 0;
}

// Como en SDL, el color sale de los vertices y no del que tenga puesto la textura.
static int textured_triangles(const SDL_Renderer* r,SDL_Texture* t,const SDL_Vertex* v,int n){
    constexpr int most=900; // Por lote: caben en la lista aunque este recien empezada.
    const float us=t->w*t->u_scale,vs=t->h*t->v_scale;
    float top=1.f,low=0.f;
    for(int i=0;i<n;++i){top=std::min(top,v[i].tex_coord.y);low=std::max(low,v[i].tex_coord.y);}
    for(int at=0;at<n;at+=most){
        const int part=std::min(most,n-at);
        if(sceGuCheckList()>int(sizeof(commands)-2048-part*sizeof(Vertex)))gu_flush();
        if(!cache_bind(t,int(top*vs),int(low*vs)+1))return -1;
        if(occ::mode==occ::Group)occ::direct(true);
        blend(t->mode);
        auto* out=(Vertex*)sceGuGetMemory(part*sizeof(Vertex));
        for(int i=0;i<part;++i){
            auto a=v[at+i];
            if(r->tilt)lean(r,a.position.x,a.position.y);
            out[i]={a.tex_coord.x*us,a.tex_coord.y*vs,rgba(a.color),a.position.x*sx,a.position.y*sy,0};
        }
        ++perf::frame.calls;
        sceGuDrawArray(GU_TRIANGLES,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,part,nullptr,out);
    }
    return 0;
}

int SDL_RenderGeometry(SDL_Renderer*r,SDL_Texture*t,const SDL_Vertex*v,int n,const int*idx,int) {
    const bool quad=n==4 && idx;
    if(n<3 || (!quad && (idx || n%3))) return -1;
    PERF_PROF(PROF_PRIM);
    if(t)return quad?-1:textured_triangles(r,t,v,n);
    const int count=quad?6:n;
    if(occ::mode==occ::Group)occ::flush();
    if(sceGuCheckList()>int(sizeof(commands)-2048-count*sizeof(Solid)))gu_flush();
    blend(r->mode);
    sceGuDisable(GU_TEXTURE_2D);
    auto out=(Solid*)sceGuGetMemory(count*sizeof(Solid));
    for(int i=0;i<count;i++) { auto a=v[idx?idx[i]:i]; if(r->tilt)lean(r,a.position.x,a.position.y); out[i]={rgba(a.color),a.position.x*sx,a.position.y*sy,0}; }
    ++perf::frame.calls; sceGuDrawArray(GU_TRIANGLES,GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,count,nullptr,out);
    sceGuEnable(GU_TEXTURE_2D);
    return 0;
}

#include "super_shapes.h"

// Cada cuadrilatero va en una tira de cuatro, unidas por triangulos sin area.
void gu_mapped_quads(SDL_Texture* t,const SDL_FPoint* p,int n,const float* map,bool solid){
    if(!t || n<=0)return;
    PERF_PROF(PROF_PRIM);
    const int count=6*n-2;
    if(sceGuCheckList()>int(sizeof(commands)-2048-count*sizeof(Vertex)))gu_flush();
    const float k=t->u_scale,a=map[0]*k,b=map[1]*k,c=map[2]*k,d=map[3]*k,e=map[4]*k,f=map[5]*k;
    float top=1e9f,low=-1e9f;
    for(int j=0;j<4*n;++j){const float v=d*p[j].x+e*p[j].y+f;top=std::min(top,v);low=std::max(low,v);}
    if(!cache_bind(t,std::max(0,int(top)),std::min(512,int(low)+1)))return;
    if(occ::mode==occ::Group)occ::direct(true);
    blend(solid?SDL_BLENDMODE_NONE:SDL_BLENDMODE_BLEND);
    auto* out=(Vertex*)sceGuGetMemory(count*sizeof(Vertex));
    int i=0;
    for(int q=0;q<n;++q,p+=4){
        for(int j:{0,1,3,2}){
            const float x=p[j].x,y=p[j].y;
            const Vertex v={a*x+b*y+c,d*x+e*y+f,0xffffffff,x*sx,y*sy,0};
            out[i++]=v;
            if((!j && q) || (j==2 && q+1<n))out[i++]=v;
        }
    }
    ++perf::frame.calls;
    sceGuDrawArray(GU_TRIANGLE_STRIP,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,count,nullptr,out);
}

// Un sprite sin girar con una rejilla de luces de 6x4 celdas (pack_djimmi.py): 128 es la luz normal y `shade` dice
// cuanto se nota. Sustituye a dibujar encima la copia en sombra, que costaba otra hoja y otra pasada.
void gu_lamp_sprite(SDL_Texture* t,const SDL_Rect& src,const SDL_FRect& dst,const Uint8* lamp,float shade){
    constexpr int cols=6,rows=4;
    if(!t || dst.x>=1280 || dst.y>=720 || dst.x+dst.w<=0 || dst.y+dst.h<=0)return;
    int low=255,high=0;
    for(int i=0;i<(cols+1)*(rows+1);++i){low=std::min<int>(low,lamp[i]);high=std::max<int>(high,lamp[i]);}
    const int k=shade<=0?0:shade>=1?256:int(shade*256);
    const auto level=[&](int v){return std::min(255,255+((v-128)*2*k)/256);};
    if(high-low<=4 || k<4){ // La misma luz en todo: un rectangulo de siempre, que ademas tapa lo de atras.
        const Uint8 c=Uint8(level((low+high)/2));
        const SDL_Color old=t->color;
        t->color={c,c,c,old.a};
        SDL_Renderer plain{};
        SDL_RenderCopyExF(&plain,t,&src,&dst,0,nullptr,SDL_FLIP_NONE);
        t->color=old;
        return;
    }
    PERF_PROF(PROF_PRIM);
    room();
    if(!cache_bind(t,int(src.y*t->v_scale),int((src.y+src.h)*t->v_scale)+1))return;
    if(occ::mode==occ::Group)occ::direct(true);
    blend(t->mode);
    // Una tira por fila, unidas por triangulos sin area.
    constexpr int n=rows*(2*(cols+1)+2)-2;
    auto* out=(Vertex*)sceGuGetMemory(n*sizeof(Vertex));
    const float u0=src.x*t->u_scale,v0=src.y*t->v_scale,du=src.w*t->u_scale/cols,dv=src.h*t->v_scale/rows;
    const float x0=dst.x*sx,y0=dst.y*sy,dx=dst.w*sx/cols,dy=dst.h*sy/rows;
    const auto corner=[&](int c,int r)->Vertex{
        const unsigned l=unsigned(level(lamp[r*(cols+1)+c]));
        return {u0+c*du,v0+r*dv,(unsigned(t->color.a)<<24)|l*0x010101u,x0+c*dx,y0+r*dy,0};
    };
    int i=0;
    for(int r=0;r<rows;++r){
        if(r)out[i++]=corner(0,r);
        for(int c=0;c<=cols;++c){out[i++]=corner(c,r);out[i++]=corner(c,r+1);}
        if(r+1<rows)out[i++]=corner(cols,r+1);
    }
    ++perf::frame.calls;
    sceGuDrawArray(GU_TRIANGLE_STRIP,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,n,nullptr,out);
}

void gu_shaded_grid(SDL_Renderer* r,SDL_Texture* t,const SDL_Rect& src,const SDL_FRect& dst,float angle,const SDL_FPoint& pivot,
                    int cols,int rows,const float* knots,const Uint8 (*span)[2],const Uint32* color){
    if(!t)return;
    PERF_PROF(PROF_PRIM);
    const float a=angle*0.01745329252f,ca=angle?cosf(a):1.f,sa=angle?sinf(a):0.f;
    const float x0=dst.x+r->ox+pivot.x,y0=dst.y+r->oy+pivot.y;
    // Solo las filas que se ven.
    const auto place=[&](float u,float v)->SDL_FPoint{
        const float x=u*dst.w-pivot.x,y=v*dst.h-pivot.y;
        return {x0+x*ca-y*sa,y0+x*sa+y*ca};
    };
    const auto seen=[&](int k){
        const float a=float(span[k][0])/cols,b=float(span[k][1])/cols;
        const SDL_FPoint p[]={place(a,knots[k]),place(b,knots[k]),place(a,knots[k+1]),place(b,knots[k+1])};
        unsigned outside=15;
        for(const auto& q:p)outside&=unsigned(q.x<0)|unsigned(q.x>1280)<<1|unsigned(q.y<0)<<2|unsigned(q.y>720)<<3;
        return !outside;
    };
    int first=0,last=rows;
    while(first<last && !seen(first))++first;
    while(last>first && !seen(last-1))--last;
    if(first==last)return;
    const float top=src.y*t->v_scale,tall=src.h*t->v_scale;
    int n=-2;
    for(int k=first;k<last;++k)n+=2*(span[k][1]-span[k][0]+1)+2;
    if(sceGuCheckList()>int(sizeof(commands)-2048-n*sizeof(Vertex)))gu_flush();
    if(!cache_bind(t,int(top+tall*knots[first]),int(top+tall*knots[last])+1))return;
    if(occ::mode==occ::Group)occ::direct(true);
    blend(SDL_BLENDMODE_BLEND);
    // Una tira por fila, unidas por triangulos sin area.
    auto* out=(Vertex*)sceGuGetMemory(n*sizeof(Vertex));
    const auto corner=[&](int c,int k)->Vertex{
        const float u=float(c)/cols;
        const SDL_FPoint p=place(u,knots[k]);
        return {(src.x+src.w*u)*t->u_scale,top+tall*knots[k],color[k*(cols+1)+c],p.x*sx,p.y*sy,0};
    };
    int i=0;
    for(int k=first;k<last;++k){
        const int from=span[k][0],to=span[k][1];
        if(k>first)out[i++]=corner(from,k);
        for(int c=from;c<=to;++c){out[i++]=corner(c,k);out[i++]=corner(c,k+1);}
        if(k+1<last)out[i++]=corner(to,k+1);
    }
    ++perf::frame.calls;
    sceGuDrawArray(GU_TRIANGLE_STRIP,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,n,nullptr,out);
}

int SDL_RenderFillRectF(SDL_Renderer* r,const SDL_FRect* d) {
    SDL_FRect q=d?*d:SDL_FRect{0,0,1280,720};
    return solid(r,q.x+r->ox,q.y+r->oy,q.x+q.w+r->ox,q.y+q.h+r->oy,GU_SPRITES);
}
int SDL_RenderDrawLineF(SDL_Renderer* r,float x,float y,float x2,float y2) {
    return solid(r,x,y,x2,y2,GU_LINES);
}

// Draw all horizontal strips of a cutout in a single GU batch.
void gu_draw_strips(SDL_Texture* t,const GuStrip* strips,int n){
    if(!n || n>64)return;
    PERF_PROF(PROF_PRIM);
    if(sceGuCheckList()>(int)sizeof(commands)-8192)gu_flush();
    float top=strips[0].v0,bottom=strips[0].v1;
    for(int i=0;i<n;++i){
        top=std::min(top,std::min(strips[i].v0,strips[i].v1));
        bottom=std::max(bottom,std::max(strips[i].v0,strips[i].v1));
    }
    const int from=int(top*t->v_scale),to=int(bottom*t->v_scale)+1;
    if(occ::mode==occ::Record){
        if(!occ::room_for(2*n)){occ::full=true;return;}
        for(int i=0;i<n;++i){
            const auto&s=strips[i];
            auto* p=occ::points+occ::pointCount+2*i;
            p[0]={s.x0*sx,s.y0*sy,s.u0*t->u_scale,s.v0*t->v_scale,0xffffffff};
            p[1]={s.x1*sx,s.y1*sy,s.u1*t->u_scale,s.v1*t->v_scale,0xffffffff};
        }
        auto& it=occ::add_points(occ::Strips,2*n,SDL_BLENDMODE_BLEND,{});
        it.tex=t;it.top=int16_t(from);it.bottom=int16_t(to);
        return;
    }
    if(!cache_bind(t,from,to))return;
    if(occ::mode==occ::Group)occ::direct(true);
    blend(SDL_BLENDMODE_BLEND);
    auto* out=(Vertex*)sceGuGetMemory(2*n*sizeof(Vertex));
    for(int i=0;i<n;++i){
        const auto&s=strips[i];
        out[2*i]={s.u0*t->u_scale,s.v0*t->v_scale,0xffffffff,s.x0*sx,s.y0*sy,0};
        out[2*i+1]={s.u1*t->u_scale,s.v1*t->v_scale,0xffffffff,s.x1*sx,s.y1*sy,0};
    }
    ++perf::frame.calls; sceGuDrawArray(GU_SPRITES,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,
                   n*2,nullptr,out);
}

int SDL_RenderCopyExF(SDL_Renderer* r,SDL_Texture* t,const SDL_Rect* src,const SDL_FRect* dst,
                      float angle,const SDL_FPoint* center,SDL_RendererFlip flip) {
    if (!t || !t->color.a) return 0;
    PERF_PROF(PROF_PRIM);
    SDL_FRect d = dst ? *dst : SDL_FRect{0,0,1280,720};
    d.x+=r->ox; d.y+=r->oy;
    if (d.w<=0 || d.h<=0) return 0;
    SDL_FPoint turned;
    if(r->zoom!=1.f){
        const float z=r->zoom;
        d={d.x*z,d.y*z,d.w*z,d.h*z};
        if(center){turned={center->x*z,center->y*z};center=&turned;}
    }
    if(r->upside_down){
        d.y=720.f-d.y-d.h;
        flip=SDL_RendererFlip(flip^SDL_FLIP_VERTICAL);
        angle=-angle;
        if(center){turned={center->x,d.h-center->y};center=&turned;}
    }
    if(r->tilt){ // El sprite gira con su pivote, y el pivote con la pantalla.
        const float px=d.x+(center?center->x:d.w*.5f),py=d.y+(center?center->y:d.h*.5f);
        float x=px,y=py;
        lean(r,x,y);
        d.x+=x-px;d.y+=y-py;
        angle+=r->tilt;
    }
    if (!angle && (d.x>=1280 || d.y>=720 || d.x+d.w<=0 || d.y+d.h<=0)) return 0;
    SDL_Rect s = src ? SDL_Rect{t->source ? t->crop.x + src->x : src->x,
                                t->source ? t->crop.y + src->y : src->y, src->w, src->h}
                     : t->crop;
    if (s.w<=0 || s.h<=0) return 0;
    // Reject rotated sprites before cache_bind can decode an entire page.
    // Use the same pivot and vertices as the GU, including off-centre pivots.
    float rx[4],ry[4],ca=1.f,sa=0.f;
    if(angle){
        if(lab_vfpu){
            const float quarterTurns=angle*(1.f/90.f);
            asm volatile("mtv %2, S000\n"
                         "vrot.p C010, S000, [c,s]\n"
                         "mfv %0, S010\n"
                         "mfv %1, S011\n":"=r"(ca),"=r"(sa):"r"(quarterTurns));
        } else {
#ifdef CUPHEAD_PSP_OPT
            // Repeated Spread volleys share angles. Cache the exact libm
            // results, keeping the VFPU experiment completely separate.
            struct Rotation {float angle,c,s;};
            static Rotation recent[32]{};
            static unsigned next=0;
            const Rotation* found=nullptr;
            for(const auto& rot:recent)if(rot.angle==angle){found=&rot;break;}
            if(found){ca=found->c;sa=found->s;}
            else{
#endif
            const float a=angle*0.01745329252f;
            ca=cosf(a);sa=sinf(a);
#ifdef CUPHEAD_PSP_OPT
            recent[next++ & 31]={angle,ca,sa};
            }
#endif
        }
        const float px=center?center->x:d.w*.5f, py=center?center->y:d.h*.5f;
        unsigned outside=15;
        for(int i=0;i<4;++i){
            float x=((i&1)?d.w:0)-px, y=((i&2)?d.h:0)-py;
            rx[i]=d.x+px+x*ca-y*sa;
            ry[i]=d.y+py+x*sa+y*ca;
            outside &= (rx[i]<0) | ((rx[i]>1280)<<1) | ((ry[i]<0)<<2) | ((ry[i]>720)<<3);
        }
        if(outside)return 0;
    }
    room();
    extern SDL_Texture* bind_isle_sprite(SDL_Texture*,SDL_Rect&);
    extern SDL_Texture* bind_mug(SDL_Texture*,SDL_Rect&,const MugPose*&);
    const MugPose* pose=nullptr;
    const bool recording=occ::mode==occ::Record; // Decorado: sin variantes HD ni enlace todavia.
    int from=0,to=0;
    auto* detail=src && !recording?bind_mug(t,s,pose):nullptr;
    if(pose)apply_mug_pose(*pose,*src,d,flip,angle!=0,ca,sa,rx,ry);
    if(src && !detail && !recording)detail=bind_isle_sprite(t,s);
    extern SDL_Texture* far_sprite(SDL_Texture*,SDL_Rect&);
    if(src && recording && (detail=far_sprite(t,s))){from=s.y;to=s.y+s.h;}
    extern SDL_Texture* bind_menu_detail(SDL_Texture*,SDL_Rect&,SDL_FRect&);
    if (!detail && src && !angle && !flip && !recording) detail=bind_menu_detail(t,s,d);
    if (!detail) {
        float top=s.y*t->v_scale,bottom=(s.y+s.h)*t->v_scale;
        if(!angle){
            // Scenery taller than the screen only needs its visible rows.
            float a=d.y<0?-d.y/d.h:0.f, b=d.y+d.h>720.f?(720.f-d.y)/d.h:1.f;
            if(flip & SDL_FLIP_VERTICAL){const float swap=1.f-a;a=1.f-b;b=swap;}
            const float rows=bottom-top;
            bottom=top+b*rows;
            top+=a*rows;
        }
        from=int(top);to=int(bottom)+1;
        if (!recording && !cache_bind(t->source ? t->source : t,from,to)) return -1;
    }
    const float su=detail?1.f:t->u_scale,sv=detail?1.f:t->v_scale;
    float u = s.x*su, v = s.y*sv, u2=(s.x+s.w)*su, v2=(s.y+s.h)*sv;
    if (flip & SDL_FLIP_HORIZONTAL) std::swap(u,u2);
    if (flip & SDL_FLIP_VERTICAL) std::swap(v,v2);
    const auto c = rgba(t->color);
    if(occ::mode!=occ::Off){
        using namespace occ;
        auto* sheet=detail && recording?detail:t->source?t->source:t;
        if(recording && !room_for(4)){full=true;return 0;}
        const Page page=recording?Page{nullptr,nullptr,cover_known(sheet),sheet->tw,sheet->th,0}:current;
        const float x0=d.x*sx,y0=d.y*sy,x1=(d.x+d.w)*sx,y1=(d.y+d.h)*sy;
        Item* it=nullptr;
        if(!angle){
            // Unos pocos pequenos entre dos grandes no parten el grupo (el borde de un fondo, un accesorio).
            const bool big=recording || held || wide(x0,y0,x1,y1),wait=big || (itemCount && smalls<4);
            if(!wait || !room_for(0))flush();
            smalls=big?0:smalls+1;
            if(wait){
                it=&add(Sprite,x0,y0,x1,y1,c,t->mode,page);
                it->u0=u;it->v0=v;it->u1=u2;it->v1=v2;
            }
        }else{
            const float a=std::min(std::min(rx[0],rx[1]),std::min(rx[2],rx[3]))*sx,b=std::max(std::max(rx[0],rx[1]),std::max(rx[2],rx[3]))*sx;
            const float e=std::min(std::min(ry[0],ry[1]),std::min(ry[2],ry[3]))*sy,f=std::max(std::max(ry[0],ry[1]),std::max(ry[2],ry[3]))*sy;
            const bool wait=recording || held || wide(a,e,b,f);
            if(!wait || !room_for(4))flush();
            if(wait){
                for(int i=0;i<4;++i)points[pointCount+i]={rx[i]*sx,ry[i]*sy,(i&1)?u2:u,(i&2)?v2:v,c};
                it=&add_points(Rotated,4,t->mode,page);
            }
        }
        if(it){
            it->tex=sheet;it->top=int16_t(from);it->bottom=int16_t(to);
            if(recording && angle)it->baked=baked_for(*it);
            return 0;
        }
        send_page(current);
    }
    blend(t->mode);
    constexpr int flags = GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D;
    if (!angle) {
        float x=d.x*sx,y=d.y*sy,x2=(d.x+d.w)*sx,y2=(d.y+d.h)*sy;
        // Clip oversized map tiles to the panel before splitting them. Matching
        // UV edges on adjacent strips keep flipped and scrolling layers joined.
        if(x2-x>128.f){
            const float du=(u2-u)/(x2-x);
            if(x<0){u-=x*du;x=0;}
            if(x2>480.f){u2-=(x2-480.f)*du;x2=480.f;}
            float step=64.f;
#ifdef CUPHEAD_LIVE
            extern int liveDevilProfile;
            if(liveDevilProfile==2)step=32.f;
            if(liveDevilProfile==3)step=16.f;
            if(liveDevilProfile==5)step=128.f;
            if(liveDevilProfile==6)step=256.f;
            if(liveDevilProfile==7)step=512.f;
#endif
            int n=std::max(1,(int)ceilf((x2-x)/step));
            auto p=(Vertex*)sceGuGetMemory(n*2*sizeof(Vertex));
            for(int j=0;j<n;++j){
                float right=j+1==n?x2:x+step, next=j+1==n?u2:u+step*du;
                p[2*j]={u,v,c,x,y,0};p[2*j+1]={next,v2,c,right,y2,0};
                x=right;u=next;
            }
            ++perf::frame.calls; sceGuDrawArray(GU_SPRITES,flags,n*2,nullptr,p);
        }else{
            auto p=(Vertex*)sceGuGetMemory(2*sizeof(Vertex));
            p[0]={u,v,c,x,y,0};p[1]={u2,v2,c,x2,y2,0};
            ++perf::frame.calls; sceGuDrawArray(GU_SPRITES,flags,2,nullptr,p);
        }
    } else {
        auto p = (Vertex*)sceGuGetMemory(4*sizeof(Vertex));
        for(int i=0;i<4;++i) {
            p[i]={(i&1)?u2:u,(i&2)?v2:v,c,rx[i]*sx,ry[i]*sy,0};
        }
        ++perf::frame.calls; sceGuDrawArray(GU_TRIANGLE_STRIP,flags,4,nullptr,p);
    }
    return 0;
}
