#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>
typedef int SceUID; typedef unsigned SceSize; typedef long long SceInt64; typedef unsigned u32;
struct SceIoStat{long long st_size;};
enum{PSP_O_RDONLY=1,PSP_SEEK_SET=0,PSP_SEEK_END=2,PSP_POWER_CB_SUSPENDING=1,PSP_POWER_CB_RESUMING=2,PSP_POWER_CB_RESUME_COMPLETE=4,PSP_MEMORY_PARTITION_USER=2,PSP_SMEM_Low=0,PSP_O_WRONLY=2,PSP_O_CREAT=4,PSP_O_TRUNC=8,PSP_O_APPEND=16};
extern "C++"{
unsigned sceKernelGetSystemTimeLow();inline long long sceKernelGetSystemTimeWide(){return sceKernelGetSystemTimeLow();}void* sceGeEdramGetAddr();void sceKernelDcacheWritebackRange(const void*,unsigned);void sceKernelDcacheWritebackInvalidateRange(const void*,unsigned);
int sceIoOpen(const char*,int,int);int sceIoClose(int);inline int sceIoWrite(int,const void*,unsigned n){return n;}inline unsigned sceKernelTotalFreeMemSize(){return 4<<20;}inline int sceIoMkdir(const char*,int){return 0;}inline int sceIoDopen(const char*){return -1;}inline int sceIoDclose(int){return 0;}inline int sceIoRemove(const char*){return 0;}inline int sceIoRename(const char*,const char*){return 0;}inline unsigned sceKernelDevkitVersion(){return 0;}int sceIoRead(int,void*,unsigned);int sceIoLseek32(int,int,int);int sceIoGetstat(const char*,SceIoStat*);
int sceIoOpenAsync(const char*,int,int);int sceIoReadAsync(int,void*,unsigned);int sceIoPollAsync(int,SceInt64*);int sceIoWaitAsync(int,SceInt64*);
int sceKernelVolatileMemTryLock(int,void**,int*);int sceKernelVolatileMemUnlock(int);
int sceKernelCreateCallback(const char*,int(*)(int,int,void*),void*);int sceKernelDeleteCallback(int);int scePowerRegisterCallback(int,int);
unsigned sceKernelMaxFreeMemSize();int sceKernelAllocPartitionMemory(int,const char*,int,unsigned,void*);void* sceKernelGetBlockHeadAddr(int);int sceKernelFreePartitionMemory(int);
void sceKernelDelayThread(int);void sceGuClutLoad(int,const void*);void sceGuTexImage(int,int,int,int,const void*);
}
