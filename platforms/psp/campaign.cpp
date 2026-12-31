#include "live.h"
#include "island.h"
#include ".isle/lang.h"
#include "diagnostic.h"
#include "map_perf.h"
#include "loading.h"
#include "isle_stream.h"
#include ".isle/isle_cutscene.h"
#include "boot_log.h"
#include <algorithm>
#include <cerrno>
#include <cmath>

Island island;
void mug_warm(bool plane,bool devil,bool frogs);
void psp_player_pose_load(bool mug,bool warm);
namespace {
TitleMenuAssets title;
FrontStream stream;
Film film;
IntroCutsceneAssets book;
IntroCutsceneState intro;
IsleCutsceneAssets voyage;
IsleCutsceneState trip;
HouseAssets house;
HouseState room;
TutorialAssets tutorial;
TutorialState lesson;
bool shooting;
int old_x,old_y;
constexpr int irisFrames=40; // 0.667 s, igual que la transicion de PC
int irisLeft=0;
uint32_t lastStep=0;
int stepDebt=0;

// t: 1 abierto, 0 cerrado. Anillo negro alrededor de un circulo centrado.
void iris_mask(float t){
    auto*r=&island.r;
    const SDL_Color black={0,0,0,255};
    SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
    if(t<=0){
        SDL_SetRenderDrawColor(r,0,0,0,255);
        SDL_RenderFillRectF(r,nullptr);
        return;
    }
    constexpr int parts=24;
    constexpr float outer=800;
    const float inner=740*t;
    static const int order[6]={0,1,2,0,2,3};
    float c=1,s=0;
    for(int k=1;k<=parts;++k){
        const float a=k*(6.2831853f/parts),nc=cosf(a),ns=sinf(a);
        const SDL_Vertex v[4]={
            {{640+c*inner,360+s*inner},black,{0,0}},{{640+c*outer,360+s*outer},black,{0,0}},
            {{640+nc*outer,360+ns*outer},black,{0,0}},{{640+nc*inner,360+ns*inner},black,{0,0}}};
        SDL_RenderGeometry(r,nullptr,v,4,order,6);
        c=nc;s=ns;
    }
}

// Pasos de 1/60 s que tocan en este cuadro. Siempre al menos uno, para no perder pulsaciones.
int scene_steps(){
    const uint32_t now=sceKernelGetSystemTimeLow(),gap=now-lastStep;
    lastStep=now;
    if(gap>100000){stepDebt=0;return 1;} // carga, pausa o reposo
    stepDebt+=int(gap)-16667;
    int n=1;
    while(stepDebt>=8333 && n<4){stepDebt-=16667;++n;}
    stepDebt=std::max(-16667,std::min(16667,stepDebt));
    return n;
}

// Variantes que solo se oyen en la casa y el tutorial. Si falta memoria suena la primera.
void room_sounds(bool load){
    auto&b=island.clips;
    struct Extra {SoundClip* clip;const char* path;};
    const Extra extra[]={
        {&b.sfx_jump[1],"assets/audio/sfx_jump_02.wav"},{&b.sfx_jump[2],"assets/audio/sfx_jump_03.wav"},
        {&b.sfx_dash[1],"assets/audio/sfx_dash_02.wav"},{&b.sfx_dash[2],"assets/audio/sfx_dash_03.wav"},
        {&b.sfx_parry[1],"assets/audio/sfx_parry_02.wav"},{&b.sfx_land[1],"assets/audio/sfx_land_02.wav"}};
    for(const auto&e:extra){
        free_wav(e.clip);
        if(load)*e.clip=load_wav(e.path);
    }
}

void release() {
    Island& i=island;
    audio_stop_sfx(i.audio);
    music_close(i.audio);
    film.rewind_scene();
    if(i.scene==Title || i.scene==World)audio_preload_drop();
    switch(i.scene) {
    case Title: title_menu_free_assets(title); title={}; break;
    case Book: intro_cutscene_free_assets(book); book={}; break;
    case Voyage: isle_cutscene_free(voyage); break;
    case House: room_sounds(false); house_free_assets(house); house={}; break;
    case Tutorial: room_sounds(false); tutorial_free_assets(tutorial); tutorial={}; break;
    case Shop: case World: map_free(); break;
    default: break;
    }
    cache_reset();
    cache_errors=0;
    shooting=false;
}

bool profile_blocked;
bool recovering_invalid;

ProfileRead read_profile_checked(MenuState& menu, ProfileProgress& progress, const char* path) {
    const auto r=read_profile_file(menu,progress,path);
    if(r!=ProfileRead::Unreadable) return r;
    // Some PSP CFWs/SD drivers map a missing file to an errno other than ENOENT.
    // Only treat it as Missing when sceIoGetstat confirms FILE_NOT_FOUND (0x80010002).
    SceIoStat st={};
    const int rc=sceIoGetstat(path,&st);
    if(rc==int(0x80010002)) return ProfileRead::Missing;
    io_report("leer_perfil",path,rc<0?rc:errno);
    return ProfileRead::Unreadable;
}

bool load_island_profile(MenuState& menu, ProfileProgress& progress) {
    progress={};
    recovering_invalid=false;
    const auto main=read_profile_checked(menu,progress,"isla1.dat");
    if(main==ProfileRead::Complete) return true;
    const auto back=read_profile_checked(menu,progress,"isla1.bak");
    if(back==ProfileRead::Complete){
        recovering_invalid=main!=ProfileRead::Missing;
        return true;
    }
    return main==ProfileRead::Missing && back==ProfileRead::Missing;
}
bool exists(const char*file){
    FILE*f=fopen(file,"rb");
    if(!f) return false;
    fclose(f);
    return true;
}
}
// Si la tarjeta no deja cambiar nombres, copia y verifica por bloques (sin limite de tamano).
// El temporal solo se borra cuando la verificacion byte a byte cuadra.
bool psp_overwrite_file(const char*temp,const char*path){
    unsigned char a[256],b[256];
    FILE*src=fopen(temp,"rb");
    if(!src){io_report("abrir_temp",temp,errno);return false;}
    FILE*dst=fopen(path,"wb");
    if(!dst){const int e=errno;fclose(src);io_report("abrir_destino",path,e);return false;}
    bool wrote=false;
    size_t n=0,total=0;
    while((n=fread(a,1,sizeof a,src))>0){
        if(fwrite(a,1,n,dst)!=n){const int e=errno;fclose(src);fclose(dst);io_report("escribir_destino",path,e);return false;}
        total+=n;
    }
    const bool readErr=ferror(src)!=0;
    const int readCode=errno;
    fclose(src);
    const int closeErr=fclose(dst);
    const int closeCode=errno;
    if(readErr){io_report("leer_temp",temp,readCode);return false;}
    if(!total || closeErr){io_report("cerrar_destino",path,closeCode);return false;}
    wrote=true;
    src=fopen(temp,"rb");
    dst=fopen(path,"rb");
    if(!src || !dst){
        const int e=errno;
        if(src)fclose(src);
        if(dst)fclose(dst);
        io_report("verificar_abrir",path,e);
        return false;
    }
    size_t na=0,nb=0,verified=0;
    bool ok=wrote;
    while(ok){
        na=fread(a,1,sizeof a,src);
        nb=fread(b,1,sizeof b,dst);
        if(na!=nb || (na && memcmp(a,b,na))){ok=false;break;}
        if(!na)break;
        verified+=na;
    }
    if(ferror(src) || ferror(dst) || verified!=total)ok=false;
    const int ve=errno;
    fclose(src);
    fclose(dst);
    if(!ok){io_report("verificar_datos",path,ve);return false;}
    if(remove(temp)!=0)io_report("borrar_temp",temp,errno);
    return true;
}
namespace {
void play(const char*name,float vol) {
    char path[80];
    snprintf(path,sizeof path,"assets/audio/bgm_%s.wav",name);
    music_open_stream(island.audio,path,vol);
}
}

