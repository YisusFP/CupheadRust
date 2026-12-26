#pragma once
bool blimp_detail_complete();
#include <initializer_list>
#include "../../shared/assets.h"

void warm_page(Sprite);
void deprioritize_page(Sprite);
bool queue_page(Sprite,bool);
bool keep_rows(Sprite,const SpriteFrame&);

// Rebuild the opening set during loading, including after Retry. Keep
// active pages more recent than the pages needed later in the fight.
struct FightStream {
    const Sprite* pending[48]{};
    unsigned count=0,next=0;
    int phase=-1;
    bool released=false;
    void add(const Sprite& page){
        if(count<48)pending[count++]=&page;
    }
    void reset(const Assets& a,bool plane){
        phase=-1;
        count=next=0;
        released=false;
        if(plane){
            for(int i=BLIMP_GROUP_FIRST[5];i<BLIMP_ATLAS_PAGES;++i)deprioritize_page(a.blimp[i]);
            for(auto p:a.blimp_extra)warm_page(p);
            for(int i=0;i<BLIMP_GROUP_FIRST[2];++i)warm_page(a.blimp[i]);
        }else{
            for(auto p:a.frogs_morph)deprioritize_page(p);
            deprioritize_page(a.frogs_slot);
            deprioritize_page(a.frogs_slot_flash);
            // Pages 22-23 are death poses, 24 is the fan. Load those later.
            // The intro poses are warmed by warm_opening after the cards.
            for(auto p:a.frogs_bg)warm_page(p);
            for(auto p:a.cuphead)warm_page(p);
        }
        warm_page(a.explo[0]);
        warm_page(a.hud);
        for(auto p:a.ui)warm_page(p);
    }
    bool change(int target){
        if(phase==target)return false;
        phase=target;
        count=next=0;
        return true;
    }
    void advance(const Assets& a,const GameState& s){
        if(!released && s.intro_state==INTRO_STATE_FIGHT){
            for(auto page:a.ui)deprioritize_page(page);
            released=true;
        }
        // Only one outstanding async read. A bounded pass prevents thrashing
        // if a smaller cache cannot hold every optional animation.
        while(next<count)if(queue_page(*pending[next++],true))break;
    }
    void frogs(const Assets& a,const GameState& s,const FrogsView& v){
        const bool simple=s.difficulty==0;
        const bool near=s.enemy.max_hp>0 && s.enemy.hp<=s.enemy.max_hp*.46f;
        const int target=v.morph_active?4:v.state==2?3:near?2:v.state==1?1:0;
        if(change(target)){
            if(target<3){
                // The visible clips now predict their next HD or base tile.
                if(target==1)add(a.frogs[24]);
                if(simple){add(a.frogs[22]);add(a.frogs[23]);}
            }
            if(!simple && target>=2 && target<4){
#ifdef CUPHEAD_PSP_OPT
                // The outgoing pose still draws while the morph begins.
                add(a.frogs[7]);
#endif
                for(int i:{0,1,7,8,9})add(a.frogs_morph[i]);
            }
            if(!simple && target>=3){
                add(a.frogs_slot);
                add(a.frogs_slot_flash);
                // Once the machine is visible the renderer predicts its
                // actual attack layers instead of warming every base sheet.
            }
        }
        advance(a,s);
    }
    void blimp(const Assets& a,const GameState& s,const BlimpView& v){
        // The Rust timeline skips Moon in Simple. The threshold below is
        // a prefetch lead only, never a change to the boss transition.
#ifdef CUPHEAD_PSP_OPT
        // Moon is requested at 34%. At 48% the intervening Generic
        // animation evicted these layers before the morph could use them.
        const bool near=s.difficulty!=0 && v.max_hp>0 && v.hp<=.36f*v.max_hp;
        if(near && !v.moon_started){
            extern void live_touch(Sprite);
            if(blimp_detail_complete()){
                // The twelve night layers enter in the frame where the moon appears.
                static const uint16_t night[]={BBG_SKY_NIGHT,BBG_STARS_NIGHT_0001,BBG_STARS_NIGHT_0003,
                    BBG_STARS_NIGHT_0002,BBG_LIGHT_HILLS_NIGHT,BBG_DARK_HILLS_NIGHT,BBG_MIST_NIGHT_0001,
                    BBG_MIST_NIGHT_0002,BBG_CLOUDS_NIGHT_0003,BBG_CLOUDS_NIGHT_0002,BBG_CLOUDS_NIGHT_0001,
                    BBG_CLOUDS_NIGHT_0004};
                for(int id:night){
                    const auto& f=BLIMP_FRAMES[BLIMP_ANIMS[id].start];
                    if(!keep_rows(a.blimp[f.page],f) && next>=count){add(a.blimp[f.page]);break;}
                }
            }else for(int i:{30,32,29,24})live_touch(a.blimp[i]);
        }
#else
        const bool near=s.difficulty!=0 && v.max_hp>0 && v.hp<=.48f*v.max_hp;
#endif
        const int target=v.moon_started?3:near?2:
            (v.max_hp>0 && v.hp<=.80f*v.max_hp)?1:0;
        if(change(target)){
            if(target<3){
                for(int i=7;i<15;++i)add(a.blimp[i]);
                if(target==0){
                    int g=s.difficulty==2?3:2;
                    for(int i=0;i<BLIMP_GROUP_COUNT[g];++i)add(a.blimp[BLIMP_GROUP_FIRST[g]+i]);
                }else if(target==1){
                    for(int i=18;i<23;++i)add(a.blimp[i]);
                }
            }
            if(target>=2){
                for(int i=15;i<23;++i)deprioritize_page(a.blimp[i]);
                // Morph, smoke and stars enter together. The rest of the
                // moon animation can stream once the lady leaves the scene.
#ifdef CUPHEAD_PSP_OPT
                // Do not restart the morph queue when Moon becomes visible.
                if(blimp_detail_complete()){
                    // Noche, estrellas y ovnis. La luna sale del banco HD.
                    if(target==2)for(int i:{24,23,28,26,25,27})add(a.blimp[i]);
                }else if(target==2)for(int i:{30,32,29,24,28,23,26})add(a.blimp[i]);
                else for(int i:{31,33,34})add(a.blimp[i]);
#else
                for(int i:{30,32,29,24,28,23,26,31,33,34})add(a.blimp[i]);
#endif
                if(target==3){
                    for(int i=7;i<15;++i)deprioritize_page(a.blimp[i]);
                    if(blimp_detail_complete())for(int i:{29,36,35})add(a.blimp[i]);
                    else for(int i:{35,38,39,40,27,37,36,25})add(a.blimp[i]);
                }
            }
        }
        advance(a,s);
    }
};
