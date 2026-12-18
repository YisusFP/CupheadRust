#pragma once
namespace treeperf {
// Preserve the fractional tick and the original six-tick debt ceiling.
constexpr unsigned accrue(unsigned debt,unsigned elapsed){
    const unsigned total=debt+(elapsed>100000?100000:elapsed)*60;
    return total<7000000?total:6000000+total%1000000;
}
constexpr bool yield_render(unsigned ticks,unsigned logic){
    return ticks>=2 && logic>=16667;
}
// Compact adjacent slow samples only on saturation. Keep one representative
// (the worst frame) and the exact count and elapsed sum in each group.
template<class R,unsigned N>
unsigned compact(R (&rows)[N]){
    unsigned out=0;
    for(unsigned i=0;i<N;){
        R r=rows[i++];
        if(i<N && r.attempt==rows[i].attempt && r.level==rows[i].level &&
           rows[i].elapsed<=~0u-r.elapsed){
            const auto& b=rows[i++];
            const unsigned count=r.count+b.count,elapsed=r.elapsed+b.elapsed;
            if(b.longest>r.longest)r=b;
            r.count=count;
            r.elapsed=elapsed;
        }
        rows[out++]=r;
    }
    return out;
}
}