// FAT may reject replacing an existing destination. Never discard the last
// successful save until the temporary file has been closed and promoted.
int isle_commit(const char*temp,const char*path) {
    // Preserve the known-good backup until a new primary has been committed.
    if(profile_blocked) return -1;
    const char*bak=recovering_invalid?"isla1.bad":"isla1.bak";
    const char*old="isla1.old";
    const bool replace=exists(path);
    bool moved_old=false;
    if(replace){
        if(exists(bak)){
            if(exists(old)) remove(old);
            if(rename(bak,old)!=0){
                io_report("respaldo_previo",old,errno);
                if(!psp_overwrite_file(temp,path)) return -1;
                recovering_invalid=false;
                return 0;
            }
            moved_old=true;
        }
        if(rename(path,bak)!=0){
            io_report("respaldo",bak,errno);
            if(moved_old && rename(old,bak)!=0) io_report("restaurar_bak",bak,errno);
            if(!psp_overwrite_file(temp,path)) return -1;
            recovering_invalid=false;
            return 0;
        }
    }
    if(rename(temp,path)==0) {
        if(moved_old) remove(old);
        recovering_invalid=false;
        return 0;
    }
    io_report("cambiar nombre",path,errno);
    if(replace){
        if(rename(bak,path)!=0) io_report("restaurar",path,errno);
        if(moved_old && rename(old,bak)!=0) io_report("restaurar_bak",bak,errno);
    }
    if(!psp_overwrite_file(temp,path)) return -1;
    recovering_invalid=false;
    return 0;
}
int campaign_map_world(){return island.quick?1:profile_map_world(island.slot());}
void campaign_play_map_track(const char* name,float vol){play(name,vol);}
void campaign_play_map_music(){play(profile_map_track(island.slot()),.18f);}
void campaign_record_parry4(){
    if(island.quick)return;
    auto& p=island.slot();
    if(p.npc_flags&NPC_FLAG_W2_PARRY4)return;
    const auto prev=p;
    p.npc_flags|=NPC_FLAG_W2_PARRY4;
    island.remember();
    if(island.save_error)p=prev;
}
const char* campaign_fight_music(int choice, const char* fallback){
    const auto& p=island.slot();
    if(choice==10 && !island.quick && (profile_dice_gone(p) || (profile_map_world(p)!=2 && p.die_house_cleared)))
        return "dicegate_empty";
    return fallback;
}
bool Island::store(){
    // The shop ABI is u8. Keep pickup flags independent of the wallet.
    if(slot().coins>255) slot().coins=255;
    save_error=profile_blocked || !title_menu_save_profile(menu,progress);
    if(save_error)io_report(profile_blocked?"partida ilegible":"guardar","isla1.dat",errno);
    return !save_error;
}
void Island::remember(){
    auto&p=slot();
    profile_set_map_position(p,map.x,map.y);
    save().world=profile_map_world(p);
    save().percent=compute_completion_percent(p);
    store();
}
void Island::place(){
    auto&p=slot();
    map_init_world(&map,sceKernelGetSystemTimeLow()|1,profile_map_world(p));
    float x,y;
    if(profile_map_position(p,x,y))isle_place(&map,x,y);
    // Lo que ya estaba abierto no se vuelve a animar.
    obs={};obs.active_gate=-1;obs.seen_gates=profile_unlocked_gates(p);
}
bool Island::travel(uint8_t world, bool keep_pos){
    const SaveSlot prev_save=save();
    const SlotProgress prev_slot=slot();
    const ChallengeSlot prev_challenge=challenge();
    const MapState prev_map=map;
    const MapObstacleAnimState prev_obs=obs;
    if(keep_pos)profile_set_map_position(slot(),map.x,map.y);
    profile_travel(save(),slot(),world,keep_pos);
    challenge_reach_isle(challenge(),slot()); // antes de place y remember: guarda la entrada, no el sitio
    place();
    remember();
    if(save_error){
        save()=prev_save;
        slot()=prev_slot;
        challenge()=prev_challenge;
        map=prev_map;
        obs=prev_obs;
        return false;
    }
    return true;
}

