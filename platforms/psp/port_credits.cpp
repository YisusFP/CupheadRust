#include "island.h"
#include "../../shared/version.h"
#include <cmath>

namespace {
constexpr int noticeFrames=720, fadeFrames=24, slideFrames=14, pageCount=4;
constexpr SDL_Color cream={255,241,205,255}, gold={251,210,99,255};
constexpr SDL_Color ink={49,36,29,255}, red={158,35,26,255};
constexpr auto heavy=BMF_VOGUE_EXTRABOLD;
constexpr auto body=BMF_VOGUE_BOLD;

struct Presentation {
    int notice, page, slide, turn;
    bool selected, closing;
};
Presentation view;

void shade(SDL_Renderer* r,int alpha){
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r,0,0,0,(Uint8)alpha);
    SDL_RenderFillRect(r,nullptr);
}

void sprite(SDL_Renderer* r,const Sprite& sheet,const SpriteFrame& f,float x,float y,float scale){
    if(!sheet.tex)return;
    SDL_Rect src={f.x,f.y,f.w,f.h};
    SDL_FRect dst={x-f.w*scale*.5f,y-f.h*scale*.5f,f.w*scale,f.h*scale};
    SDL_RenderCopyF(r,sheet.tex,&src,&dst);
}

struct Print {
    SDL_Renderer* r;
    const BitmapFontBank& fonts;
    bool es;
    float offset;
    float width;
    void line(float y,float size,SDL_Color color,const char* spanish,const char* english=nullptr,
              BitmapFontId font=heavy) const {
        const char* s=es||!english?spanish:english;
        float advance=bmf_measure_line(font,s,s+strlen(s),1.f);
        if(advance>0)size=std::min(size,width*BMF_DEFS[font].size/advance);
        bmf_draw_text(r,fonts,font,s,640,y+offset,size,color);
    }
};

void notice(SDL_Renderer* r,const TitleMenuAssets& a,bool es){
    SDL_SetRenderDrawColor(r,0,0,0,255);
    SDL_RenderClear(r);
    const Print p={r,a.fonts,es,0,1152};
    p.line(80,62,gold,"AVISO","NOTICE");
    p.line(171,38,cream,"Esta adaptación no oficial de Cuphead para PlayStation Portable",
                       "This unofficial adaptation of Cuphead for PlayStation Portable",body);
    p.line(216,38,cream,"es un homenaje sin fines de lucro hecho por un fan.",
                       "is a non-profit tribute made by a fan.",body);
    p.line(305,38,cream,"Los gráficos, las animaciones, la música, los efectos de",
                       "The artwork, animation, music, sound effects and other",body);
    p.line(350,38,cream,"sonido y demás recursos pertenecen a Studio MDHR.",
                       "original game assets belong to Studio MDHR.",body);
    p.line(395,38,cream,"El estudio no participa en este proyecto ni lo respalda.",
                       "This project is not affiliated with or endorsed by Studio MDHR.",body);
    p.line(484,38,cream,"Si disfrutas esta versión, apoya a sus creadores",
                       "If you enjoy this version, please support the creators",body);
    p.line(529,38,cream,"comprando el Cuphead original.",
                       "by purchasing the original Cuphead.",body);
    p.line(610,41,gold,"¡Gracias por jugar!","Thank you for playing!");
    p.line(680,28,cream,"X  OMITIR","X  SKIP");
    int fade=std::min(view.notice,noticeFrames-view.notice);
    if(fade<fadeFrames)shade(r,255-255*fade/fadeFrames);
}

void main_labels(SDL_Renderer* r,const TitleMenuAssets& a,const MenuState& m){
    // Use a single original alphabet so that the fourth label shares the
    // same cap height, spacing and selection tint as the other three.
    const Print p={r,a.fonts,m.language!=0,0,1050};
    const int cursor=view.selected?2:(m.main_cursor==2?3:m.main_cursor);
    const char* es[]={"INICIAR PARTIDA","OPCIONES","CRÉDITOS DEL PORT","SALIR"};
    const char* en[]={"START","OPTIONS","PORT CREDITS","EXIT"};
    for(int j=0;j<4;++j){
        const SDL_Color c={255,255,255,Uint8(j==cursor?255:135)};
        p.line(171.f+51*j,41,c,es[j],en[j]);
    }
    p.line(686,31,cream,"X  ACEPTAR","X  CONFIRM");
    if(m.timer<.4f)shade(r,int(255.f*(1.f-m.timer/.4f)));
}

