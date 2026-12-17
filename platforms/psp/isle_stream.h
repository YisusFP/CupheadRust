#pragma once
#include "island.h"
void warm_page(Sprite sprite);
bool poll_page();
bool queue_page(Sprite sprite);
bool menu_prefetch(int&);

template<int N> inline void preload(const Sprite(&pages)[N]){
    for(auto s:pages) warm_page(s);
}

inline void warm_world(const WorldMapAssets& a){
    // Base and character are sampled every frame. The water cycles over
    // sixteen different pages even when the camera is completely still.
    preload(a.base_tiles);warm_page(a.cuphead);
    preload(a.top_tiles);preload(a.ent_pages);preload(a.obs_pages);
    preload(a.wat_pages);preload(a.card_coin);
    warm_page(a.glyph_box);warm_page(a.glyph_tail);warm_page(a.glyph_circle);
    warm_page(a.entry_font_pages[0]);
    warm_page(a.fonts.tex[BMF_VOGUE_EXTRABOLD]);
    warm_page(a.fonts.tex[BMF_MEMPHIS_MEDIUM]);
}
inline void warm_card(const WorldMapAssets& a,uint8_t e){
    warm_page(a.card_fader);preload(a.card_selector);
    if(e==MAP_ENTRY_FOREST || e==MAP_ENTRY_TREE){
        warm_page(a.card_bg_platforming);
        preload(a.card_empty_slot);
    }else if(e>=1 && e<=5){
        warm_page(a.card_bg);warm_page(a.card_title[e-1]);
        warm_page(a.card_in);warm_page(a.card_tilde);warm_page(a.card_legal);
    }else warm_page(a.card_bg_general);
}
template<class Room> inline void warm_room(const Room& room){
    warm_page(room.bg);warm_page(room.fg);preload(room.cuphead);
    warm_page(room.glyph_box);warm_page(room.glyph_tail);warm_page(room.glyph_circle);
}

// One asynchronous read at a time. Leave normal loading available on a miss.
struct FrontStream{
    int splash=0,title=0,book=0,buttons=0;
    bool tailMarked=false;
    void next(Scene scene,SDL_Renderer& r,const TitleMenuAssets& a,
              const MenuState& menu,const IntroCutsceneAssets& b){
        const auto screen=menu.screen;
        if(!poll_page())return;
        if(scene==Title){
            if(screen==MENU_SCREEN_SPLASH && splash<MDHR_ATLAS_PAGES && menu.timer<5.f){
                char path[64];
                snprintf(path,sizeof path,"assets/title_menu/mdhr_splash_atlas_%d.gu",splash++);
                if(queue_page(load_sprite(&r,path,SDL_BLENDMODE_BLEND)))return;
            }
            if(screen==MENU_SCREEN_SPLASH && menu.timer<5.15f)return;
            // Splash pages are packed by size, not animation order. Protect
            // the remaining frames as title textures enter the same cache.
            if(screen==MENU_SCREEN_SPLASH && !tailMarked){
                tailMarked=true;
                const int first=std::min(MDHR_FRAME_COUNT-1,int((menu.timer-2.f)*24.f));
                for(int k=first;k<MDHR_FRAME_COUNT;++k){
                    char path[64];
                    const int page=MDHR_SPRITES[MDHR_LOGO_SEQ[k]].page;
                    snprintf(path,sizeof path,"assets/title_menu/mdhr_splash_atlas_%d.gu",page);
                    auto s=load_sprite(&r,path,SDL_BLENDMODE_BLEND);
                    if(s.tex && s.tex->slot>=0)warm_page(s);
                }
            }
            if(screen==MENU_SCREEN_SPLASH || screen==MENU_SCREEN_TITLE){
                if(menu_prefetch(title))return;
                if(screen==MENU_SCREEN_TITLE){
                    while(buttons<5){
                        Sprite s={};
                        switch(buttons++){
                        case 0:s=a.fonts.tex[BMF_VOGUE_EXTRABOLD];break;
                        case 1:s=a.ui_official;break;
                        case 2:s=load_sprite(&r,"assets/title_menu/slot_select_atlas_0.gu",SDL_BLENDMODE_BLEND);break;
                        case 3:s=load_sprite(&r,"assets/ui_atlas_4.gu",SDL_BLENDMODE_BLEND);break;
                        case 4:s=load_sprite(&r,"assets/ui_atlas_3.gu",SDL_BLENDMODE_BLEND);break;
                        }
                        if(queue_page(s))return;
                    }
                }
            }
        }else if(scene==Book){
            while(book<INTRO_CUTSCENE_PAGES*2-1){
                int k=book++;
                if(queue_page((k&1)?b.turn_sheets[k/2]:b.pages[k/2]))return;
            }
        }
    }
};