ChallengeDeath Island::fall(uint8_t level){
    const auto result=challenge_apply_death(challenge(),save(),slot(),level);
    if(result==ChallengeDeath::Retry)return result;
#ifdef CUPHEAD_PSP_DEV
    if(result==ChallengeDeath::BackToStart)slot().coins=255; // como en una partida nueva de esta edicion
#endif
    pending=bound_for=0;
    profile_sync_filters(menu,progress);
    place();
    return result;
}

// Partidas anteriores no traen el bit 7: cualquier avance indica que la tetera ya dio la pocion.
bool kettle_intro_done(const SlotProgress& p){
    return p.map_flags || profile_isle1_unlocked_gates(p);
}

// Como en PC, el grano queda debajo del iris y del fundido, y falta en el segundo negro antes del logo.
void campaign_grain(){
    if(island.scene==Title && island.menu.screen==MENU_SCREEN_SPLASH && island.menu.timer<1.f)gu_skip_film_grain();
    else gu_film_grain();
}

void iris_close(){
    auto&i=island;
    irisLeft=0;
    audio_lock(i.audio);
    audio_set_shoot_loop_unlocked(i.audio,&i.clips.sfx_shoot_loop,false,0);
    audio_unlock(i.audio);
    shooting=false;
    for(int f=1;f<=irisFrames;++f){
        music_refill(i.audio);
        gu_begin();
        campaign_draw_scene();
        campaign_grain();
        iris_mask(1.f-float(f)/irisFrames);
        gu_present(nullptr,nullptr);
    }
}

