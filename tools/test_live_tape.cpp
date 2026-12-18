#include "../platforms/psp/live_tape.h"
#include <cassert>
int main(){
    using namespace tape;
    for(unsigned k=0;k<4096;k++){
        if((k&3)==3 || (k&12)==12)continue;
        InputState f{};
        decode(k,f);
        assert(encode(f,k&2048)==k);
    }
    data.h={magic,7,123,0,limit,0,0};
    data.h.checksum=checksum(data);
    assert(valid(size(),7));
    Plan plan{data.h.checksum,2,{1,limit}};
    assert(plan.valid(data.h));
    plan.ticks[1]=1;assert(!plan.valid(data.h));
    plan.ticks[1]=limit+1;assert(!plan.valid(data.h));
    plan.count=33;assert(!plan.valid(data.h));
    assert(!valid(size(),6) && !valid(size()-1,7));
    data.keys[100]^=8;
    assert(!valid(size(),7));
    data.h={magic,0,123,steamProfile,3072,0,0};
    assert(compatible());
    ++data.h.count;
    assert(!compatible());
    data.h.count=limit+1;
    assert(!valid(size(),7));
}
