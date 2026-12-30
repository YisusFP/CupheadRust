#pragma once
#include "psp_stub.h"
enum{GU_OTHER_COLOR=0,GU_ONE_MINUS_OTHER_COLOR=1,GU_FALSE=0,GU_TRUE=1,GU_ADD=0,GU_BLEND=1,GU_CLAMP=1,GU_REPEAT=0,GU_COLOR_8888=1<<4,GU_COLOR_BUFFER_BIT=1,GU_CULL_FACE=2,GU_DEPTH_TEST=3,GU_DIRECT=0,GU_FIX=10,
GU_LINEAR=1,GU_SMOOTH=1,GU_NEAREST=0,GU_LINES=1,GU_TRIANGLES=3,GU_TRIANGLE_STRIP=4,GU_SPRITES=6,GU_SRC_ALPHA=2,GU_ONE_MINUS_SRC_ALPHA=3,GU_PSM_5650=0,GU_PSM_8888=3,GU_PSM_T4=4,GU_PSM_T8=5,GU_PSM_DXT1=8,GU_PSM_DXT3=9,GU_PSM_DXT5=10,
GU_SCISSOR_TEST=5,GU_SYNC_FINISH=0,GU_SYNC_WHAT_DONE=0,GU_TCC_RGB=0,GU_TCC_RGBA=1,GU_TEXTURE_2D=6,GU_TEXTURE_32BITF=3,GU_TFX_MODULATE=0,GU_TFX_REPLACE=3,GU_TRANSFORM_2D=1<<23,GU_VERTEX_32BITF=3<<7,GU_ALPHA_TEST=7,GU_GREATER=6,
PSP_DISPLAY_PIXEL_FORMAT_565=0,PSP_DISPLAY_SETBUF_IMMEDIATE=0,PSP_DISPLAY_SETBUF_NEXTFRAME=1};
void sceGuDrawBufferList(int,void*,int);unsigned sceDisplayGetVcount();int sceDisplayWaitVblankStart();int sceDisplaySetFrameBuf(void*,int,int,int);
#define GU_RGBA(r,g,b,a) ((uint32_t)(r)|((uint32_t)(g)<<8)|((uint32_t)(b)<<16)|((uint32_t)(a)<<24))
void* sceGuGetMemory(int);int sceGuCheckList();int sceGuFinish();int sceGuSync(int,int);void sceGuStart(int,void*);
void sceGuEnable(int);void sceGuDisable(int);void sceGuBlendFunc(int,int,int,unsigned,unsigned);void sceGuTexMode(int,int,int,int);void sceGuTexFunc(int,int);
void sceGuDrawArray(int,int,int,const void*,const void*);void sceGuClearColor(unsigned);void sceGuClear(int);void* sceGuSwapBuffers();
inline void sceGuInit(){}inline void sceGuTerm(){}inline void sceGuDrawBuffer(int,void*,int){}inline void sceGuDispBuffer(int,int,void*,int){}inline void sceGuOffset(unsigned,unsigned){}
inline void sceGuViewport(int,int,int,int){}inline void sceGuScissor(int,int,int,int){}inline void sceGuDepthMask(int){}inline void sceGuClutMode(unsigned,unsigned,unsigned,unsigned){}
void sceGuTexWrap(int,int);inline void sceGuShadeModel(int){}void sceGuTexFilter(int,int);inline int sceGuDisplay(int){return 0;}inline void sceGuTexSync(){}inline void sceGuTexFlush(){}
inline void sceGuCopyImage(int,int,int,int,int,int,void*,int,int,int,void*){}inline void guSwapBuffersBehaviour(int){}
inline void pspDebugScreenInitEx(void*,int,int){}inline void pspDebugScreenPuts(const char*){}inline void pspDebugScreenSetBackColor(unsigned){}inline void pspDebugScreenSetTextColor(unsigned){}
inline void pspDebugScreenSetXY(int,int){}inline void pspDebugScreenSetOffset(int){}
inline int scePowerGetCpuClockFrequencyInt(){return 99;}inline int scePowerGetBusClockFrequencyInt(){return 95;}
void sceGuClutLoad(int,const void*);void sceGuTexImage(int,int,int,int,const void*);
