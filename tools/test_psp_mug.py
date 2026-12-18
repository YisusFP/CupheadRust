"""Check geometry, mirroring and rotation against all PSP Mugman tiles (MSVC)."""
from pathlib import Path
import subprocess
import tempfile

PSP=Path(__file__).resolve().parents[1]/'platforms/psp'
SOURCE=r'''
#include <cassert>
#include <cstdio>
#include "SDL.h"
#include "mug_pose.h"
struct MugTile { unsigned short path,x,y,w,h,page,u,v,a,b; };
#include "mug_tiles.inc"
#include "mug_poses.inc"
int main(){
    constexpr unsigned count=sizeof mugTiles/sizeof *mugTiles;
    static_assert(count==sizeof mugPoses/sizeof *mugPoses);
    unsigned changed=0;
    for(unsigned k=0;k<count;++k){
        auto p=mugPoses[k];
        auto t=mugTiles[k];
        SDL_Rect src={t.x,t.y,t.w,t.h};
        assert(p.w>t.w/2 && p.h>t.h/2 && p.w<2*t.w && p.h<2*t.h);
        changed+=p.dx||p.dy||p.w!=t.w||p.h!=t.h;
        for(int f=0;f<4;++f){
            auto flip=SDL_RendererFlip(f);
            SDL_FRect dst={72,91,t.w*1.25f,t.h*1.5f};
            float x[4],y[4];
            for(int i=0;i<4;++i){
                x[i]=100-((i&2)?dst.h:0);
                y[i]=81+((i&1)?dst.w:0);
            }
            auto d=dst;
            apply_mug_pose(p,src,d,flip,false,1,0,x,y);
            assert(d.w==p.w*1.25f && d.h==p.h*1.5f);
            assert(((f&1)?dst.x+dst.w-d.x-d.w:d.x-dst.x)==p.dx*1.25f);
            assert(((f&2)?dst.y+dst.h-d.y-d.h:d.y-dst.y)==p.dy*1.5f);
            apply_mug_pose(p,src,dst,flip,true,0,1,x,y);
            for(int i=0;i<4;++i){
                assert(x[i]==100-(d.y-dst.y)-((i&2)?d.h:0));
                assert(y[i]==81+(d.x-dst.x)+((i&1)?d.w:0));
            }
        }
    }
    std::printf("OK: %u poses, %u adjusted\n",count,changed);
}
'''
if __name__=='__main__':
    with tempfile.TemporaryDirectory() as work:
        root=Path(work)
        (root/'test.cpp').write_text(SOURCE)
        subprocess.run(['cl','/nologo','/std:c++17','/EHsc',f'/I{PSP}','test.cpp'],cwd=root,check=True)
        subprocess.run([root/'test.exe'],cwd=root,check=True)
