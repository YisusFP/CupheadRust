#pragma once
// Included by gu_backend.cpp. Fixed RAM, outside the page replacement pool.
namespace hud_trial {
alignas(64) static unsigned pixels[128][256];
static bool ready;
static bool large=true;
static bool mugman;
static void init(){
    ready=false;
    FILE* f=fopen(mugman?"assets/hud50_mm.rgba":"assets/hud50.rgba","rb");
    if(!f && mugman)f=fopen("assets/hud50.rgba","rb");
    if(!f)return;
    ready=fread(pixels,1,sizeof pixels,f)==sizeof pixels && fgetc(f)==EOF;
    fclose(f);
    if(ready)sceKernelDcacheWritebackRange(pixels,sizeof pixels);
}
}
// Mugman lleva picas en las cartas. Se llama en pantallas de carga.
void hud_trial_character(bool mug){
    if(mug==hud_trial::mugman)return;
    hud_trial::mugman=mug;
    hud_trial::init();
}
void hud_trial_toggle(){hud_trial::large=!hud_trial::large;}
bool hud_large(){return hud_trial::ready && hud_trial::large;}
void hud_trial_draw(int hp,bool flash,float meter,bool full,float time){
    room();
    blend(SDL_BLENDMODE_BLEND);
    sceGuTexMode(GU_PSM_8888,0,0,GU_FALSE);
    sceGuTexImage(0,256,128,256,hud_trial::pixels);
    auto* vertices=(Vertex*)sceGuGetMemory(12*sizeof(Vertex));
    int n=0;
    auto quad=[&](int u,int v,int x,int w,int h){
        vertices[n++]={float(u),float(v),0xffffffff,float(x),float(265-h),0};
        vertices[n++]={float(u+2*w),float(v+2*h),0xffffffff,float(x+w),265.f,0};
    };
    int index=flash?10:std::clamp(hp,0,9);
    quad(78*(index%3),32*(index/3),8,39,16);
    static constexpr int spin[]={1,3,5,4,2,0};
    for(int i=0;i<5;++i){
        float fill=meter-i*10.f;
        if(fill<=0)break;
        int k=full?spin[(int(std::max(time,0.f)*12.f)+i)%6]:(fill>=10?5:0);
        int h=std::clamp(int(fill*1.5f+.5f),1,15);
        quad(k<4?235:157+22*(k-4),k<4?32*k:97,51+i*9,10,h);
    }
    ++perf::frame.calls;
    sceGuDrawArray(GU_SPRITES,GU_TEXTURE_32BITF|GU_COLOR_8888|GU_VERTEX_32BITF|GU_TRANSFORM_2D,n,nullptr,vertices);
    sceGuTexMode(GU_PSM_T8,0,0,GU_TRUE);
    invalidate_texture_binding(); // Keep the animation forecast until the end of the frame.
}
