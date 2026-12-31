#pragma once
#include "island.h"
#include "film.h"
void warm_page(Sprite sprite);
void mug_warm_map();
bool poll_page();
bool queue_page(Sprite sprite);
bool queue_page(Sprite sprite,bool asyncOpen);
bool menu_prefetch(int&,int passes);
void menu_prepare();
bool menu_warm();
bool iris_native();
bool menu_covered(const SDL_Texture*);
extern bool psp_full_fonts;

template<int N> inline void preload(const Sprite(&pages)[N]){
    for(auto s:pages) warm_page(s);
}

// Con letra nitida se dibuja la hoja full_ (bitmap_font.cpp en stage_isle.py), no la base.
inline Sprite title_font(SDL_Renderer& r,Sprite base,const char* name){
    if(!psp_full_fonts)return base;
    char path[48];
    snprintf(path,sizeof path,"assets/fonts/full_%s.gu",name);
    return load_sprite(&r,path,SDL_BLENDMODE_BLEND);
}
inline void warm_title_font(SDL_Renderer& r,Sprite base,const char* name){warm_page(title_font(r,base,name));}

// Titulo con el que empiezan los de cada isla en WorldMapAssets::card_title: van todos en su hoja.
inline int first_card_title(uint8_t world){return world==4?17:world==3?10:world==2?5:0;}
inline void warm_world(SDL_Renderer& r,const WorldMapAssets& a){
    // Base, personaje, edificios, agua y el atlas comun de tarjetas/monedas/globos (1 sola hoja 3/8)
    // mas la hoja de titulos de la isla actual y las fuentes full_ reales (sin cargar bitmap_ sin uso).
    preload(a.base_tiles);preload(a.isle_base);
    if(gu_mugman())mug_warm_map();
    warm_page(a.cuphead); // Mugman tambien: algun cuadro no esta en sus hojas.
    preload(a.top_tiles);preload(a.ent_pages);preload(a.obs_pages);
    preload(a.wat_pages);preload(a.isle_pages);
    warm_page(a.card_bg); // calienta map_ui_common_nat.gu (monedas, tarjetas, globos, iconos y dialogos)
    const int first=first_card_title(a.world);
    if(!a.card_title_language) warm_page(a.card_title[first]); // calienta map_titles_w<N>_nat.gu
    warm_title_font(r,a.fonts.tex[BMF_VOGUE_EXTRABOLD],"vogue_extrabold");
    warm_title_font(r,a.fonts.tex[BMF_MEMPHIS_MEDIUM],"memphis_medium");
}
// Lo que puede salir al pulsar un boton en el mapa: tarjetas, dialogos y menu de equipo. Son pocas hojas y casi siempre
// caben con el terreno: se leen detras de la pantalla de carga y, si algo las desalojo, en segundo plano (map_prefetch).
struct MapReady {
    enum Use : uint8_t { Equip=1, Talk=2, Card=4 };
    static constexpr int most=8;
    Sprite list[most];
    uint8_t use[most];
    int count=0;
    void add(Sprite s,uint8_t uses){
        if(s.tex && s.tex->source)s.tex=s.tex->source; // Una pieza de map_ui: cuenta su hoja.
        if(!s.tex || count==most)return;
        list[count]=s;use[count++]=uses;
    }
};
inline void warm_card(const WorldMapAssets& a,uint8_t e){
    warm_page(a.card_fader); // rayos del fondo y rotulos
    warm_page(a.card_bg); // map_ui_common_nat.gu ya trae selectores, fondos, monedas y ranuras
    if(map_entry_has_difficulty(e))
        warm_page(a.card_title[e>=MAP_ENTRY_BARONESS?map_entry_title(e):e-1]);
}
template<class Room> inline void warm_room(const Room& room){
    warm_page(room.bg);warm_page(room.fg);preload(room.cuphead);
    warm_page(room.glyph_box);warm_page(room.glyph_tail);warm_page(room.glyph_circle);
}

void map_prefetch(); // island_map.cpp

// One asynchronous read at a time. Leave normal loading available on a miss.
struct FrontStream{
    int splash=0,title=0,book=0,buttons=0;
    bool tailMarked=false;
    void next(Scene scene,SDL_Renderer& r,const TitleMenuAssets& a,
              const MenuState& menu,const IntroCutsceneAssets& b,Film& film){
        const auto screen=menu.screen;
        if(scene==Title){
            // El rollo del logo se abre con el primer cuadro del aviso: antes de cache_expand le quitaria una hoja.
            if(screen==MENU_SCREEN_SPLASH)film.open("splash");
            else if(film.active())film.close();
        }
        film.pump();
        if(!poll_page())return;
        // El logo manda: las hojas del titulo solo entran cuando el rollo lleva margen.
        if(!film.relaxed())return;
        if(scene==Title){
            const bool roll=film.active();
            if(!roll && screen==MENU_SCREEN_SPLASH && splash<MDHR_ATLAS_PAGES && menu.timer<5.f){
                char path[64];
                snprintf(path,sizeof path,"assets/title_menu/mdhr_splash_atlas_%d.gu",splash++);
                if(queue_page(load_sprite(&r,path,SDL_BLENDMODE_BLEND)))return;
            }
            if(!roll && screen==MENU_SCREEN_SPLASH && menu.timer<5.15f)return;
            // Splash pages are packed by size, not animation order. Protect
            // the remaining frames as title textures enter the same cache.
            if(!roll && screen==MENU_SCREEN_SPLASH && !tailMarked){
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
                if(menu_prefetch(title,1))return;
                // La letra y el circulo negro salen con la primera pulsacion: van antes que el menu.
                if(roll || screen==MENU_SCREEN_TITLE){
                    while(buttons<5){
                        Sprite s={};
                        const bool sharp=iris_native();
                        switch(buttons++){
                        case 0:s=title_font(r,a.fonts.tex[BMF_VOGUE_EXTRABOLD],"vogue_extrabold");break;
                        case 1:s=load_sprite(&r,sharp?"assets/ui_detail/iris_nat.gu":"assets/ui_atlas_4.gu",SDL_BLENDMODE_BLEND);break;
                        case 2:if(!sharp)s=load_sprite(&r,"assets/ui_atlas_3.gu",SDL_BLENDMODE_BLEND);break;
                        case 3:s=a.ui_official;break;
                        case 4:s=load_sprite(&r,"assets/title_menu/slot_select_atlas_0.gu",SDL_BLENDMODE_BLEND);break;
                        }
                        if(!menu_covered(s.tex) && queue_page(s,true))return;
                    }
                }
                // Titulo, letras, circulo y menus son 27 hojas de 32: con el rollo caben todas y llegan durante el logo.
                // Sin el rollo, el resto del menu espera al titulo: quitaria hojas sin usar.
                if(roll || screen==MENU_SCREEN_TITLE){
                    if(!iris_native())for(int k:{4,3}){
                        char path[32];
                        snprintf(path,sizeof path,"assets/ui_atlas_%d.gu",k);
                        if(queue_page(load_sprite(&r,path,SDL_BLENDMODE_BLEND),true))return;
                    }
                    if(menu_prefetch(title,2))return;
                }
            }
        }else if(scene==World){
            map_prefetch();
        }else if(scene==Book && !film.active()){
            while(book<INTRO_CUTSCENE_PAGES*2-1){
                int k=book++;
                if(queue_page((k&1)?b.turn_sheets[k/2]:b.pages[k/2]))return;
            }
        }
    }
};
