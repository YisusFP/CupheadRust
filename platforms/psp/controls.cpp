#include "island.h"
#include "boot_log.h"
#include <cerrno>
#include <cstdio>
#include <cstring>

namespace {
constexpr unsigned keys[]={PSP_CTRL_CROSS,PSP_CTRL_SQUARE,PSP_CTRL_CIRCLE,
                           PSP_CTRL_TRIANGLE,PSP_CTRL_LTRIGGER,PSP_CTRL_RTRIGGER};
constexpr int actions=6;
constexpr unsigned mask=keys[0]|keys[1]|keys[2]|keys[3]|keys[4]|keys[5];
struct Layout {
    char version[4]={'P','A','D','1'};
    unsigned char key[actions]={0,1,2,3,4,5};
};
static_assert(sizeof(Layout)==10);
Layout layout;
int row;
bool listening,failed;

bool read_layout(const char* path,Layout& out){
    FILE* f=fopen(path,"rb");
    if(!f)return false;
    Layout data;
    bool ok=fread(&data,1,sizeof(data),f)==sizeof(data) && fgetc(f)==EOF && !ferror(f);
    fclose(f);
    if(!ok || memcmp(data.version,"PAD1",4))return false;
    unsigned used=0;
    for(auto k:data.key){
        if(k>=actions || (used&(1u<<k)))return false;
        used|=1u<<k;
    }
    out=data;
    return true;
}

bool save_layout(const Layout& data){
    FILE* f=fopen("buttons.tmp","wb");
    if(!f){io_report("abrir_temp","buttons.tmp",errno);return false;}
    bool ok=fwrite(&data,1,sizeof(data),f)==sizeof(data);
    int werr=errno;
    if(fclose(f)!=0 || !ok){io_report("escribir_temp","buttons.tmp",errno?errno:werr);return false;}
    Layout check;
    if(!read_layout("buttons.tmp",check) || memcmp(&check,&data,sizeof(data))){
        io_report("verificar_temp","buttons.tmp",errno);
        return false;
    }
    const bool has_main=read_layout("buttons.dat",check);
    bool moved_old=false;
    if(has_main){
        if(read_layout("buttons.bak",check)){
            remove("buttons.old");
            if(rename("buttons.bak","buttons.old")!=0){
                io_report("respaldo_previo","buttons.old",errno);
                return psp_overwrite_file("buttons.tmp","buttons.dat");
            }
            moved_old=true;
        }
        if(rename("buttons.dat","buttons.bak")!=0){
            io_report("respaldo_ctrl","buttons.bak",errno);
            if(moved_old && rename("buttons.old","buttons.bak")!=0)
                io_report("restaurar_bak","buttons.bak",errno);
            return psp_overwrite_file("buttons.tmp","buttons.dat");
        }
    }else{
        remove("buttons.dat");
    }
    if(rename("buttons.tmp","buttons.dat")!=0){
        io_report("renombrar_ctrl","buttons.dat",errno);
        if(has_main){
            if(rename("buttons.bak","buttons.dat")!=0) io_report("restaurar_ctrl","buttons.dat",errno);
            if(moved_old && rename("buttons.old","buttons.bak")!=0)
                io_report("restaurar_bak","buttons.bak",errno);
        }
        return psp_overwrite_file("buttons.tmp","buttons.dat");
    }
    if(moved_old) remove("buttons.old");
    return true;
}

void apply(Layout next){
    failed=!save_layout(next);
    if(!failed)layout=next;
    listening=false;
}
}

void controls_init(){
    if(!read_layout("buttons.dat",layout) && !read_layout("buttons.bak",layout))
        layout=Layout{};
}

unsigned game_buttons(unsigned raw){
    unsigned mapped=raw&~mask;
    for(int i=0;i<actions;i++)
        if(raw&keys[layout.key[i]])mapped|=keys[i];
    return mapped;
}

// 0..5: X, cuadrado, circulo, triangulo, L, R.
int psp_action_button(int action){
    return action>=0 && action<actions?layout.key[action]:0;
}

// Menu navigation stays physical. Only the six gameplay actions are remapped.
void menu_step_psp(MenuState& m,const MenuInput& input,unsigned edge){
    if(m.screen!=MENU_SCREEN_OPT_CONTROLS){
        isle_menu(&m,&input,step);
        if(m.screen==MENU_SCREEN_OPT_CONTROLS){row=0;listening=failed=false;}
        return;
    }
    MenuInput idle={};
    idle.back=!listening && (input.back || (edge&PSP_CTRL_START));
    isle_menu(&m,&idle,step);
    if(idle.back)return;
    if(listening){
        if(edge&PSP_CTRL_START){listening=false;m.sfx_flags=MENU_SFX_BACK;return;}
        unsigned pressed=edge&mask;
        if(!pressed || (pressed&(pressed-1)))return;
        Layout next=layout;
        for(int j=0;j<actions;j++){
            if(keys[layout.key[j]]!=pressed)continue;
            next.key[row]=layout.key[j];
            next.key[j]=layout.key[row];
            break;
        }
        apply(next);
        m.sfx_flags=failed?MENU_SFX_LOCKED:MENU_SFX_SELECT;
    }else if(input.up || input.down){
        row=(row+(input.up?actions:1))%(actions+1);
        m.sfx_flags=MENU_SFX_MOVE;
    }else if(edge&PSP_CTRL_CROSS){
        failed=false;
        if(row==actions)apply(Layout{});
        else listening=true;
        m.sfx_flags=failed?MENU_SFX_LOCKED:MENU_SFX_SELECT;
    }
}

void draw_controls_psp(SDL_Renderer* r,const BitmapFontBank& fonts,bool es){
    static const char* names[2][actions]={
        {"JUMP","SHOOT","DASH","EX / SUPER","SWITCH WEAPON","LOCK AIM"},
        {"SALTAR","DISPARAR","DASH","EX / SUPER","CAMBIAR ARMA","FIJAR MIRA"}};
    static const char* buttons[2][actions]={
        {"X","SQUARE","CIRCLE","TRIANGLE","L","R"},
        {"X","CUADRADO","CIRCULO","TRIANGULO","L","R"}};
    const SDL_Color ink={51,40,36,255},red={163,33,27,255},cream={255,241,205,255};
    constexpr auto font=BMF_VOGUE_EXTRABOLD;
    bmf_draw_text(r,fonts,font,es?"CONTROLES":"CONTROLS",640,155,40,ink);
    for(int i=0;i<actions;i++){
        const auto color=i==row?red:ink;
        const float y=220.f+i*46.f;
        bmf_draw_text(r,fonts,font,names[es][i],402,y,32,color,false);
        bmf_draw_text_right(r,fonts,font,listening && i==row?"...":buttons[es][layout.key[i]],878,y,32,color);
    }
    bmf_draw_text(r,fonts,font,es?"RESTABLECER":"RESTORE DEFAULTS",640,528,33,row==actions?red:ink);
    const char* hint=failed?(es?"ERROR AL GUARDAR":"SAVE FAILED"):
        listening?(es?"PULSA UN BOTON      START  CANCELAR":"PRESS A BUTTON      START  CANCEL"):
        (es?"X  CAMBIAR      O  VOLVER":"X  CHANGE      O  BACK");
    bmf_draw_text(r,fonts,font,hint,640,674,31,cream);
}