void Island::enter(Scene next,int spawn) {
    const unsigned enterStart=perf::now();
    const bool same_map=(scene==World && next==Shop)||(scene==Shop && next==World);
#ifdef CUPHEAD_LIVE
    live::Event transition(!live::started ? live::Start :
        (scene==Playing && next!=Playing ? live::Return : live::SceneLoad));
#endif
    LoadingScreen loading(next!=Playing && (next!=Title || spawn!=0));
    if(!same_map) release();
    else audio_stop_sfx(audio);
    scene=next;
    stream={};
    const uint32_t seed=sceKernelGetSystemTimeLow()|1;
    const bool mug=save().is_mugman;
    game_log_scene(int(next),mug);
    if(next==House || next==Tutorial || next==World)gu_character(mug); // En las peleas lo elige campaign_enter.
    if(next!=Voyage)bound_for=0;
    switch(next){
    case Title:
        menu_init(&menu,spawn!=0);
        profile_blocked=!load_island_profile(menu,progress);
        profile_sync_filters(menu,progress);
        save_error=profile_blocked || (spawn!=0 && save_error);
        menu_prepare();
        title_menu_load_base(&r,title);
        port_title_begin(title,!spawn);
        if(spawn){
            title_menu_sync_stage(&r,title,menu.screen);
            if(!menu_warm())preload(title.title_pages);
            if(iris_native())warm_page(load_sprite(&r,"assets/ui_detail/iris_nat.gu",SDL_BLENDMODE_BLEND));
            warm_title_font(r,title.fonts.tex[BMF_VOGUE_EXTRABOLD],"vogue_extrabold");
            play("title",.24f);
        }else{
            warm_title_font(r,title.fonts.tex[BMF_VOGUE_EXTRABOLD],"vogue_extrabold");
            warm_title_font(r,title.fonts.tex[BMF_VOGUE_BOLD],"vogue_bold");
            // La musica entra con el fundido del logo: abrir su archivo ahi eran ~200 ms parados.
            audio_preload(nullptr,0,"assets/audio/bgm_title.wav",.24f);
        }
        quick=false;
        pending=0;
        break;
    case Book:
        intro_cutscene_load_assets(&r,book);
        warm_page(book.arrow);
        if(film.open("book"))film.fill();
        else preload(book.open_sheets);
        intro_cutscene_init(intro,seed);
        play("intro_cutscene",.24f);
        break;
    case Voyage:
        isle_cutscene_init(trip);
        if(!isle_cutscene_load(&r,voyage,bound_for)){
            boot_log("escena de la isla: falta assets/isle_cut_w*.bin, se viaja sin ella");
            trip.done=true;
            break;
        }
        if(menu.language)warm_title_font(r,voyage.fonts.tex[BMF_HENRIETTE],"henriette");
        for(int shot=0;shot<2 && shot<voyage.shot_count;++shot){
            uint8_t need[ISLE_CUT_PAGES];
            const int n=isle_cutscene_shot_pages(voyage,shot,need);
            for(int k=0;k<n;++k)warm_page(voyage.pages[need[k]]);
        }
        play(bound_for==3?"dicegate_empty":"tutorial",.20f); // MUS_DiceGate_Empty y MUS_Tutorial
        break;
    case House:
        house_load_assets(&r,house,mug);
        mug_warm(false,false,false);
        psp_player_pose_load(mug,true);
        warm_room(house);preload(house.kettle);preload(house.power_up);warm_page(house.hud);
        warm_page(house.speech_box);warm_page(house.speech_tail);warm_page(house.speech_arrow);
        warm_title_font(r,house.fonts.tex[BMF_FELIX_REGULAR],"felix_regular");
        warm_title_font(r,house.fonts.tex[BMF_VOGUE_EXTRABOLD],"vogue_extrabold");
        room_sounds(true);
        house_init(&room,seed,spawn);
        house_set_talk(&room,profile_kettle_talk(slot()));
        play(profile_piano_enabled(slot())?"house_piano":"house",.20f);
        break;
    case Tutorial:
        tutorial_load_assets(&r,tutorial,mug);
        room_tab_preload(0);
        mug_warm(false,false,false);
        psp_player_pose_load(mug,true);
        warm_room(tutorial);preload(tutorial.atlas);warm_page(tutorial.hud);
        room_sounds(true);
        tutorial_init(&lesson,seed);
        lesson.coin_collected=slot().map_flags&MAP_FLAG_TUT_COIN;
        play("tutorial",.20f);
        break;
    case World: case Shop:
        map_load();
        if(next==Shop)play("shop",.22f);
        else campaign_play_map_music();
        break;
    case Playing: break;
    }
    irisLeft=!same_map && (next==House || next==Tutorial || next==World || next==Voyage)?irisFrames:0;
    if(next==World)perf::map_enter(enterStart);
}

