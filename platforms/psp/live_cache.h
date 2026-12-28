#pragma once
namespace live_cache {
constexpr unsigned maxPages=16;
constexpr unsigned page=256*1024;
constexpr unsigned heap=8448*1024; // PSP_HEAP_SIZE_KB in main.cpp
constexpr unsigned reserve=1664*1024;
constexpr unsigned limit=heap-reserve-4096;
constexpr bool fits(unsigned bytes,unsigned used){
    return used<=limit && bytes<=limit-used;
}
constexpr unsigned pages(unsigned requested,unsigned used){
    unsigned n=requested>maxPages?maxPages:requested;
    while(n && !fits(n*page,used))--n;
    return n;
}
static_assert(pages(16,2740000)==16 && pages(16,3000000)==15);
static_assert(pages(10,4889576)==7 && pages(3,6608888)==1);
static_assert(!pages(16,heap) && !pages(16,~0u) && !fits(~0u,0));
}
