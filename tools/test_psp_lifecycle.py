"""Prueba de PC con MSVC (Developer Command Prompt), sin SDK ni recursos de juego."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

PSP = Path(__file__).resolve().parents[1]/'platforms/psp'
SOURCE = r'''
#include "sound_bank.h"
#include "live_cache.h"
#include "live.h"
#include <cassert>
#include <set>
static std::set<uint8_t*> pool;
static int fail_at, requests;
SoundClip load_wav(const char*){
    if(++requests==fail_at)return {};
    auto *p=new uint8_t[64];
    pool.insert(p);
    return {p,64,256};
}
void free_wav(SoundClip *clip){
    if(!clip->data)return;
    assert(pool.erase(clip->data)==1);
    delete[] clip->data;
    *clip={};
}
unsigned hud_volatile_kib(){return 0;}
unsigned hud_vram_kib(){return 1824;}
unsigned live_texture_count(){return 180;}
unsigned live_slot_count(){return 0;}
perf::Times perf::frame{};
int main(){
    // Sweep available heap and check each page boundary, including no space.
    for(unsigned request : {1u,3u,8u,10u,16u,32u}){
        for(unsigned used=0;used<=live_cache::heap;used+=64){
            unsigned n=live_cache::pages(request,used);
            assert(n<=request && n<=live_cache::maxPages);
            assert(!n || used+n*live_cache::page<=live_cache::limit);
            assert(n==request || n==live_cache::maxPages ||
                   used+(n+1)*live_cache::page>live_cache::limit);
        }
    }
    for(int cycle=0;cycle<100;++cycle){
        for(int mode=-2;mode<4;++mode){
            requests=0; fail_at=cycle;
            auto bank=load_sound_bank(mode==-2,mode);
            free_sound_bank(bank);
            free_sound_bank(bank);
            assert(pool.empty());
        }
    }
    using namespace live;
    {Event load(Load); clock_us+=4200000;}
    clock_us+=16000; frame(Play,2,0,false);
    clock_us+=20000; frame(Play,2,1,false);
    clock_us+=18000; frame(Death,2,1,true);
    {Event drop(Release); clock_us+=5200000;}
}
'''
if __name__=='__main__':
    from psp_live import sample
    with TemporaryDirectory() as tmp:
        root=Path(tmp)
        (root/'pspkernel.h').write_text('''#pragma once
using SceUID=int;
inline unsigned clock_us=0xfffffff0u;
inline unsigned sceKernelGetSystemTimeLow(){return clock_us;}
inline unsigned sceKernelTotalFreeMemSize(){return 2000000;}
inline unsigned sceKernelMaxFreeMemSize(){return 1000000;}
''')
        (root/'psppower.h').write_text('''inline unsigned scePowerGetCpuClockFrequencyInt(){return 333;}
struct Heap {unsigned uordblks,fordblks,ordblks;};
inline Heap mallinfo(){return {8000,5000,5};}
''')
        (root/'test.cpp').write_text(SOURCE)
        subprocess.run(['cl','/nologo','/EHsc','/std:c++17','/DCUPHEAD_LIVE','/I.',f'/I{PSP}',
                        'test.cpp',str(PSP/'sound_bank.cpp')],cwd=root,check=True)
        lines=subprocess.check_output([str(root/'test.exe')],cwd=root,text=True).splitlines()
        rows=[sample(line)[0] for line in lines]
        assert [(v[16],v[4],v[5]) for v in rows]==[(16,0,4200000),(10,1,16000),(23,1,20000),(11,1,18000),(18,0,5200000)]
        print('OK: 600 bancos simulados y 5 ventanas CH2, incluido desborde del reloj')
