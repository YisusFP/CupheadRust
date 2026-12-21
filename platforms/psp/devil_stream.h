#pragma once
#include "../../shared/assets.h"

// One bounded pass per prediction. Never cycle through the same pages
// indefinitely when the whole set does not fit in the PSP cache.
struct DevilStream {
    static constexpr int capacity=DEVIL_P1_ATLAS_PAGES+DEVIL_P3_ATLAS_PAGES+DEVIL_BG2_ATLAS_PAGES;
    const Sprite* pages[capacity]{};
    int count=0, next=0;
    DevilUpcoming last{};
    bool transition=false, valid=false;

    void add(const Sprite& s){
        for(int i=0;i<count;++i)if(pages[i]==&s)return;
        if(count<capacity)pages[count++]=&s;
    }
    void animation(const Sprite* atlas,const DevilSpriteFrame* frames,const SpriteAnimDef& anim){
        for(int i=0;i<anim.count;++i)add(atlas[frames[anim.start+i].page]);
    }
    void plan(const Assets& a,const DevilUpcoming& up,bool changing,bool skipBg2=false){
        if(valid && transition==changing && last.n1==up.n1 && last.n3==up.n3){
            bool same=true;
            for(int i=0;i<up.n1 && i<4;++i)same&=last.p1[i]==up.p1[i];
            for(int i=0;i<up.n3 && i<4;++i)same&=last.p3[i]==up.p3[i];
            if(same)return;
        }
        valid=true;
        transition=changing;
        last=up;
        count=next=0;
        if(changing){
            if(!skipBg2)for(const auto& page:a.devil_bg2)add(page);
            add(a.cuphead[CUPHEAD_ATLAS_PAGES]);
            animation(a.devil_p3,DEVIL_P3_FRAMES,DEVIL_P3_ANIMS[DEVIL_P3_HEAD_INTRO]);
        }
        if(up.n3)for(int i=0;i<DEVIL_P3_GROUP_COUNT[0];++i)add(a.devil_p3[i]);
        // An attack may start on a shared page outside its nominal group.
        // Ask for the first poses in playback order before the remaining effects.
        for(int i=0;i<up.n1 && i<4;++i)
            if(up.p1[i]<DEVIL_P1_ANIM_COUNT)
                animation(a.devil_p1,DEVIL_P1_FRAMES,DEVIL_P1_ANIMS[up.p1[i]]);
        for(int i=0;i<up.n3 && i<4;++i)
            if(up.p3[i]<DEVIL_P3_ANIM_COUNT)
                animation(a.devil_p3,DEVIL_P3_FRAMES,DEVIL_P3_ANIMS[up.p3[i]]);
        // The clap and trident end poses also reference shared pages.
        for(int i=0;i<up.n1 && i<4;++i){
            int id=up.p1[i];
            if(id==DEVIL_P1_RAM_START || id==DEVIL_P1_TRIDENT_START)
                animation(a.devil_p1,DEVIL_P1_FRAMES,DEVIL_P1_ANIMS[
                    id==DEVIL_P1_RAM_START?DEVIL_P1_RAM_END:DEVIL_P1_TRIDENT_END]);
        }
        for(int i=0;i<up.n1 && i<4;++i)if(up.p1[i]<DEVIL_P1_ANIM_COUNT){
            int g=DEVIL_P1_ANIM_GROUP[up.p1[i]];
            for(int k=0;k<DEVIL_P1_GROUP_COUNT[g];++k)add(a.devil_p1[DEVIL_P1_GROUP_FIRST[g]+k]);
        }
        for(int i=0;i<up.n3 && i<4;++i)if(up.p3[i]<DEVIL_P3_ANIM_COUNT){
            if(up.p3[i]==DEVIL_P3_HEAD_TRANS_A){
                animation(a.devil_p3,DEVIL_P3_FRAMES,DEVIL_P3_ANIMS[DEVIL_P3_HAND_LOOP]);
                animation(a.devil_p3,DEVIL_P3_FRAMES,DEVIL_P3_ANIMS[DEVIL_P3_HEAD_GRIMACE]);
            }
            int g=DEVIL_P3_ANIM_GROUP[up.p3[i]];
            for(int k=0;k<DEVIL_P3_GROUP_COUNT[g];++k)add(a.devil_p3[DEVIL_P3_GROUP_FIRST[g]+k]);
        }
    }
};
