#pragma once
#include "../../shared/assets.h"

bool queue_page(Sprite sprite,bool asyncOpen);

// Only call after poll_page. A hit updates the LRU stamp without binding
// the texture. Stop at the first asynchronous request (one pending buffer).
template<int N>
static bool retain_pages(const Sprite (&pages)[N]){
    for(const auto& page:pages)if(queue_page(page,true))return true;
    return false;
}

// Con los fondos ligeros solo hacen falta las dos hojas de la cueva (grupo 1): el infierno trae las suyas.
static bool retain_devil_transition(const Assets& a,int phase,bool light=false){
    if(phase==6){
        if(queue_page(a.devil_p1[51],true))return true;
        if(queue_page(a.devil_bg[2],true))return true;
    }
    if(phase==6 || phase==7 || phase==8){
        if(light){
            if(phase!=8)for(int i=0;i<DEVIL_BG2_GROUP_COUNT[1];++i)
                if(queue_page(a.devil_bg2[DEVIL_BG2_GROUP_FIRST[1]+i],true))return true;
        }else if(retain_pages(a.devil_bg2))return true;
        if(queue_page(a.devil_p3[35],true))return true;
    }
    return false;
}

// Visit the next phase once. Repeatedly touching complete atlases would
// outrank the player's visible poses, even when the HD page replaces them.
static int plannedPhase=-1;
static unsigned planPage=0;
static void reset_veggie_plan(){plannedPhase=-1;planPage=0;}
static void anticipate_veggies(const Assets& a,const GameState& s){
    const int phase=s.enemy.phase;
    if(plannedPhase!=phase){plannedPhase=phase;planPage=0;}
    if(s.intro_state!=INTRO_STATE_FIGHT || phase>=2)return;
    if(s.enemy.anim_id!=5 && s.enemy.anim_id!=7 &&
       (s.enemy.max_hp<=0 || s.enemy.hp>s.enemy.max_hp*.40f))return;
    const bool onion=phase==0 && s.difficulty!=0;
    const Sprite* next=onion?a.onion:a.carrot;
    const unsigned total=onion?sizeof(a.onion)/sizeof(*a.onion):sizeof(a.carrot)/sizeof(*a.carrot);
    while(planPage<total){
        const Sprite& page=next[planPage++];
        if(page.tex && page.tex->slot<0 && queue_page(page,true))return;
    }
}