void card(SDL_Renderer* r,const TitleMenuAssets& a,const MenuState& m){
    const float u=1.f-float(view.slide)/slideFrames;
    const float dy=700.f*u*u*u;
    shade(r,int(102*(1.f-u)));
    sprite(r,a.ui_official,MENU_UI_SPRITES[UI_OPTIONS_CARD],640,342+dy,1.17f);
    const int frame=int(m.world_time*24.f)%6;
    sprite(r,a.slot_page,SLOT_SPRITES[SLOT_CH_IDLE_SEQ[frame]],403,136+dy,.81f);
    sprite(r,a.slot_page,SLOT_SPRITES[SLOT_MM_IDLE_SEQ[frame]],877,136+dy,.81f);
    Print p={r,a.fonts,m.language!=0,dy,372};
    p.line(135,42,red,"CRÉDITOS DEL PORT","PORT CREDITS");
    p.width=574;
    switch(view.page){
    case 0:
        p.line(228,36,ink,"Adaptación para","Adapted for",body);
        p.line(272,42,ink,"PlayStation Portable");
        p.line(376,35,red,"HECHO POR:","MADE BY:");
        p.line(436,66,ink,"YisusFP e IA","YisusFP and AI");
        p.line(505,24,ink,"v" CUPHEAD_VERSION_STR " (" CUPHEAD_GIT_SHA ")",nullptr,body);
        break;
    case 1:
        p.line(218,38,red,"CÓMO SE HIZO","HOW IT WAS MADE");
        p.line(276,35,ink,"El código se hizo con IA,","The code was made with AI,",body);
        p.line(315,35,ink,"en Rust y C++, con la","in Rust and C++, with the",body);
        p.line(354,35,ink,"PSP Graphics Utility.",nullptr,body);
        p.line(414,35,ink,"Comparado cuadro por cuadro","Checked frame by frame",body);
        p.line(453,35,ink,"con el Cuphead original y","against the original Cuphead",body);
        p.line(492,35,ink,"probado en una PSP-1000.","and tested on a PSP-1000.",body);
        break;
    case 2:
        p.line(225,37,red,"JUEGO ORIGINAL","ORIGINAL GAME");
        p.line(289,60,ink,"Studio MDHR");
        p.line(377,34,red,"ARTE, ANIMACIÓN Y SONIDO","ART, ANIMATION AND SOUND");
        p.line(438,37,ink,"Gráficos, música y efectos de","Artwork, music and effects by",body);
        p.line(483,37,ink,"Studio MDHR y sus artistas","Studio MDHR and its artists",body);
        break;
    case 3:
        p.line(218,38,red,"AGRADECIMIENTOS","SPECIAL THANKS");
        p.line(281,36,ink,"A Studio MDHR por crear","To Studio MDHR for creating",body);
        p.line(324,36,ink,"esta maravillosa aventura.","this wonderful adventure.",body);
        p.line(391,36,ink,"A la comunidad homebrew","To the homebrew community",body);
        p.line(434,36,ink,"de PSP y a quienes mantienen","and everyone who keeps the",body);
        p.line(477,36,ink,"viva esta consola.","PSP alive.",body);
        break;
    }
    char folio[24];
    snprintf(folio,sizeof folio,p.es?"%d  DE  %d":"%d  OF  %d",view.page+1,pageCount);
    p.line(552,30,red,folio);
    if(view.turn)shade(r,view.turn*15);
    if(view.slide==slideFrames){
        p.width=1100;
        if(view.page==0)
            p.line(682,31,cream,"X  SIGUIENTE       O  VOLVER","X  NEXT       O  BACK");
        else if(view.page==pageCount-1)
            p.line(682,31,cream,"IZQ.  ANTERIOR       X  FIN       O  VOLVER","LEFT  PREVIOUS       X  FINISH       O  BACK");
        else
            p.line(682,31,cream,"IZQ.  ANTERIOR       X  SIGUIENTE       O  VOLVER","LEFT  PREVIOUS       X  NEXT       O  BACK");
    }
}

// Modo 1 HP: el que se elige para una partida nueva, o el que ya tiene la ranura marcada.
bool choosing_mode(const MenuState& m){
    return m.screen==MENU_SCREEN_PLAYER_SELECT && m.slot_cursor<3 && !m.slots[m.slot_cursor].used &&
           (m.pselect_phase==PSEL_ZOOM_IN || m.pselect_phase==PSEL_ACTIVE);
}

