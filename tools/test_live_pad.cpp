// Host-side protocol test, no PSP SDK needed.
#include "../platforms/psp/live_pad.h"
#include <cassert>

int main(){
    live_pad::Parser parser;
    live_pad::Command c{};
    live_pad::Pad pad;
    auto parse=[&](const char* s){
        bool ok=false;
        while(*s)ok=parser.feed(*s++,c);
        return ok;
    };
    assert(parse("PAD1000100000007\n") && c.ms==7);
    assert(!parse("PAD1000100000008\n"));
    assert(parse("PAD1000C40200078\n"));
    c.received=0xffffff00;
    assert(pad.apply(c,c.received));
    assert(pad.sample(1)==0x4020);
    assert(parse("PAD1000000000001\n") && pad.apply(c,2));
    assert(pad.sample(3)==0x4020);
    assert(!pad.sample(120000));
    assert(!parse("PAD10001FFFF0000\n"));
    assert(!parse("xxxxPAD1000000000001\n"));
    assert(!parse("PAD1000100A00064\n"));
    assert(parse("PAD1000100200064\n"));
    assert(!pad.apply(c,100000));
    assert(pad.apply(c,100));
    assert(parse("PAD1000100000000\n") && pad.apply(c,101));
    assert(pad.sample(102)==0);
}
