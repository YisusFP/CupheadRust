#pragma once
#include <cstdint>

// Session only. Never borrow a save slot for selector runs.
namespace practice {
struct Setup {
    unsigned difficulty=1, primary=0, secondary=255, mug=0, charm=0, super=0, bombs=0, coins=0;
    unsigned signature(bool run, bool legacy=false) const {
        unsigned v=difficulty;
        auto add=[&](unsigned n){v=(v^n)*16777619u;};
        add(legacy);add(primary);add(secondary);
        if(!legacy){
            add(mug);add(charm);add(super);add(bombs);
            if(run)add(coins);
        }
        return v;
    }
};
inline Setup settings{}, active{};
inline bool oldTape=false;

// CLR1 archives only store a fingerprint. Accept a unique legal match.
// Undo the final FNV multiply to recover the five coin bits in Run & Gun.
inline bool recover(unsigned key,bool plane,bool run,Setup& out,bool& legacy){
    Setup q;
    if(!run && key==q.signature(false,true)){out=q;legacy=true;return true;}
    unsigned matches=0;
    for(q.difficulty=0;q.difficulty<3;++q.difficulty)
    for(q.primary=0;q.primary<(plane?1u:6u);++q.primary)
    for(int b=-1;b<(plane?0:6);++b){
        q.secondary=b<0?255u:unsigned(b);
        if(q.primary==q.secondary)continue;
        for(q.mug=0;q.mug<2;++q.mug)
        for(q.charm=0;q.charm<8;++q.charm)
        for(q.super=0;q.super<2;++q.super)
        for(q.bombs=0;q.bombs<2;++q.bombs){
            q.coins=run?(key*899433627u)^q.signature(false):0;
            if(q.coins>31 || q.signature(run)!=key)continue;
            out=q;++matches;
        }
    }
    legacy=false;
    return matches==1;
}
}
