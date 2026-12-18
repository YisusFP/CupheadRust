#pragma once
struct MugPose { short dx,dy,w,h; };

// Reflect both edges around the same anchor as the source frame. For rotated
// quads apply the local edge deltas in the already rotated coordinate system.
inline void apply_mug_pose(const MugPose& p,const SDL_Rect& src,SDL_FRect& dst,
                           SDL_RendererFlip flip,bool rotated,float ca,float sa,
                           float* rx,float* ry){
    const float sx=dst.w/src.w,sy=dst.h/src.h;
    const float dx=(flip&SDL_FLIP_HORIZONTAL ? src.w-p.w-p.dx:p.dx)*sx;
    const float dy=(flip&SDL_FLIP_VERTICAL ? src.h-p.h-p.dy:p.dy)*sy;
    if(!rotated){
        dst.x+=dx;dst.y+=dy;
        dst.w=p.w*sx;dst.h=p.h*sy;
        return;
    }
    for(int i=0;i<4;++i){
        const float x=dx+((i&1)?(p.w-src.w)*sx:0);
        const float y=dy+((i&2)?(p.h-src.h)*sy:0);
        rx[i]+=x*ca-y*sa;
        ry[i]+=x*sa+y*ca;
    }
}
