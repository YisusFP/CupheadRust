#pragma once
// Included inside gu_backend's private namespace. Single unlit sprite batch,
// drawn last so the next gu_begin resets texture bindings.
namespace panel {
constexpr unsigned white=0xfff9f6f2, mint=0xffa4ef63, gold=0xff51ceff, red=0xff6864ff;
constexpr unsigned dim=0xffc6b7a6, bg=0xcd211710;
unsigned color(unsigned us){return us<=16667?mint:us<=33333?gold:red;}
unsigned mode;
bool paused,summary,skip,wasSync;
HudAttempt attempt;
HudHistory hist;
struct Interval {
    unsigned n,us,worst,best,logic,draw,gpu,music,io,decode,miss,ticks;
} acc,last;
unsigned cpu,ram,low;
char lines[8][56];
alignas(64) unsigned short atlas[128*64];
alignas(64) unsigned char compact[4096];
alignas(64) unsigned palette[16]={0,0xffffffff};
void init(){
    // Five columns per glyph, top pixel in bit 0.
    static const unsigned char glyphs[][5]={
        {62,81,73,69,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},
        {24,20,18,127,16},{39,69,69,69,57},{60,74,73,73,48},{1,113,9,5,3},
        {54,73,73,73,54},{6,73,73,41,30},
        {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
        {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
        {0,65,127,65,0},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
        {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
        {62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
        {63,64,64,64,63},{31,32,64,32,31},{127,32,24,32,127},{99,20,8,20,99},
        {3,4,120,4,3},{97,81,73,69,67},{0,96,96,0,0},{32,16,8,4,2},
        {99,19,8,100,99},{8,8,8,8,8},{0,0,127,0,0},{0,65,34,20,8}};
    static constexpr char keys[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ./%-|>";
    static_assert(sizeof(keys)-1==sizeof(glyphs)/5);
    for(unsigned k=0;k<sizeof(keys)-1;k++){
        unsigned c=keys[k];
        for(int x=0;x<5;x++)for(int y=0;y<7;y++)
            if(glyphs[k][x]&(1<<y))atlas[((c>>4)*8+y)*128+(c%16)*8+x]=0xffff;
    }
    atlas[0]=0xffff;
    for(unsigned i=0;i<8192;i+=2)compact[i/2]=(atlas[i]?1:0)|(atlas[i+1]?16:0);
    sceKernelDcacheWritebackRange(compact,sizeof compact);
    sceKernelDcacheWritebackRange(palette,sizeof palette);
    sceKernelDcacheWritebackRange(atlas,sizeof atlas);
}
void reset(){
    hist={};acc={};last={};low=0;lines[0][0]=0;
}
void format(){
    const unsigned n=last.n;
    if(!n || !last.us)return;
    const unsigned avg=last.us/n;
    const unsigned fps=unsigned((1000000ull*n+last.us/2)/last.us);
    const unsigned sim=unsigned((1000000ull*last.ticks+last.us/2)/last.us);
    snprintf(lines[0],56,"%u FPS  %u.%02u MS  RAM %uK",fps,avg/1000,avg%1000/10,ram);
    if(mode==1)return;
    snprintf(lines[0],56,"%s %u FPS  %u.%02u MS",wasSync?"SYNC":"FREE",fps,avg/1000,avg%1000/10);
    if(mode==2){
        if(low)snprintf(lines[1],56,"1%% LOW %u  MAX %u.%02u MS",low,last.worst/1000,last.worst%1000/10);
        else snprintf(lines[1],56,"1%% LOW --  MAX %u.%02u MS",last.worst/1000,last.worst%1000/10);
        snprintf(lines[2],56,"CPU %u MHZ   RAM LIBRE %uK",cpu,ram);
        snprintf(lines[3],56,"VRAM %u/2048K",hud_vram_kib());
        snprintf(lines[4],56,"VOLATIL %u/4096K",hud_volatile_kib());
        if(lab_tail)snprintf(lines[5],56,"P99 %u.%02u MARGEN %s%u.%02u MS",lab_tail/1000,lab_tail%1000/10,
            lab_margin<0?"-":"",unsigned(abs(lab_margin))/1000,unsigned(abs(lab_margin))%1000/10);
        else if(!wasSync)snprintf(lines[5],56,"SIM %u/60 HZ",sim);
        else snprintf(lines[5],56,"PANTALLA 60 HZ");
    }else{
        snprintf(lines[1],56,"MIN %u   MAX %u FPS",1000000/last.worst,1000000/last.best);
        const unsigned values[]={last.logic,last.draw,last.gpu,last.music,last.decode,last.io};
        const char* labels[]={"LOGICA","DIBUJO","ESPERA GU","AUDIO","COPIA/LZ4","LECTURA MS"};
        for(int i=0;i<6;++i){
            unsigned t=values[i]/n;
            snprintf(lines[i+2],56,"%-10s %3u.%02u MS",labels[i],t/1000,t%1000/10);
        }
    }
}
void sample(bool sync){
    if(paused){paused=summary=false;return;}
    if(skip){skip=false;return;}
    const unsigned us=perf::hud_frame_us();
    if(!us)return;
    if(!sync)attempt.push(us);
    if(!mode)return;
    if(wasSync!=sync){reset();wasSync=sync;}
    hist.push(us);
    ++acc.n;acc.us+=us;
    if(us>acc.worst)acc.worst=us;
    if(!acc.best || us<acc.best)acc.best=us;
    const auto& f=perf::frame;
    acc.logic+=f.logic;acc.draw+=f.draw;acc.gpu+=f.gpu;acc.io+=f.io;
    acc.music+=f.music;acc.decode+=f.copy;acc.miss+=f.misses;acc.ticks+=f.ticks;
    if(acc.us>=250000){
        last=acc;acc={};
        cpu=scePowerGetCpuClockFrequencyInt();
        ram=sceKernelTotalFreeMemSize()/1024;
        low=hist.low();
        format();
    }
}
Vertex* vertices;
int usedVertices;
void rect(int x,int y,int w,int h,unsigned col,unsigned c=0){
    if(usedVertices>=640)return;
    float u=(c%16)*8,v=(c/16)*8;
    vertices[usedVertices++]={u,v,col,float(x),float(y),0};
    vertices[usedVertices++]={u+(c?5:1),v+(c?7:1),col,float(x+w),float(y+h),0};
}
void text(int x,int y,const char* s,unsigned col,int limit){
    for(;*s && x+5<=limit;++s,x+=6)if(*s!=' ')rect(x,y,5,8,col,(unsigned char)*s);
}
void render(){
    if(!mode || (paused && !summary))return;
    if(sceGuCheckList()>int(sizeof(commands))-18000)gu_flush();
    vertices=(Vertex*)sceGuGetMemory(sizeof(Vertex)*640);
    usedVertices=0;
    const unsigned accent=color(last.worst);
    if(summary){
        char s[76];
        snprintf(s,sizeof s,"INTENTO  %u FPS   MAX %u.%02u MS   >16.7 MS %u   >50 MS %u",
            attempt.fps(),attempt.worst/1000,attempt.worst%1000/10,attempt.slow,attempt.strong);
        rect(18,3,444,15,bg);
        rect(18,3,3,15,color(attempt.worst));
        text(26,6,s,white,458);
    }else{
        int height=mode==1?15:mode==2?70:139;
        rect(4,4,178,height,bg);
        rect(4,4,2,height,accent);
        if(!lines[0][0])text(10,7,"MIDIENDO...",dim,180);
        else for(int i=0;i<(mode==1?1:mode==2?6:8);i++)
            text(10,7+i*11,lines[i],i==0?accent:i%2?white:dim,180);
        if(mode==3){
            char s[40];
            unsigned misses=last.us?unsigned(1000000ull*last.miss/last.us):0;
            snprintf(s,sizeof s,"FALLOS %u/S    3 S",misses);
            text(10,95,s,white,180);
            rect(10,107,150,32,0xff1d140e);
            rect(10,128,150,1,0xff806547);
            for(int i=0;i<75;++i){
                unsigned t=hist.bars[(hist.next+i)%75];
                if(!t)continue;
                int h=std::min(32u,1+t/1600);
                rect(10+2*i,139-h,2,h,color(t));
            }
            text(162,124,"16",dim,180);
        }
    }
    blend(SDL_BLENDMODE_BLEND);
    if(lab_t4){
        sceGuClutLoad(2,palette);
        sceGuTexMode(GU_PSM_T4,0,0,GU_FALSE);
        sceGuTexImage(0,128,64,128,compact);
    }else{
        sceGuTexMode(GU_PSM_4444,0,0,GU_FALSE);
        sceGuTexImage(0,128,64,128,atlas);
    }
    sceGuTexFilter(GU_NEAREST,GU_NEAREST);
    sceGuDrawArray(GU_SPRITES,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,
                   usedVertices,nullptr,vertices);
    apply_texture_filter();
    sceGuTexMode(GU_PSM_T8,0,0,GU_TRUE);
}
}
