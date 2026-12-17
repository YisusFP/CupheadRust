#pragma once
// Main render thread only (THREAD_ATTR_VFPU). Each row is a complete cache line.
static void copy_lines(unsigned char* dst,const unsigned char* src,unsigned bytes){
    for(unsigned off=0;off<bytes;off+=64){
        asm volatile(
            "lv.q C100, 0(%0)\n"
            "lv.q C110, 16(%0)\n"
            "lv.q C120, 32(%0)\n"
            "lv.q C130, 48(%0)\n"
            "sv.q C100, 0(%1)\n"
            "sv.q C110, 16(%1)\n"
            "sv.q C120, 32(%1)\n"
            "sv.q C130, 48(%1)\n"
            :: "r"(src+off),"r"(dst+off):"memory");
    }
}
bool vector_copy=false;
bool vector_failed=false;
void toggle_vector_copy(){
    if(vector_copy){vector_copy=false;return;}
    alignas(64) static unsigned char src[256],dst[256];
    for(unsigned i=0;i<sizeof src;++i)src[i]=i;
    copy_lines(dst,src,sizeof src);
    vector_failed=memcmp(dst,src,sizeof src)!=0;
    vector_copy=!vector_failed;
}
static unsigned vectorBytes=0;
static void copy_pixels(unsigned char* dst,const unsigned char* src,unsigned bytes){
    if(vector_copy && bytes>=16384 && !((uintptr_t(dst)|uintptr_t(src)|bytes)&15) && !(bytes%64)){
        copy_lines(dst,src,bytes);
        vectorBytes+=bytes;
    }else memcpy(dst,src,bytes);
}
