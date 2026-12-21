#pragma once
// Live only. Called after poll_page, before opening a GU list.
void live_touch(Sprite);
namespace devil_live {

inline bool want(Sprite s){
    if(!s.tex)return false;
    if(s.tex->slot<0)return queue_page(s,true);
    live_touch(s);
    return false;
}
inline bool lead(const GameState& s){
    const auto& d=s.devil;
    if(s.level_won || s.hp<=0)return false;
    if(d.boss_state==10 && cry.enabled){
        // Same 24 Hz curves as CryDetail::get. Sliding window across both
        // layers keeps the closed mouth poses from ageing out between loops.
        const unsigned tick=unsigned(s.enemy.anim_time*60.f+.5f);
        const bool loop=d.p3_head_anim==DEVIL_P3_HEAD_CRY;
        for(unsigned j=0;j<12;++j){
            const unsigned k=tick+(j*5+1)/2;
            const unsigned pose=loop?(k%325)*2%325/5:(k>=163?64:k*2/5);
            for(int layer:{0,1}){
                const auto page=cryTiles[cryFrames[(loop?2:0)+layer][pose]].page;
                if(want(cry.pages[page]))return true;
            }
        }
        return false;
    }
    if(d.boss_state==8 && heads.enabled){
        const int id=d.p3_head_anim;
        if(id==DEVIL_P3_HEAD_BOMB_L || id==DEVIL_P3_HEAD_BOMB_R){
            if(heads.pump())return true;
        }else if(id==DEVIL_P3_HEAD_IDLE || id==DEVIL_P3_HEAD_INTRO){
            for(int i:{0,9,1,10})if(want(heads.pages[i]))return true;
        }
    }
    if(d.boss_state==4 && attacks.active){
        const auto start=DEVIL_P1_ANIMS[DEVIL_P1_DRAGON_ATK].start;
        if(d.dragon_timer<=0.f){
            const auto page=tiles1[start].page;
            if(page && want(attacks.pages[page-1]))return true;
        }
        if(attacks.pump())return true;
    }
    return false;
}
}
