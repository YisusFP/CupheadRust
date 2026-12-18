#include "tree_perf.h"
#include <cassert>
#include <cstdio>
using namespace treeperf;
static_assert(accrue(0,100001)==6000000 && accrue(4500000,100000)==6500000);
static_assert(accrue(2500000,10000)==3100000 && accrue(0,16667)==1000020);
static_assert(!yield_render(1,40000) && !yield_render(2,16666) && yield_render(2,16667));
struct Sample {unsigned attempt,level,count,elapsed,longest,seq;};
int main(){
    Sample a[256]{};
    unsigned used=0,seq=0,id,level,dt;
    unsigned count[64]{},peak[64]{},at[64]{};
    unsigned long long duration[64]{};
    while(std::scanf("%u%u%u",&id,&level,&dt)==3){
        assert(id<64);
        if(used==256)used=compact(a);
        assert(used<256);
        a[used++]={id,level,1,dt,dt,++seq};
        ++count[id];duration[id]+=dt;
        if(dt>peak[id]){peak[id]=dt;at[id]=seq;}
    }
    assert(seq>256);
    for(unsigned i=0;i<used;++i){
        const auto& s=a[i];const auto j=s.attempt;
        assert(i==0 || a[i-1].seq<s.seq);
        count[j]-=s.count;duration[j]-=s.elapsed;
        if(s.seq==at[j] && s.longest==peak[j])at[j]=0;
    }
    for(unsigned i=0;i<64;++i)assert(!count[i] && !duration[i] && !at[i]);
    std::printf("%u samples -> %u rows, totals and peaks OK\n",seq,used);
}
