#pragma once
// Session-only settings. Neither the save nor controller mappings are modified.
extern bool vector_copy,vector_failed;
void toggle_vector_copy();
bool psp_full_fonts=true;
#ifdef CUPHEAD_PSP_DEV
bool psp_sync=false;
#else
bool psp_sync=true;
#endif
bool gu_nearest_filter();
void gu_toggle_filter();
unsigned gu_panel_mode();
bool hud_large();
void hud_trial_toggle();
bool psp_paused();
bool isle_detail_enabled();
void toggle_isle_detail();
extern bool far_scenery;
void gu_toggle_far();
#ifdef CUPHEAD_PSP_DEV
bool gu_hitboxes();
void gu_toggle_hitboxes();
#endif

#ifdef CUPHEAD_LIVE_ME
extern bool treeMeEnabled,treeMeFailed;
#endif
struct PspOptions {
    bool open=false;
#ifdef CUPHEAD_LIVE_ME
    static constexpr int rows=15;
#else
    static constexpr int rows=14;
#endif
    int row=0;
    bool handle(unsigned buttons,unsigned edge,bool menu){
#ifndef CUPHEAD_PSP_DEV
        (void)buttons;(void)edge;(void)menu;
        return false;
#else
        const unsigned lr=PSP_CTRL_LTRIGGER|PSP_CTRL_RTRIGGER;
        const bool shortcut=(edge&PSP_CTRL_START) && (buttons&lr)==lr;
        if(!open){
            if(!shortcut || !(menu || psp_paused()))return false;
            open=true;
        }else if(edge&(PSP_CTRL_CIRCLE|PSP_CTRL_START)){
            open=false;
            return true;
        }else if(edge&PSP_CTRL_UP)row=(row+rows-1)%rows;
        else if(edge&PSP_CTRL_DOWN)row=(row+1)%rows;
        else if(edge&(PSP_CTRL_LEFT|PSP_CTRL_RIGHT|PSP_CTRL_CROSS)){
            powerlab::restart();
            switch(row){
                case 0:for(int n=(edge&PSP_CTRL_LEFT)?3:1;n;--n)gu_toggle_stats();break;
                case 1:gu_toggle_filter();break;
                case 2:hud_trial_toggle();break;
                case 3:psp_full_fonts=!psp_full_fonts;break;
                case 4:if(powerlab::profile!=1)psp_sync=!psp_sync;break;
                case 5:toggle_isle_detail();break;
                case 6:powerlab::select((edge&PSP_CTRL_LEFT)?-1:1);
                    if(powerlab::profile==1)psp_sync=true;
                    break;
                case 7:lab_vfpu=!lab_vfpu;break;
                case 8:toggle_vector_copy();break;
                case 9:gu_toggle_culling();break;
                case 10:gu_toggle_pacing();break;
                case 11:gu_toggle_far();break;
                case 12:gu_toggle_hitboxes();break;
                case 13:gu_toggle_film_grain();break;
#ifdef CUPHEAD_LIVE_ME
                case 14:if(!treeMeFailed)treeMeEnabled=!treeMeEnabled;break;
#endif
            }
        }
        return true;
#endif
    }
    void draw()const{
        const char* panels[]={"Apagado","Solo FPS","Resumen","Detallado"};
        const char* labels[]={"Rendimiento","Filtro de imagen","Vida y cartas EX","Fuentes","Limite en combate","Jefes Isla 1","CPU / bateria","VFPU rotaciones","VFPU copias","Recorte de lo tapado","Tercer bufer","Fondos lejanos","Hitboxes","Grano de pelicula"
#ifdef CUPHEAD_LIVE_ME
            ,"Media Engine / niveles"
#endif
        };
        const char* values[]={panels[gu_panel_mode()],gu_nearest_filter()?"Nitido":"Bilineal",
            hud_large()?"Original 50%":"Clasico 37.5%",psp_full_fonts?"Originales":"Compactas",
            powerlab::profile==1?"60 (auto)":psp_sync?"60 FPS":"Libre",isle_detail_enabled()?"Mejorados":"Clasicos",
            powerlab::label(),
            lab_vfpu?"Prueba":"Normal",
            vector_failed?"Fallo / normal":vector_copy?"Prueba":"Normal",
            gu_culling()?"Activo":"Apagado",
            gu_pacing()?"Activo":"Apagado",
            far_scenery?"Ligeros":"Completos",
#ifdef CUPHEAD_PSP_DEV
            gu_hitboxes()?"Visibles":"Apagadas"
#else
            "Apagadas"
#endif
            ,gu_film_grain_on()?"Activo":"Apagado"
#ifdef CUPHEAD_LIVE_ME
            ,treeMeFailed?"Fallo / CPU":treeMeEnabled?"Proxima carga":"Apagado"
#endif
        };
        char buf[1152];
        int n=snprintf(buf,sizeof buf,"\n     CUPHEAD RUST    /    AJUSTES PSP\n     ----------------------------------------------\n");
        static_assert(sizeof(labels)/sizeof(*labels)==rows && sizeof(values)/sizeof(*values)==rows);
        for(int i=0;i<rows;++i)
            n+=snprintf(buf+n,sizeof buf-n,rows>14?"     %c  %-24s  %s\n":"     %c  %-24s  %s\n\n",row==i?'>':' ',labels[i],values[i]); // 34 lineas de alto
        snprintf(buf+n,sizeof buf-n,"     ----------------------------------------------\n     Arriba / Abajo   Elegir     Izq / Der o X   Cambiar\n     O o START   Volver          Solo esta sesion");
        gu_begin();
        SDL_Renderer r={{31,25,38,255},SDL_BLENDMODE_NONE};
        SDL_RenderClear(&r);
        gu_present(buf,nullptr);
    }
};
