#pragma once
// The pending transfer buffer is only available with no outstanding request.
// queue_page must remain disabled for the lifetime of this allocation.
constexpr bool can_reuse_pending(unsigned bytes,int fd,bool ready,bool stale){
    return bytes!=0 && fd<0 && !ready && !stale;
}
// No speculative work on a frame that already needed a texture or I/O.
// Leave headroom for the overlay and the GE at the lowest clock.
constexpr bool allow_prediction(unsigned elapsed,unsigned copy,unsigned io,unsigned misses){
    return elapsed<5500 && !copy && !io && !misses;
}
constexpr unsigned eviction_age(unsigned now,unsigned stamp,unsigned bonus){
    if(!stamp)return ~0u;
    unsigned age=now-stamp;
    return age>bonus?age-bonus:0;
}