void campaign_boot(AudioEngine& audio) {
    auto&i=island;
    i.audio=&audio;
    i.scene=Playing;
    auto& b=i.clips;
    b.sfx_menu_select=load_wav("assets/audio/sfx_menu_select.wav");
    b.sfx_menu_move=load_wav("assets/audio/sfx_menu_move.wav");
    b.sfx_menu_card_up=load_wav("assets/audio/sfx_menu_card_up.wav");
    b.sfx_menu_card_down=load_wav("assets/audio/sfx_menu_card_down.wav");
    b.sfx_jump[0]=load_wav("assets/audio/sfx_jump.wav");
    b.sfx_dash[0]=load_wav("assets/audio/sfx_dash.wav");
    b.sfx_parry[0]=load_wav("assets/audio/sfx_parry.wav");
    b.sfx_shoot=load_wav("assets/audio/sfx_shoot.wav");
    b.sfx_shoot_loop=load_wav("assets/audio/sfx_shoot_loop.wav");
    b.sfx_ex_fire[0]=load_wav("assets/audio/sfx_ex_fire.wav");
    b.sfx_ex_hit[0]=load_wav("assets/audio/sfx_ex_hit.wav");
    b.sfx_parry_full=load_wav("assets/audio/sfx_parry_full.wav");
    b.sfx_land[0]=load_wav("assets/audio/sfx_land.wav");
    trace_first("common sounds");
    i.enter(Title);
}

