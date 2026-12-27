#pragma once
// The pending transfer buffer is only available with no outstanding request.
// queue_page must remain disabled for the lifetime of this allocation.
constexpr bool can_reuse_pending(unsigned bytes,int fd,bool ready,bool stale){
    return bytes!=0 && fd<0 && !ready && !stale;
}
// Claiming a page is cheap, its rows are decoded later within a time limit.
// Never stack a prediction on a frame that is already waiting for the card.
constexpr bool allow_prediction(unsigned elapsed,unsigned io){
    return elapsed<9000 && !io;
}
constexpr unsigned eviction_age(unsigned now,unsigned stamp,unsigned bonus){
    if(!stamp)return ~0u;
    unsigned age=now-stamp;
    return age>bonus?age-bonus:0;
}