void mode_label(SDL_Renderer* r,const TitleMenuAssets& a,const MenuState& m){
    if(m.slot_cursor>=3)return;
    const Print p={r,a.fonts,m.language!=0,0,1100};
    char text[72];
    if(choosing_mode(m)){
        snprintf(text,sizeof text,p.es?"MODO:  %s":"MODE:  %s",challenge_name(island.new_mode,p.es));
        p.line(38,36,gold,text);
        p.line(72,25,cream,"ARRIBA O ABAJO:  CAMBIAR MODO","UP OR DOWN:  CHANGE MODE");
        return;
    }
    const auto& c=island.progress.challenge[m.slot_cursor];
    if(m.screen!=MENU_SCREEN_SLOTS || !m.slots[m.slot_cursor].used || c.mode==CHALLENGE_OFF)return;
    if(c.mode==CHALLENGE_BOSS)snprintf(text,sizeof text,"%s",challenge_name(c.mode,p.es));
    else snprintf(text,sizeof text,p.es?"%s   INTENTO %u":"%s   ATTEMPT %u",challenge_name(c.mode,p.es),c.attempts+1u);
    p.line(50,36,gold,text);
}

void card_input(MenuState& m,const MenuInput& in){
    if(view.closing){
        if(--view.slide==0)view.closing=false;
        return;
    }
    if(view.slide<slideFrames)++view.slide;
    if(view.turn)--view.turn;
    if(in.back || (in.confirm && view.page==pageCount-1)){
        view.closing=true;
        audio_play_sfx(*island.audio,island.clips.sfx_menu_card_down,.65f);
        return;
    }
    int direction=(in.left||in.up)?-1:(in.right||in.down||in.confirm)?1:0;
    int next=view.page+direction;
    if(direction && next>=0 && next<pageCount){
        view.page=next;
        view.turn=6;
        m.sfx_flags=MENU_SFX_MOVE;
    }
}
}

void port_title_begin(TitleMenuAssets& a,bool initial){
    view={};
    if(initial)view.notice=noticeFrames;
    bmf_load(&island.r,a.fonts,body);
}

bool port_card_active(){return view.slide>0;}

bool port_notice_step(const MenuInput& in){
    if(!view.notice)return false;
    if(in.confirm){
        int elapsed=noticeFrames-view.notice;
        view.notice=std::min(view.notice,std::max(1,std::min(elapsed,fadeFrames)));
    }
    return --view.notice>0;
}

void port_title_input(const MenuInput& in,unsigned edge){
    auto& m=island.menu;
    if(m.screen==MENU_SCREEN_MAIN){
        // The extra row lives between Options and Exit. Never pass its
        // confirmation to the three-item Rust menu or touch its save layout.
        bool insert=m.timer+step>=.75f &&
            ((m.main_cursor==1 && in.down) || (m.main_cursor==2 && in.up));
        if(view.selected || insert){
            MenuInput idle={};
            isle_menu(&m,&idle,step);
            if(view.slide)card_input(m,in);
            else if(insert && !view.selected){
                view.selected=true;
                m.sfx_flags=MENU_SFX_MOVE;
            }else if(in.up || in.down){
                view.selected=false;
                m.main_cursor=in.up?1:2;
                m.sfx_flags=MENU_SFX_MOVE;
            }else if(in.confirm){
                view.page=view.turn=0;
                view.slide=1;
                audio_play_sfx(*island.audio,island.clips.sfx_menu_card_up,.65f);
            }
            return;
        }
    }
    const bool arrived=m.screen!=MENU_SCREEN_PLAYER_SELECT;
    menu_step_psp(m,in,edge);
    if(arrived && m.screen==MENU_SCREEN_PLAYER_SELECT)island.new_mode=CHALLENGE_OFF;
    else if(choosing_mode(m) && (in.up || in.down)){
        island.new_mode=(island.new_mode+(in.down?1:CHALLENGE_MODES-1))%CHALLENGE_MODES;
        m.sfx_flags|=MENU_SFX_MOVE;
    }
}

void port_title_draw(TitleMenuAssets& a){
    auto* r=&island.r;
    auto& m=island.menu;
    if(view.notice){notice(r,a,m.language!=0);return;}
    if(m.screen==MENU_SCREEN_SPLASH && film_splash(r,m,a))return;
    if(m.screen!=MENU_SCREEN_MAIN){
        title_menu_render(r,m,a,nullptr);
        mode_label(r,a,m);
        return;
    }
    title_menu_render_bg(r,m,a,nullptr);
    if(view.slide)card(r,a,m);
    else main_labels(r,a,m);
}