void apply_menu_volume(){
    auto&i=island;auto&m=i.menu;
    const float master=menu_slider_gain(m.master_vol);
    const int bgm=(int)(256*master*menu_slider_gain(m.music_vol));
    const int sfx=(int)(256*master*menu_slider_gain(m.sfx_vol));
    if(bgm!=i.audio->music_gain || sfx!=i.audio->sfx_gain){
        audio_lock(i.audio);
        i.audio->music_gain=bgm;
        i.audio->sfx_gain=sfx;
        audio_unlock(i.audio);
    }
}

// SceneLoader.Transition.Fade al salir de la escena (0,4 s, como en PC).
static void fade_close(){
    auto&i=island;
    irisLeft=0;
    for(int f=1;f<=24;++f){
        music_refill(i.audio);
        gu_begin();
        campaign_draw_scene();
        campaign_grain();
        SDL_SetRenderDrawBlendMode(&i.r,SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(&i.r,0,0,0,Uint8(255*f/24));
        SDL_RenderFillRectF(&i.r,nullptr);
        gu_present(nullptr,nullptr);
    }
}

// Las hojas del plano que se ve y las de los siguientes, en el orden en que salen y una lectura a la vez. queue_page renueva
// las que ya estan: asi la cache suelta las de los planos pasados. No mas de 26, que caben siempre junto a la letra.
static void voyage_stream(){
    static uint8_t list[26];
    static int count=0,shot=-1;
    if(!voyage.file){shot=-1;return;}
    if(shot!=trip.shot){
        shot=trip.shot;
        count=0;
        uint64_t seen=0;
        for(int s=shot;s<voyage.shot_count;++s){
            uint8_t need[ISLE_CUT_PAGES];
            const int n=isle_cutscene_shot_pages(voyage,s,need);
            for(int k=0;k<n && count<int(sizeof list);++k){
                if(seen>>need[k]&1)continue;
                seen|=uint64_t(1)<<need[k];
                list[count++]=need[k];
            }
        }
    }
    if(!poll_page())return;
    for(int k=0;k<count;++k)if(queue_page(voyage.pages[list[k]],true))return;
}

// title_menu_render_bg (MENU_SCREEN_SPLASH) con los cuadros del rollo. Mismos tiempos.
bool film_splash(SDL_Renderer* r,const MenuState& m,TitleMenuAssets& a){
    if(!film.active())return false;
    constexpr float wait=1.f,fade=1.f,end=wait+fade+100.f/24.f;
    if(m.timer>=end){
        static MenuState stage;
        stage=m;
        stage.screen=MENU_SCREEN_TITLE;
        title_menu_render_bg(r,stage,a,nullptr);
        film.draw(MDHR_FRAME_COUNT-1,int(255.f*std::max(0.f,1.f-(m.timer-end)/.4f)));
        return true;
    }
    SDL_SetRenderDrawColor(r,0,0,0,255);
    SDL_RenderClear(r);
    if(m.timer<wait)return true;
    film.draw(std::max(0,int((m.timer-wait-fade)*24.f)));
    if(m.timer<wait+fade){
        SDL_SetRenderDrawBlendMode(r,SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(r,0,0,0,Uint8(255.f*(1.f-(m.timer-wait)/fade)));
        SDL_RenderFillRect(r,nullptr);
    }
    return true;
}

void campaign_draw_scene(){
    auto&i=island;
    switch(i.scene){
    case Title:port_title_draw(title);break;
    case Book:
        if(film.active()){
            SDL_SetRenderDrawColor(&i.r,8,6,6,255);
            SDL_RenderClear(&i.r);
            film.draw(intro_cutscene_key(intro));
            intro_cutscene_render_overlay(&i.r,intro,book);
        }else intro_cutscene_render(&i.r,intro,book,nullptr);
        break;
    case House:house_render(&i.r,room,house,nullptr,false,false);break;
    case Tutorial:tutorial_render(&i.r,lesson,tutorial,nullptr,false,false);break;
    case World:case Shop:map_draw();break;
    case Voyage:isle_cutscene_render(&i.r,trip,voyage);break;
    default:break;
    }
}

void campaign_enter_quick(){
    island.quick=true;
    island.enter(Playing);
}
static int title_step(const MenuInput& mi,unsigned edge){
    auto&i=island;auto&m=i.menu;
#ifdef CUPHEAD_PSP_DEV
    if((edge&PSP_CTRL_SELECT) && m.screen<=MENU_SCREEN_MAIN && !port_card_active()){
        i.quick=true;
        i.enter(Playing);
        return FRONT_QUICK;
    }
#endif
    if(port_notice_step(mi))return FRONT_WAIT;
    const int n=m.slot_cursor;
    const auto old=m.slots[n];
    const auto prev=i.progress.slots[n];
    const auto prev_challenge=i.progress.challenge[n];
    const uint8_t old_master=m.master_vol, old_music=m.music_vol, old_sfx=m.sfx_vol, old_lang=m.language;
    trace_first("menu input");
    port_title_input(mi,edge);
    trace_first("menu updated");
    apply_menu_volume();
    trace_first("volume");
    title_menu_dispatch_audio(*i.audio,title,m,1);
    trace_first("title sound");
    if(m.action==MENU_ACT_QUIT) return FRONT_QUIT;
    if(m.action==MENU_ACT_SAVE_SLOTS){
        i.progress.slots[n]={};
        challenge_begin(i.progress.challenge[n],CHALLENGE_OFF);
        if(!i.store()){m.slots[n]=old; i.progress.slots[n]=prev; i.progress.challenge[n]=prev_challenge;}
        else profile_sync_filters(m,i.progress);
    }
    if(m.action==MENU_ACT_APPLY_OPTIONS && !i.store()){
        m.master_vol=old_master; m.music_vol=old_music; m.sfx_vol=old_sfx; m.language=old_lang;
        apply_menu_volume();
        lang_set(m.language);
    }
    if(m.action==MENU_ACT_START_NEW_GAME || m.action==MENU_ACT_CONTINUE_GAME){
        const uint8_t prev_active=i.active;
        i.active=m.active_slot;
        if(i.active>=3) {i.active=prev_active;return FRONT_WAIT;}
        bool fresh=m.action==MENU_ACT_START_NEW_GAME;
        if(fresh){
            i.slot()={};
            challenge_begin(i.challenge(),i.new_mode);
        }
#ifdef CUPHEAD_PSP_DEV
        // PSP test/dev edition. Refill on profile selection only, never on shop entry.
        i.slot().coins=255;
#endif
        if(!i.store()){
            m.slots[n]=old;i.progress.slots[n]=prev;i.progress.challenge[n]=prev_challenge;i.active=prev_active;
            m.pselect_phase=PSEL_ACTIVE;m.pselect_timer=0;
            return FRONT_WAIT;
        }
        profile_sync_filters(m,i.progress);
        i.place();
        // SlotSelectScreen: una partida ya creada siempre continua en su mapa.
        i.enter(fresh?Book:World);
    }
    return FRONT_WAIT;
}

int campaign_step(const InputState& pad,unsigned edge){
    auto&i=island;auto& a=*i.audio;
    lang_set(i.menu.language);
    const int x=pad.move_x,y=pad.move_y;
    MenuInput mi={y>0&&old_y<=0,y<0&&old_y>=0,x<0&&old_x>=0,x>0&&old_x<=0,
        !!(edge&PSP_CTRL_CROSS) || (i.scene==Title && (edge&PSP_CTRL_START)),!!(edge&PSP_CTRL_CIRCLE),
        !!(edge&PSP_CTRL_TRIANGLE),edge!=0};
    old_x=x;old_y=y;
    const bool wasWorld=i.scene==World;
    InputState held=pad;
    int result=FRONT_WAIT;
    switch(i.scene) {
    case Title:result=title_step(mi,edge);break;
    case Book:
        if(intro_cutscene_update(intro,a,i.clips,book,mi.any_key,edge&PSP_CTRL_START,step))
            i.enter(House);
        break;
    case Voyage:
        for(int n=scene_steps(),k=0;k<n;++k){
            if(!isle_cutscene_update(trip,a,i.clips,voyage,!k && mi.any_key,!k && (edge&PSP_CTRL_START),step))continue;
            const uint8_t to=i.bound_for;
            fade_close();
            i.travel(to); // si no se pudo guardar, se queda en su isla y el aviso sale en el mapa
            i.enter(World);
            break;
        }
        break;
    case House:
        // Las puertas usan el salto asignado. X fisico solo avanza el dialogo.
        for(int n=scene_steps(),k=0;k<n && !room.action;++k){
            isle_house(&room,&held,!k && room.dialogue_active && mi.confirm,step);
            house_dispatch_audio(a,i.clips,house,room,shooting);
            held.jump_pressed=held.dash_pressed=held.ex_pressed=false;
        }
        if(!room.dialogue_active && room.can_shoot && !(i.slot().map_flags&MAP_FLAG_KETTLE_INTRO)){
            i.slot().map_flags|=MAP_FLAG_KETTLE_INTRO;
            i.store();
        }
        if(room.action==HOUSE_ACT_ENTER_TUTORIAL){iris_close();i.enter(Tutorial);}
        else if(room.action==HOUSE_ACT_EXIT_WORLDMAP
#ifdef CUPHEAD_PSP_DEV
                || (edge&PSP_CTRL_SELECT)
#endif
               ){
            i.remember();iris_close();i.enter(World);
        }
        break;
    case Tutorial:
        for(int n=scene_steps(),k=0;k<n && !lesson.action;++k){
            isle_tutorial(&lesson,&held,false,step);
            tutorial_dispatch_audio(a,i.clips,tutorial,lesson,shooting);
            held.jump_pressed=held.dash_pressed=held.ex_pressed=false;
        }
        if(lesson.action==TUT_ACT_EXIT_HOUSE){
            i.slot().map_flags|=MAP_FLAG_TUT_DONE;
            if(lesson.coin_collected)record_tutorial_coin(i.save(),i.slot());
            i.store();
            iris_close();
            i.enter(House,1);
        }
#ifdef CUPHEAD_PSP_DEV
        else if(edge&PSP_CTRL_SELECT)i.enter(House,1);
#endif
        break;
    case World: case Shop:{
        perf::Timer timer(perf::frame.logic);
        const int n=i.scene==World?scene_steps():1;
        result=map_step(mi,pad,edge);
        for(int k=1;k<n && i.scene==World && result==FRONT_WAIT;++k)result=map_step({},held,0);
        break;
    }
    default:break;
    }
    if(result!=FRONT_WAIT) return result;
    {perf::Timer timer(perf::frame.music);music_refill(&a);}
    if(i.scene==Title) title_menu_sync_stage(&i.r,title,i.menu.screen);
    stream.next(i.scene,i.r,title,i.menu,book,film);
    if(i.scene==Voyage)voyage_stream();
    trace_first("stage loaded");
    gu_begin();
    campaign_draw_scene();
    campaign_grain();
    if(irisLeft>0)iris_mask(1.f-float(irisLeft--)/irisFrames);
    trace_first("rendered");
    static char notice[64];
    const char* msg=nullptr;
    if(i.save_error){
        snprintf(notice,sizeof notice,"No se pudo guardar (%s)",game_log_notice());
        msg=notice;
    }else if(cache_errors || game_log_has_error()){
        snprintf(notice,sizeof notice,"Error en %s",game_log_notice());
        msg=notice;
    }
    gu_present(nullptr,msg);
#ifdef CUPHEAD_LIVE
    live::frame(unsigned(i.scene),999,0,true);
#endif
    if(wasWorld && i.scene==World)perf::map_sample();
    return result;
}
void campaign_return(bool title_screen){
    auto&i=island;
    if(title_screen || i.quick) i.enter(Title,1);
    else i.enter(i.bound_for?Voyage:World);
}
void campaign_stop(){
    if(island.scene==World || island.scene==Shop) island.remember();
    release();
}
