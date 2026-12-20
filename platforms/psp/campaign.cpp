#include "live.h"
#include "island.h"
#include "diagnostic.h"
#include "map_perf.h"
#include "loading.h"
#include "isle_stream.h"
#include "boot_log.h"
#include <cmath>

Island island;
namespace {
TitleMenuAssets title;
FrontStream stream;
IntroCutsceneAssets book;
IntroCutsceneState intro;
HouseAssets house;
HouseState room;
TutorialAssets tutorial;
TutorialState lesson;
bool shooting;
int old_x,old_y;

void release() {
    Island& i=island;
    audio_stop_sfx(i.audio);
    music_close(i.audio);
    switch(i.scene) {
    case Title: title_menu_free_assets(title); title={}; break;
    case Book: intro_cutscene_free_assets(book); book={}; break;
    case House: house_free_assets(house); house={}; break;
    case Tutorial: tutorial_free_assets(tutorial); tutorial={}; break;
    case Shop: case World: map_free(); break;
    default: break;
    }
    cache_reset();
    cache_errors=0;
    shooting=false;
}

bool profile_blocked;
bool recovering_invalid;

bool load_island_profile(MenuState& menu, ProfileProgress& progress) {
    progress={};
    recovering_invalid=false;
    const auto main=read_profile_file(menu,progress,"isla1.dat");
    if(main==ProfileRead::Complete) return true;
    if(main==ProfileRead::Unreadable) return false;
    const auto back=read_profile_file(menu,progress,"isla1.bak");
    if(back==ProfileRead::Complete){
        recovering_invalid=main==ProfileRead::Invalid;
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
    bool replace=exists(path);
    if(recovering_invalid && exists(bak)) return -1;
    if(replace){
        if(exists(bak) && remove(bak)) return -1;
        if(rename(path,bak)) return -1;
    }
    if(rename(temp,path)==0) {
        recovering_invalid=false;
        return 0;
    }
    if(replace) rename(bak,path);
    return -1;
}
bool Island::store(){
    // The shop ABI is u8. Keep pickup flags independent of the wallet.
    if(slot().coins>255) slot().coins=255;
    save_error=profile_blocked || !title_menu_save_profile(menu,progress);
    return !save_error;
}
void Island::remember(){
    auto&p=slot();
    p.map_valid=true;
    p.map_x_cm=(int16_t)lroundf(map.x*100);
    p.map_y_cm=(int16_t)lroundf(map.y*100);
    save().world=1;
    save().percent=compute_completion_percent(p);
    store();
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
    switch(next){
    case Title:
        menu_init(&menu,spawn!=0);
        profile_blocked=!load_island_profile(menu,progress);
        save_error=profile_blocked;
        title_menu_load_base(&r,title);
        port_title_begin(title,!spawn);
        if(spawn){
            title_menu_sync_stage(&r,title,menu.screen);
            preload(title.title_pages);
            warm_page(title.fonts.tex[BMF_VOGUE_EXTRABOLD]);
            play("title",.24f);
        }
        quick=false;
        pending=0;
        break;
    case Book:
        intro_cutscene_load_assets(&r,book);
        preload(book.open_sheets);warm_page(book.arrow);
        intro_cutscene_init(intro,seed);
        play("intro_cutscene",.24f);
        break;
    case House:
        house_load_assets(&r,house,mug);
        warm_room(house);warm_page(house.sprites);
        house_init(&room,seed,spawn);
        play("house",.20f);
        break;
    case Tutorial:
        tutorial_load_assets(&r,tutorial,mug);
        warm_room(tutorial);preload(tutorial.atlas);warm_page(tutorial.hud);
        tutorial_init(&lesson,seed);
        lesson.coin_collected=slot().map_flags&MAP_FLAG_TUT_COIN;
        play("tutorial",.20f);
        break;
    case World: case Shop:
        map_load();
        play(next==World?"world1":"shop",next==World?.18f:.22f);
        break;
    case Playing: break;
    }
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

void campaign_draw_scene(){
    auto&i=island;
    switch(i.scene){
    case Title:port_title_draw(title);break;
    case Book:intro_cutscene_render(&i.r,intro,book,nullptr);break;
    case House:house_render(&i.r,room,house,nullptr,false,false);break;
    case Tutorial:tutorial_render(&i.r,lesson,tutorial,nullptr,false,false);break;
    case World:case Shop:map_draw();break;
    default:break;
    }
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
        if(!i.store()){m.slots[n]=old; i.progress.slots[n]=prev;}
    }
    if(m.action==MENU_ACT_APPLY_OPTIONS) i.store();
    if(m.action==MENU_ACT_START_NEW_GAME || m.action==MENU_ACT_CONTINUE_GAME){
        i.active=m.active_slot;
        if(i.active>=3) {i.active=0;return FRONT_WAIT;}
        bool fresh=m.action==MENU_ACT_START_NEW_GAME;
        if(fresh) i.slot()={};
#ifdef CUPHEAD_PSP_DEV
        // PSP test/dev edition. Refill on profile selection only, never on shop entry.
        i.slot().coins=255;
#endif
        if(!i.store()){
            m.slots[n]=old;i.progress.slots[n]=prev;
            m.pselect_phase=PSEL_ACTIVE;m.pselect_timer=0;
            return FRONT_WAIT;
        }
        map_init(&i.map,sceKernelGetSystemTimeLow()|1);
        if(i.slot().map_valid) isle_place(&i.map,i.slot().map_x_cm*.01f,i.slot().map_y_cm*.01f);
        i.obs={};i.obs.active_gate=-1;i.obs.seen_gates=profile_isle1_unlocked_gates(i.slot());
        i.enter(fresh?Book:i.save().world?World:House);
    }
    return FRONT_WAIT;
}

int campaign_step(const InputState& pad,unsigned edge){
    auto&i=island;auto& a=*i.audio;
    const int x=pad.move_x,y=pad.move_y;
    MenuInput mi={y>0&&old_y<=0,y<0&&old_y>=0,x<0&&old_x>=0,x>0&&old_x<=0,
        !!(edge&PSP_CTRL_CROSS) || (i.scene==Title && (edge&PSP_CTRL_START)),!!(edge&PSP_CTRL_CIRCLE),
        !!(edge&PSP_CTRL_TRIANGLE),edge!=0};
    old_x=x;old_y=y;
    const bool wasWorld=i.scene==World;
    int result=FRONT_WAIT;
    switch(i.scene) {
    case Title:result=title_step(mi,edge);break;
    case Book:
        if(intro_cutscene_update(intro,a,i.clips,book,mi.any_key,edge&PSP_CTRL_START,step))
            i.enter(House);
        break;
    case House:
        isle_house(&room,&pad,mi.confirm,step);
        house_dispatch_audio(a,i.clips,house,room,shooting);
        if(room.action==HOUSE_ACT_ENTER_TUTORIAL)i.enter(Tutorial);
        else if(room.action==HOUSE_ACT_EXIT_WORLDMAP
#ifdef CUPHEAD_PSP_DEV
                || (edge&PSP_CTRL_SELECT)
#endif
               ){
            i.remember();i.enter(World);
        }
        break;
    case Tutorial:
        isle_tutorial(&lesson,&pad,mi.confirm,step);
        tutorial_dispatch_audio(a,i.clips,tutorial,lesson,shooting);
        if(lesson.action==TUT_ACT_EXIT_HOUSE){
            if(lesson.coin_collected && !(i.slot().map_flags&MAP_FLAG_TUT_COIN)){
                record_tutorial_coin(i.save(),i.slot());i.store();
            }
            i.enter(House,1);
        }
#ifdef CUPHEAD_PSP_DEV
        else if(edge&PSP_CTRL_SELECT)i.enter(House,1);
#endif
        break;
    case World: case Shop:{
        perf::Timer timer(perf::frame.logic);
        result=map_step(mi,pad,edge);
        break;
    }
    default:break;
    }
    if(result!=FRONT_WAIT) return result;
    {perf::Timer timer(perf::frame.music);music_refill(&a);}
    if(i.scene==Title) title_menu_sync_stage(&i.r,title,i.menu.screen);
    stream.next(i.scene,i.r,title,i.menu,book);
    trace_first("stage loaded");
    gu_begin();
    campaign_draw_scene();
    trace_first("rendered");
    gu_present(nullptr,i.save_error?"No se pudo guardar la partida":cache_errors?"Revisa assets de Isla 1":nullptr);
#ifdef CUPHEAD_LIVE
    live::frame(unsigned(i.scene),999,0,true);
#endif
    if(wasWorld && i.scene==World)perf::map_sample();
    return result;
}
void campaign_return(bool title_screen){
    auto&i=island;
    if(title_screen || i.quick) i.enter(Title,1);
    else i.enter(World);
}
void campaign_stop(){
    if(island.scene==World || island.scene==Shop) island.remember();
    release();
}
