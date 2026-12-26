#pragma once
// Called after poll_page, before opening a GU list.
void live_touch(Sprite);
namespace devil_live {

inline bool want(Sprite s){
    if(!s.tex)return false;
    if(s.tex->slot<0)return queue_page(s,true);
    live_touch(s);
    return false;
}
// Las hojas nitidas de las poses local.. de un clip, hasta most distintas. Las que ya estan se conservan.
inline bool first_sheets(bool p1,int id,int local,int most){
    const auto& a=p1?DEVIL_P1_ANIMS[id]:DEVIL_P3_ANIMS[id];
    const int base=p1?-1:HeadDetail::base(id);
    if(base>=0 && heads.enabled){
        for(int n=0;n<most && local+4*n<a.count;++n)if(want(heads.pages[base+local/4+n]))return true;
        return false;
    }
    const auto* tiles=devilExtra.sharpTiles(p1,id);
    const Sprite* pages=devilExtra.hdPages+(tiles?DevilExtraDetail::sharpFirst:0);
    if(!tiles && devilExtra.hdActive){
        tiles=(p1?devilHd1:devilHd3)+a.start;
        bool any=false;
        for(int i=0;i<a.count && !any;++i)any=tiles[i].page;
        if(!any)tiles=nullptr;
    }
    if(!tiles && attacks.active){tiles=(p1?tiles1:tiles3)+a.start;pages=attacks.pages;}
    if(!tiles)return false;
    unsigned seen=0;
    for(int i=local;i<a.count && most;++i)if(tiles[i].page && tiles[i].page!=seen){
        seen=tiles[i].page;--most;
        if(want(pages[seen-1]))return true;
    }
    return false;
}
inline bool lead(const GameState& s,const Assets& assets){
    const auto& d=s.devil;
    if(s.level_won || s.hp<=0)return false;
    // Cambio de fase de la cabeza: sus hojas van antes que las del clip que sigue.
    if(d.underground && devilExtra.sharpTiles(false,d.p3_head_anim)){
        const auto& a=DEVIL_P3_ANIMS[d.p3_head_anim];
        const int k=s.enemy.anim_time>0.f?int(s.enemy.anim_time*a.fps):0;
        if(k<a.count && first_sheets(false,d.p3_head_anim,k,4))return true;
    }
    // El principio de los clips que vienen, antes que sus hojas normales.
    DevilUpcoming up={};
    if(devil_upcoming(&s,&up)){
        for(int i=0;i<up.n1 && i<4;++i)if(up.p1[i]<DEVIL_P1_ANIM_COUNT && first_sheets(true,up.p1[i],0,1))return true;
        for(int i=0;i<up.n3 && i<4;++i)if(up.p3[i]<DEVIL_P3_ANIM_COUNT && first_sheets(false,up.p3[i],0,1))return true;
    }
    // Hojas compartidas por fichas, hachas, calaveras, pajaros y lagrimas: aparecen a cada momento.
    if(d.underground && attacks.active){
        if(d.boss_state!=9 && (first_sheets(false,DEVIL_P3_CHIP_FLAME,0,1) || first_sheets(false,DEVIL_P3_CHIP_PIECE_A,0,1)))return true;
        if(d.boss_state>=9 && first_sheets(false,DEVIL_P3_SWOOP_FLY,0,1))return true;
    }
    if(d.boss_state==9)for(const auto& hand:d.hands){
        if((hand.state_id==0 || hand.state_id==5) && first_sheets(false,DEVIL_P3_HAND_LOOP,0,1))return true;
        if(actors.enabled && hand.state_id<=2)for(const auto* tile:{releaseTiles,fatTiles})
            if(tile->page && want(actors.pages[tile->page-1]))return true;
        if(hand.state_id==1 && (first_sheets(false,DEVIL_P3_HAND_REL_START,0,1) || first_sheets(false,DEVIL_P3_HAND_REL_LOOP,0,1)))return true;
    }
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
    if(d.boss_state==9 && heads.enabled){
        // head_v2 stores four poses per page. Prime the looping grimace
        // during the transition and when recovering from a hit.
        const int id=d.p3_head_anim;
        const int base=HeadDetail::base(id);
        if(id==DEVIL_P3_HEAD_TRANS_A || id==DEVIL_P3_HEAD_WHINCE_E){
            if(want(heads.pages[HeadDetail::base(DEVIL_P3_HEAD_GRIMACE)]))return true;
        }
        if(base>=0 && id>=DEVIL_P3_HEAD_GRIMACE && id<=DEVIL_P3_HEAD_WHINCE_E){
            const auto& a=DEVIL_P3_ANIMS[id];
            const int k=s.enemy.anim_time>0.f?int(s.enemy.anim_time*a.fps):0;
            for(int n:{0,4,8}){
                if(!a.loop && k+n>=a.count)break;
                const int page=base+((k+n)%a.count)/4;
                if(page<50 && want(heads.pages[page]))return true;
            }
            if(heads.pump())return true;
        }
    }
    if(d.boss_state==8 && heads.enabled){
        const int id=d.p3_head_anim;
        if(id==DEVIL_P3_HEAD_BOMB_L || id==DEVIL_P3_HEAD_BOMB_R){
            if(heads.pump())return true;
        }else if(id==DEVIL_P3_HEAD_IDLE || id==DEVIL_P3_HEAD_INTRO){
            // Keep both first poses available, but reserve the next read
            // for the idle loop before it crosses an atlas boundary.
            if(id==DEVIL_P3_HEAD_IDLE){
                const auto& a=DEVIL_P3_ANIMS[id];
                const int k=s.enemy.anim_time>0.f?int(s.enemy.anim_time*a.fps):0;
                for(int n:{1,3,5}){
                    const auto page=DEVIL_P3_FRAMES[a.start+(k+n)%a.count].page;
                    if(want(assets.devil_p3[page]))return true;
                }
            }
            for(int i:{0,9,18})if(want(heads.pages[i]))return true;
        }
    }
    if(d.boss_state==4 && attacks.active){
        if(devilExtra.dragonActive){
            // Two drawings per sheet at 24 poses per second: have the first eight before it strikes, in every
            // attack (dragon_timer keeps the value of the previous one).
            if(d.dragon_state && devilExtra.pump(false))return true;
            if(attacks.pump())return true;
            if(!d.dragon_state && d.sub_phase<2)
                for(int i:{0,1,2,3})if(want(devilExtra.hdPages[DevilExtraDetail::sharpFirst+i]))return true;
            return false;
        }
        const auto start=DEVIL_P1_ANIMS[DEVIL_P1_DRAGON_ATK].start;
        if(d.dragon_timer<=0.f){
            const auto page=tiles1[start].page;
            if(page && want(attacks.pages[page-1]))return true;
        }
        if(attacks.pump())return true;
    }
    // Lo que ya se esta dibujando con la hoja normal va antes que preparar el clip siguiente.
    return attacks.pump() || devilExtra.pump(false);
}
}
