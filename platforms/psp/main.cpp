#include "live.h"
#include "tree_perf.h"
#ifdef CUPHEAD_PSP_OPT
void live_expand_level(unsigned);
void warm_tree_weapons();
#endif
#ifdef CUPHEAD_LIVE
#include <unistd.h>
#include <pspiofilemgr.h>
#endif
#include <pspkernel.h>
#ifdef CUPHEAD_LIVE
#include <pspstdio.h>
#include "live_tape.h"
#include "live_pad.h"
#include "live_weapons.h"
unsigned live_config(const GameState&);
#endif
#include <psppower.h>
#include <psprtc.h>
#include "native.h"
#include "diagnostic.h"
#include "map_perf.h"
#include "campaign.h"
#include "loading.h"
#include "boot_log.h"
void cache_expand();
void hud_new_attempt();
bool wait_for_resume(volatile bool&);
void cancel_pause_after_sleep();
void gu_boss_retry(unsigned id);
void gu_upcoming(const GameState*);
void gu_level_super(const GameState&);
#include "fight_audio.h"
#include "audio.h"
#include "ffi_psp.h"
#include "../../shared/parry_chain.h"
#include "input.h"
#include <cstdio>
#include <cstdlib>
#include <new>
#include "weapon_audio.h"
#include "super_audio.h"
#include "palace.h"

PSP_MODULE_INFO("CupheadRust", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);
PSP_HEAP_SIZE_KB(8448);
PSP_MAIN_THREAD_STACK_SIZE_KB(512);

// Evita enlazar libstdc++ (demangler, unwinder y tablas de excepciones: ~70+ KB en el EBOOT).
void *operator new(std::size_t n) {
    if (void *p = std::malloc(n ? n : 1)) return p;
    std::abort();
}
void *operator new(std::size_t n, const std::nothrow_t &) noexcept {
    return std::malloc(n ? n : 1);
}
void *operator new[](std::size_t n) { return ::operator new(n); }
void *operator new[](std::size_t n, const std::nothrow_t &t) noexcept { return ::operator new(n, t); }
void operator delete(void *p) noexcept { std::free(p); }
void operator delete(void *p, std::size_t) noexcept { std::free(p); }
void operator delete[](void *p) noexcept { std::free(p); }
void operator delete[](void *p, std::size_t) noexcept { std::free(p); }
namespace std {
void __throw_length_error(const char *) { std::abort(); }
void __throw_bad_alloc() { std::abort(); }
void __throw_bad_array_new_length() { std::abort(); }
void __throw_out_of_range(const char *) { std::abort(); }
}

void forest_enemies_reset();
void tree_enemies_reset();
void circus_fx_reset();
void mountain_fx_reset();
void harbour_fx_reset();
static volatile bool g_running = true;

static int exit_callback(int, int, void *) {
    g_running = false;
    return 0;
}

static int callback_thread(SceSize, void *) {
    int cbid = sceKernelCreateCallback("Exit Callback", exit_callback, nullptr);
    if (cbid < 0) return cbid;
    if (sceKernelRegisterExitCallback(cbid) < 0) {
        sceKernelDeleteCallback(cbid);
        return -1;
    }
    extern void register_cache_power_callback();
    register_cache_power_callback();
    while(g_running)sceKernelSleepThreadCB();
    return 0;
}

static void setup_callbacks() {
    SceUID thid = sceKernelCreateThread("update_thread", callback_thread, 0x11, 0xFA0, 0, nullptr);
    if (thid >= 0 && sceKernelStartThread(thid, 0, nullptr) < 0) sceKernelDeleteThread(thid);
}

static uint32_t g_sfx_variant = 0;

static const SoundClip *pick_variant(const SoundClip *set, int count) {
    for (int i = 0; i < count; ++i) {
        int idx = (int)((g_sfx_variant + (uint32_t)i) % (uint32_t)count);
        if (set[idx].data) {
            g_sfx_variant = (uint32_t)(idx + 1);
            return &set[idx];
        }
    }
    return nullptr;
}

static void play_clip(AudioEngine &audio, const SoundClip &clip, float vol) {
    audio_play_sfx_unlocked(&audio, &clip, vol);
}

static void play_variant(AudioEngine &audio, const SoundClip *set, int count, float vol) {
    const SoundClip *clip = pick_variant(set, count);
    if (clip) audio_play_sfx_unlocked(&audio, clip, vol);
}

struct KoAudio {
    bool active;
    float timer;
    bool sting_played;
};

static void dispatch_tick_audio(AudioEngine &audio, const SoundBank &bank, const GameState &state,
                                const SoundClip *&previous_loop, bool &prev_cry, KoAudio &ko, float dt) {
    uint32_t flags = state.sfx_flags;
    // Los bits superiores de los efectos de las verduras pertenecen a ese combate.
    if (state.level_id != LEVEL_VEGGIES) flags &= 0x3f9bu;
    const auto shots=weapon_tick(state,bank);

    bool crying = (state.level_id == LEVEL_VEGGIES && state.hp > 0 && state.enemy.alive && state.enemy.phase == 1 && state.enemy.anim_id == 1);
    if (prev_cry && !crying) {
        audio_lock(&audio);
        audio_stop_clip(&audio, &bank.sfx_onion_crying);
        audio_unlock(&audio);
    }
    prev_cry = crying;

    bool lock = (flags != 0) || shots.events || shots.loop!=previous_loop;
    if (lock) audio_lock(&audio);

    if (flags & (1 << 0))  play_clip(audio, bank.sfx_jump, 0.6f);
    if (flags & (1 << 1))  play_clip(audio, bank.sfx_dash, 0.6f);
    if (flags & (1 << 3))  play_clip(audio, bank.sfx_parry, 0.75f);
    if (flags & (1 << 4))  play_variant(audio, bank.sfx_hit, 5, 0.75f);
    if (flags & (1 << 5))  play_variant(audio, bank.sfx_potato_spit, 3, 0.75f);
    if (flags & (1 << 6))  play_variant(audio, bank.sfx_carrot_beam, 2, 0.30f);
    if (flags & (1 << 7))  play_clip(audio, bank.sfx_knockout, 0.55f);
    if (flags & (1 << 8))  play_clip(audio, bank.sfx_ex_fire, 0.70f);
    if (flags & (1 << 9))  play_clip(audio, bank.sfx_ex_hit, 0.75f);
    if (flags & (1 << 10)) play_clip(audio, bank.sfx_parry_full, 0.75f);
    if (flags & (1 << 11)) play_clip(audio, bank.sfx_land, 0.55f);
    if (flags & (1 << 12)) play_clip(audio, bank.sfx_parry_power, 0.70f);
    if (flags & (1 << 13)) {
        int health_before = state.hp + 1;
        int level = (health_before >= 4) ? 1 : (health_before == 3) ? 2 : (health_before == 2) ? 3 : 4;
        play_clip(audio, bank.sfx_damage_crack[level - 1], 0.70f);
    }
    if (flags & (1 << 14)) play_clip(audio, bank.sfx_potato_ground, 0.70f);
    if (flags & (1 << 15)) play_variant(audio, bank.sfx_potato_worm, 2, 0.80f);
    if (flags & (1 << 16)) play_clip(audio, bank.sfx_onion_rise, 0.80f);
    if (flags & (1 << 17)) audio_play_sfx_unlocked(&audio, &bank.sfx_onion_crying, 0.65f, true);
    if (flags & (1 << 18)) play_variant(audio, bank.sfx_onion_teardrop, 6, 0.45f);
    if (flags & (1 << 19)) play_clip(audio, bank.sfx_onion_die, 0.70f);
    if (flags & (1 << 20)) play_clip(audio, bank.sfx_onion_bashful, 0.70f);
    if (flags & (1 << 21)) play_clip(audio, bank.sfx_radish_start, 0.82f);
    if (flags & (1 << 22)) play_clip(audio, bank.sfx_radish_death, 1.00f);
    if (flags & (1 << 23)) play_clip(audio, bank.sfx_carrot_rise, 0.75f);
    if (flags & (1 << 24)) play_clip(audio, bank.sfx_carrot_mindmeld, 0.60f);
    if (flags & (1 << 25)) play_clip(audio, bank.sfx_carrot_die, 1.00f);
    if (flags & (1 << 26)) play_clip(audio, bank.sfx_boss_explo, 0.80f);
    if (flags & (1 << 27)) play_variant(audio, bank.sfx_worm_explode, 2, 1.00f);
    if (flags & (1 << 28)) play_variant(audio, bank.sfx_carrot_bomb, 4, 1.00f);
    if (flags & (1 << 29)) play_clip(audio, bank.sfx_radish_end, 0.85f);
    if (flags & (1 << 30)) play_clip(audio, bank.sfx_radish_voice_death, 0.85f);

    if (lock) {
        play_weapon_tick(audio,bank,shots,previous_loop);
        audio_unlock(&audio);
    }

    if (run_and_gun(state.level_id)) {
        // El mismo reloj que usa draw_ui_cards para el primer cuadro de BRAVO.
        if (!ko.active && platforming_exit_time(&state) >= 0.0f) {
            ko.active = ko.sting_played = true;
            audio_lock(&audio);
            play_clip(audio, bank.sfx_win_voice, 0.50f);
            audio_unlock(&audio);
        }
        return;
    }
    if (!ko.active && (state.level_won || (flags & (1 << 7)))) {
        ko.active = true;
        ko.timer = 0.0f;
        ko.sting_played = false;
        audio_lock(&audio);
        play_clip(audio, bank.sfx_win_voice, 0.55f);
        audio_unlock(&audio);
    }
    if (ko.active && !ko.sting_played) {
        ko.timer += dt;
        if (ko.timer >= 1.4f) {
            ko.sting_played = true;
            audio_lock(&audio);
            play_clip(audio, bank.sfx_defeat_sting, 0.48f);
            audio_unlock(&audio);
        }
    }
}

struct Fight {
    const char* name;
    const char* music;
    void (*init)(GameState*, uint32_t);
};
static const Fight fights[]={
    {"The Root Pack", "veggies", psp_core_init},
    {"Goopy Le Grande", "slime", game_init_slime},
    {"Ribby & Croaks", "frogs", game_init_frogs},
    {"Cagney Carnation", "flower", game_init_flower},
    {"Hilda Berg", "flying_blimp", game_init_blimp},
    {"The Devil", "devil_p1", game_init_devil},
    {"Forest Follies","forest",game_init_forest},
    {"Treetop Trouble","tree",game_init_tree},
    {"Mausoleum I","mausoleum",game_init_mausoleum},
    {"Aeroplane","tutorial",game_init_shmup_tutorial},
    {"Die House","dicegate_full",game_init_dice_gate},
    {"Beppi the Clown","clown",game_init_clown},
    {"Baroness Von Bon Bon","baroness",game_init_baroness},
    {"Djimmi the Great","djimmi",game_init_djimmi},
    {"Grim Matchstick","grim",game_init_grim},
    {"Rumor Honeybottoms","bee",game_init_bee},
    {"Wally Warbles","wally",game_init_wally},
    {"Captain Brineybeard","pirate",game_init_pirate},
    {"Werner Werman","mouse",game_init_mouse},
    {"Cala Maria","mermaid",game_init_mermaid},
    {"Dr. Kahl's Robot","robot",game_init_robot},
    {"Funfair Fever","circus",game_init_circus},
    {"Rugged Ridge","mountain",game_init_mountain},
    {"Sally Stageplay","sally",game_init_sally},
    {"Phantom Express","train",game_init_train},
    {"Perilous Piers","harbour",game_init_harbour},
    {"Funhouse Frazzle","funhouse",game_init_funhouse},
    {"Mausoleum II","mausoleum",game_init_mausoleum_2},
    {"Mausoleum III","mausoleum",game_init_mausoleum_3},
    {"King Dice","kings_court",palace::init},
    {"Tipsy Troop","casino_1",palace::init_booze},
    {"Chips Bettigan","casino_1",palace::init_chips},
    {"Mr. Wheezy","casino_1",palace::init_cigar},
    {"Hopus Pocus","casino_1",palace::init_rabbit},
    {"Pip and Dot","casino_1",palace::init_domino},
    {"Phear Lap","casino_1",palace::init_horse},
    {"Pirouletta","casino_1",palace::init_roulette},
    {"Mangosteen","casino_1",palace::init_eightball},
    {"Mr. Chimes","casino_1",palace::init_memory},
};
#include "quick_setup.h"
// Lo que ofrece la practica. Los demas numeros de `fights` los pide la campana (campaign.cpp).
constexpr int listed[]={0,1,2,3,4,5,6,7,11,12,13,16,14,21,26,15,17,18,19,22,25,20,23,24,29,30,31,32,33,34,35,36,37,38};
constexpr int total=sizeof(listed)/sizeof(*listed), shown=15; // renglones que caben en la pantalla
static int row_of(int choice){int row=0;while(row<total-1 && listed[row]!=choice)++row;return row;}
constexpr bool run_gun(int choice){return choice==6 || choice==7 || choice==21 || choice==22 || choice==25 || choice==26;}
constexpr bool in_plane(int choice){return choice==4 || choice==13 || choice==16 || choice==19 || choice==20 || choice==35 || choice==38;}
static GameState state;
#include "power_lab.h"
#include "psp_options.h"
static AudioEngine engine;
static SoundBank bank;

static bool setupOpen=false;
static int setupRow=0;
static bool selector_step(int& choice,unsigned edge){
    using practice::settings;
    if(!setupOpen){
        int row=row_of(choice);
        if(edge&PSP_CTRL_UP)row=(row+total-1)%total;
        if(edge&PSP_CTRL_DOWN)row=(row+1)%total;
        choice=listed[row];
        if(edge&PSP_CTRL_CROSS){setupOpen=true;setupRow=0;}
        return false;
    }
    if(edge&(PSP_CTRL_CIRCLE|PSP_CTRL_SELECT)){setupOpen=false;return false;}
    const bool plane=in_plane(choice), run=run_gun(choice);
    const int count=plane?5:7;
    if(edge&PSP_CTRL_UP)setupRow=(setupRow+count-1)%count;
    if(edge&PSP_CTRL_DOWN)setupRow=(setupRow+1)%count;
    if(edge&PSP_CTRL_TRIANGLE)settings={};
    if(!setupRow && (edge&PSP_CTRL_CROSS)){setupOpen=false;return true;}
    int delta=edge&PSP_CTRL_LEFT?-1:edge&(PSP_CTRL_RIGHT|PSP_CTRL_CROSS)?1:0;
    if(!delta)return false;
    auto cycle=[&](unsigned& v,int n){v=(int(v)+delta+n)%n;};
    auto& q=settings;
    switch(setupRow){
    case 1: q.mug^=1;break;
    case 2: if(run)q.coins=q.coins?0:31;else cycle(q.difficulty,3);break;
    case 3:
        if(plane)q.bombs^=1;
        else {cycle(q.primary,6);if(q.primary==q.secondary)q.secondary=255;}
        break;
    case 4:
        if(plane)cycle(q.charm,8);
        else {
            unsigned v=q.secondary==255?6:q.secondary;
            do{cycle(v,7);}while(v==q.primary);
            q.secondary=v==6?255:v;
        }
        break;
    case 5: cycle(q.charm,8);break;
    case 6: q.super^=1;break;
    }
    return false;
}

static void menu_frame(int choice) {
    gu_begin();
    SDL_Renderer r={{31,25,38,255},SDL_BLENDMODE_NONE};
    SDL_RenderClear(&r);
    char title[768];
    int n=snprintf(title,sizeof title,"\n\n     PRACTICA   /   SIN GUARDAR\n\n");
    auto row=[&](bool on,const char* label,const char* value){
        // La lista de niveles ya no cabe a doble espacio: las lineas de abajo pisaban a las primeras.
        n+=snprintf(title+n,sizeof title-n,setupOpen?"     %c  %-21s %s\n\n":"     %c  %-21s %s\n",on?'>':' ',label,value);
    };
    if(!setupOpen){
        const int at=row_of(choice), top=at<shown?0:at-shown+1;
        for(int k=top;k<top+shown;++k){
            const int i=listed[k];
            row(choice==i,fights[i].name,run_gun(i)?"Run & Gun":"");
        }
    }else{
        const auto& q=practice::settings;
        const char* shots[]={"Peashooter","Spread","Chaser","Lobber","Charge","Roundabout"};
        const char* charms[]={"Ninguno","Corazon","Corazon doble","Cafe","Humo","Parry","Salvavidas","Afilador"};
        const char* modes[]={"Simple","Normal","Experto"};
        row(setupRow==0,"Jugar",fights[choice].name);
        row(setupRow==1,"Personaje",q.mug?"Mugman":"Cuphead");
        if(run_gun(choice))row(setupRow==2,"Monedas recogidas",q.coins?"Todas":"Ninguna");
        else row(setupRow==2,"Dificultad",modes[q.difficulty]);
        if(in_plane(choice))row(setupRow==3,"Bomba del avion",q.bombs?"Si":"No");
        else {
            row(setupRow==3,"Arma A",shots[q.primary]);
            row(setupRow==4,"Arma B",q.secondary==255?"Ninguna":shots[q.secondary]);
        }
        row(setupRow==(in_plane(choice)?4:5),"Amuleto",charms[q.charm]);
        if(!in_plane(choice))row(setupRow==6,"Super",q.super?"Rayo":"Ninguno");
    }
    const char* status="";
#ifdef CUPHEAD_LIVE
    if(tape::armed==tape::Replay)status="Repeticion: equipo automatico";
    if(tape::armed==tape::Capture)status="Grabacion preparada";
#endif
    snprintf(title+n,sizeof title-n,"\n     %s\n     %s\n     O Volver    L + R + START Ajustes PSP",
        status,setupOpen?"Izq/Der Cambiar   X Elegir   Triangulo Reiniciar":"Arriba / Abajo     X Configurar");
    gu_present(title,nullptr);
}

static void music(const char* name,float volume=.34f) {
    char path[64];
    snprintf(path,sizeof path,"assets/audio/bgm_%s.wav",name);
    music_open_stream(&engine,path,volume);
}

int main(int argc,char* argv[]) {
#ifdef CUPHEAD_LIVE
    // PSPLink loads host0:/CupheadLive.prx. Both libc and native I/O need ms0.
    const char* root="ms0:/PSP/GAME/CupheadRustGU";
    if(chdir(root)<0 || sceIoChdir(root)<0){
        std::puts("LIVE: cannot select ms0 game directory");
        std::fflush(stdout);
        return 1;
    }
    std::puts("LIVE: host build / map and cache v1");
    std::fflush(stdout);
#endif
    game_log_start(argc>0 && argv && argv[0]?argv[0]:"?");
    const bool recovery=interrupted_boot();
    if(!recovery) boot_log(boot_tag,true);
    scePowerSetClockFrequency(333,333,166);
    setup_callbacks();
    input_init();
    controls_init();
    gu_init();
    tracing_boot=!recovery;
    trace_first("video");
    int choice=0;
    const SoundClip* previous_loop=nullptr;
    bool menu=true, weapon_pending=false, prev_cry=false, hell=false;
    KoAudio ko={};
    unsigned pollenSerial=0;
    InputTracker tracker={};
    uint32_t old=0, last=0, accumulator=0;
    bool quick=false;
    bool audio_ok=true;
    audio_start(&engine);
    trace_first("audio");
    {
        LoadingScreen startup(!recovery);
        campaign_boot(engine);
    }
    trace_first("title assets");
    cache_expand();
    trace_first("ready");
#ifdef CUPHEAD_PSP_DEV
    if(recovery) quick=campaign_step({},PSP_CTRL_SELECT)==FRONT_QUICK;
#endif
#ifdef CUPHEAD_LIVE
    live_pad::begin();
#endif
    PspOptions options;
    unsigned startup_frames=0;
    while(g_running) {
        const bool resumed=wait_for_resume(g_running);
        if(!g_running)break;
        const bool abandon=resumed && !menu;
        if(resumed){
            gu_wake_film_grain(); // El reposo borra la VRAM.
#ifdef CUPHEAD_LIVE
            live::Event wake(live::Resume);
#endif
            powerlab::restart();powerlab::apply(3,true);
            options.open=false;
            accumulator=0;
            last=sceKernelGetSystemTimeLow();
            weapon_pending=false;
            tracker={};
            if(abandon)cancel_pause_after_sleep();
            else{
                music_reopen_after_sleep(&engine);
                if(!quick)perf::map_wake(false);
            }
        }
        powerlab::verify();
        perf::begin();
        SceCtrlData pad={};
        sceCtrlPeekBufferPositive(&pad,1);
#ifdef CUPHEAD_LIVE
        pad.Buttons|=live_pad::poll(resumed,pad.Buttons);
        if(live_pad::req_sync>=0){
            psp_sync=live_pad::req_sync!=0;
            live_pad::req_sync=-1;
        }
        if(live_pad::req_mhz>=0){
            int p=live_pad::req_mhz;
            live_pad::req_mhz=-1;
            if(p<powerlab::profileCount){
                powerlab::selected=p;
                powerlab::profile=p;
                powerlab::fault=false;
                powerlab::restart();
                powerlab::apply(powerlab::initialSpeed(p),true);
                if(p==1)psp_sync=true;
            }
        }
        if(live_pad::req_launch>=0)options.open=false;
#endif
        uint32_t edge=resumed?0:(pad.Buttons & ~old);
        old=pad.Buttons;
#ifdef CUPHEAD_PSP_DEV
        const unsigned shoulders=PSP_CTRL_LTRIGGER|PSP_CTRL_RTRIGGER;
#endif
        if(!abandon && options.handle(pad.Buttons,edge,menu)){
            music_refill(&engine);
            if(options.open){
                options.draw();
#ifdef CUPHEAD_LIVE
                live::frame(live::Options,999,0,true);
#endif
            }
            else powerlab::saveClocks();
            weapon_pending=false;
            tracker={};
            accumulator=0;
            last=sceKernelGetSystemTimeLow();
            continue;
        }
        // Capture the physical shortcut before mapping gameplay actions.
        if(game_buttons(edge)&PSP_CTRL_LTRIGGER)weapon_pending=!menu;
        if(edge&(PSP_CTRL_START|PSP_CTRL_SELECT))weapon_pending=false;
#ifdef CUPHEAD_PSP_DEV
        if((edge&PSP_CTRL_START) && (pad.Buttons&shoulders)==shoulders){
            gu_toggle_stats();
            edge&=~(PSP_CTRL_START|shoulders);
            pad.Buttons&=~shoulders;
        }
#endif
        unsigned gameplay=game_buttons(pad.Buttons);
        int action=abandon?EXIT_MAP:pause_step(state,menu,quick,edge,pad.Lx,pad.Ly);
        if(action==QUIT_NOW)break;
        if(action==PAUSED || action==RESUMED){
            previous_loop=nullptr;
            prev_cry=false;
            if(action==RESUMED)silence_fight_loops(engine);
            weapon_pending=false;
            accumulator=0;
            last=sceKernelGetSystemTimeLow();
            tracker={};
            tracker.prev_jump=gameplay&PSP_CTRL_CROSS;
            tracker.prev_dash=gameplay&PSP_CTRL_CIRCLE;
            tracker.prev_ex=gameplay&PSP_CTRL_TRIANGLE;
            continue;
        }
        if(!menu && action==PLAY_ON)action=campaign_result(state,edge);
        if(!menu && action==PLAY_ON){
            const auto step=palace::leave(state);
            if(step!=palace::STAY)action=step==palace::GO?RETRY:EXIT_MAP;
        }
        if(!menu && (
#ifdef CUPHEAD_PSP_DEV
                     (edge&PSP_CTRL_SELECT) ||
#endif
#ifdef CUPHEAD_LIVE
                     live_pad::req_launch>=0 ||
#endif
                     action==EXIT_MAP || action==EXIT_TITLE)){
#ifdef CUPHEAD_LIVE
            {
            tape::finish();
            live::Event unloading(live::Release);
#endif
#ifdef CUPHEAD_PSP_DEV
            powerlab::boost();powerlab::flush();
#else
            powerlab::boost();
#endif
            if(abandon)boot_log("wake: leaving level");
            audio_stop_sfx(&engine);
            music_release_devil();
            music_close(&engine);
            close_fight_audio();
            previous_loop=nullptr;
            close_weapon_audio();
            close_super_audio();
#ifdef CUPHEAD_PSP_DEV
            if(!abandon){extern void report_fast_pages();report_fast_pages();}
#endif
            free_sound_bank(bank);
            release_results();
            cache_reset();
#ifdef CUPHEAD_LIVE
            }
#endif
            if(abandon)boot_log("wake: level released");
            else {
#ifdef CUPHEAD_LIVE
                live::Event saving(live::Save);
#endif
#ifdef CUPHEAD_PSP_DEV
                perf::save();
#endif
            }
            menu=true;
            if(action==EXIT_TITLE)quick=false;
            if(!quick)campaign_return(action==EXIT_TITLE);
            if(abandon && !quick)perf::map_wake(true);
            if(abandon)boot_log(quick?"wake: selector":"wake: map");
            tracker={};
            continue;
        }
#ifdef CUPHEAD_LIVE
        bool live_launch=false;
        if(menu && live_pad::req_launch>=0){
            int want=live_pad::req_launch;
            live_pad::req_launch=-1;
            if(want==31){
                if(!quick){campaign_enter_quick();quick=true;}
                setupOpen=false;options.open=false;
            }else if(want>=0 && want<int(sizeof(fights)/sizeof(*fights))){
                if(!quick){campaign_enter_quick();quick=true;}
                choice=want;setupOpen=false;options.open=false;
                live_launch=true;
            }
        }
        if(live_launch){
            // Fall through directly to starting_level.
        }else
#endif
        if(menu && !quick){
            pad.Buttons=gameplay;
            auto nav=poll_frame_input(tracker,pad);
            tracker.pending_jump=tracker.pending_dash=tracker.pending_ex=false;
            trace_first("pad");
            int requested=campaign_step(nav.game,edge);
            if(startup_frames<420){
                ++startup_frames;
                if(startup_frames==1){
                    boot_log("first frame");
                    tracing_boot=false;
                }
                if(startup_frames==420)boot_log("420 frames");
            }
            if(requested==FRONT_QUIT)break;
#ifdef CUPHEAD_PSP_DEV
            if(requested==FRONT_QUICK){quick=true;choice=0;continue;}
            if(requested<0){powerlab::sample(-2,true);continue;}
#else
            if(requested<0)continue;
#endif
            choice=requested;
        }else if(menu){
            if(!setupOpen && (edge&(PSP_CTRL_CIRCLE|PSP_CTRL_SELECT))){
                quick=false;campaign_return(true);continue;
            }
            if(!selector_step(choice,edge)) {
                menu_frame(choice);
#ifdef CUPHEAD_LIVE
                live::frame(live::Selector,999,0,true);
#endif
                continue;
            }
        }
        pad.Buttons=gameplay;
        if(weapon_pending && !(pad.Buttons&PSP_CTRL_LTRIGGER)){
            weapon_pending=false;
            if(!menu && action==PLAY_ON && !state.level_won){
#ifdef CUPHEAD_LIVE
                if(tape::mode==tape::Capture)tape::change=!tape::change;
                if(tape::mode!=tape::Replay)
#endif
                game_switch_weapon(&state);
            }
        }
        const bool starting_level = menu || action==RETRY;
        if(starting_level) {
            powerlab::boost();
#ifdef CUPHEAD_LIVE
            live::Event loadingEvent(menu?live::Load:live::Retry);
            ++live::attempt;
#endif
            const bool swap=!menu && palace::changes(state.level_id); // del tablero a un minijefe, o al reves
            const bool load=menu || swap;
            LoadingScreen loading(load);
            weapon_pending=false;
            audio_stop_sfx(&engine);
            release_results();
            if(swap){
                music_close(&engine);
                close_fight_audio();
                close_weapon_audio();
                close_super_audio();
            }
            unsigned seed=sceKernelGetSystemTimeLow()|1u;
#ifdef CUPHEAD_LIVE
            seed=tape::prepare(choice,seed);
#endif
            fights[choice].init(&state,seed);
#ifdef CUPHEAD_LIVE
            live::level=state.level_id;live::phase=0;
#endif
            if(state.level_id==LEVEL_FOREST)forest_enemies_reset();
            if(state.level_id==LEVEL_TREE)tree_enemies_reset();
            if(state.level_id==LEVEL_CIRCUS)circus_fx_reset();
            if(state.level_id==LEVEL_MOUNTAIN)mountain_fx_reset();
            if(state.level_id==LEVEL_HARBOUR)harbour_fx_reset();
            campaign_level(state);
            palace::enter(state); // siempre despues de las armas y el amuleto
#ifdef CUPHEAD_LIVE
            tape::configure(live_config(state));
#endif
            reset_fight_audio();
            gu_upcoming(&state);
            if(load) {
                gu_level(state.level_id);
                const bool rg=run_and_gun(state.level_id);
#ifdef CUPHEAD_LIVE
                // Reserve the contiguous 5 MiB Devil bank before the small WAVs
                // fragment the heap on a second entry from practice.
                const bool earlyDevil=state.level_id==LEVEL_DEVIL && open_fight_audio(state.level_id);
#else
                constexpr bool earlyDevil=false;
#endif
                if(menu)bank=load_sound_bank(state.level_id==LEVEL_VEGGIES,rg ? int(sceKernelGetSystemTimeLow()%4) : -1);
                audio_ok=(earlyDevil || open_fight_audio(state.level_id)) && bank.sfx_jump.data && bank.sfx_win_voice.data;
                if(!open_weapon_audio(state) || !open_super_audio(state))audio_ok=false;
#ifdef CUPHEAD_LIVE
                if(state.level_id==LEVEL_DEVIL)
                    std::printf("DEVAUDIO early=%d ready=%d engine=%d\n",earlyDevil,audio_ok,int(engine.running));
#endif
                gu_level_super(state);
#ifdef CUPHEAD_PSP_OPT
                live_expand_level(state.level_id);
                if(rg && state.level_id!=LEVEL_CIRCUS && state.level_id!=LEVEL_FUNHOUSE && state.level_id!=LEVEL_MOUNTAIN && state.level_id!=LEVEL_HARBOUR)warm_tree_weapons();
#endif
            }
            else gu_boss_retry(state.level_id);
            if(state.level_id==LEVEL_DEVIL)music_prepare_devil(&engine);
            if(level_is_palace(state.level_id))music(palace::track(state.level_id),state.level_id==LEVEL_KING_DICE?.34f:.45f);
            else music(campaign_fight_music(choice,fights[choice].music));
            menu=false;
            hell=false;
            previous_loop=nullptr;
            prev_cry=false;
            ko={};
            pollenSerial=0;
            audio_lock(&engine);
            engine.pollenSamples=engine.pollenFrac=0;
            music_ramp_pitch(&engine,1,0);
            audio_unlock(&engine);
            tracker={};
            tracker.prev_jump=gameplay&PSP_CTRL_CROSS;
            tracker.prev_dash=gameplay&PSP_CTRL_CIRCLE;
            tracker.prev_ex=gameplay&PSP_CTRL_TRIANGLE;
            accumulator=0;
        }
        // LoadingScreen joins its presenter on scope exit, sometimes after a VBlank.
        if(starting_level){hud_new_attempt();last=sceKernelGetSystemTimeLow();}
        auto frame=poll_frame_input(tracker,pad);
        const uint32_t now=sceKernelGetSystemTimeLow();
        const bool vsync=psp_sync || state.hp<=0 || state.level_won;
        // Pasos segun lo que se vio en pantalla: el inicio de cada cuadro varia con el tercer bufer.
        const uint32_t elapsed=vsync?gu_paced_elapsed(now-last):now-last;
        last=now;
        // Reloj entero en microsegundos. Recupera como maximo seis pasos tras una lectura lenta.
        // campaign_result ya atiende las entradas y el audio de resultados.
        // No avanzar el nivel oculto ni acumular ticks para el reintento.
        if(show_results()){
            accumulator=0;
            tracker={};
            previous_loop=nullptr;
            weapon_pending=false;
        }
#ifdef CUPHEAD_PSP_OPT
        else if(state.level_id==LEVEL_TREE)accumulator=treeperf::accrue(accumulator,elapsed);
#endif
        else accumulator+=(elapsed>100000 ? 100000 : elapsed)*60;
        while(accumulator>=1000000) {
            frame.game.jump_pressed=tracker.pending_jump;
            frame.game.dash_pressed=tracker.pending_dash;
            frame.game.ex_pressed=tracker.pending_ex;
            tracker.pending_jump=tracker.pending_dash=tracker.pending_ex=false;
#ifdef CUPHEAD_LIVE
            const auto physical=frame.game;
            const bool waiting=tape::steam && tape::mode==tape::Replay && state.intro_state==INTRO_STATE_BATTLE;
            if(waiting)frame.game={};
            else if(tape::input(frame.game))game_switch_weapon(&state);
            const bool holdEx=!waiting && tape::mode==tape::Replay && tape::steam &&
                tape::beforeEvents(state,tape::data.keys[tape::index]);
#endif
            gu_count_tick(state.level_id);
            ++perf::frame.ticks;
#ifdef CUPHEAD_LIVE
            const bool measureWeapon=state.level_id==LEVEL_TREE && state.hp>0 &&
                !state.level_won && state.intro_state==INTRO_STATE_FIGHT;
            const unsigned beforeLogic=perf::frame.logic;
            if(measureWeapon)live_weapon_begin();
#endif
            { perf::Timer timer(perf::frame.logic); psp_core_update(&state,&frame.game,1.f/60.f); }
#ifdef CUPHEAD_LIVE
            if(tape::mode==tape::Replay && tape::bench_immortal)game_bench_keep_alive(&state);
#endif
            if(state.hp>0 && !state.level_won){
                if(parry_chain_step(state)){extern void campaign_record_parry4();campaign_record_parry4();}
            }
#ifdef CUPHEAD_LIVE
            if(measureWeapon)live::weapons.sample(state,frame.game.shoot_held,psp_sync,
                perf::frame.logic-beforeLogic);
            tape::afterEvents(state,holdEx);
            bool replayTick=tape::mode==tape::Replay;
            if(!waiting && replayTick && tape::steam)
                tape::samples[tape::index]={state.x,state.y,state.hp,state.enemy.hp};
            if(!waiting)tape::after(state.x,state.y,state.hp,state.level_won);
            frame.game=physical;
#endif
            accumulator-=1000000;
            if(state.level_id==LEVEL_FLOWER){
                const auto* fx=flower_pollen_fx(&state);
                if(fx && fx->serial!=pollenSerial){
                    pollenSerial=fx->serial;
                    audio_lock(&engine);
                    engine.pollenFrac=0;
                    engine.pollenSamples=22050;
                    audio_unlock(&engine);
                }
            }
            tick_fight_audio(engine,state);
            dispatch_tick_audio(engine,bank,state,previous_loop,prev_cry,ko,1.f/60.f);
            super_audio_tick(engine,state);
#ifdef CUPHEAD_LIVE
            // Present this exact tick before catching up. Keep unspent steps.
            if(replayTick && tape::cursor<tape::plan.count &&
               tape::index==tape::plan.ticks[tape::cursor]){
                ++tape::cursor;
                live_pad::request_tick(live::attempt,tape::index,tape::data.h.checksum);
                break;
            }
#endif
#ifdef CUPHEAD_PSP_OPT
            // Never change dt or skip inputs. Present, then spend
            // remaining debt next frame instead of blocking for six slow ticks.
            if(state.level_id==LEVEL_TREE &&
               treeperf::yield_render(perf::frame.ticks,perf::frame.logic))break;
#endif
        }
        if(state.level_id==LEVEL_DEVIL && state.devil.underground && !hell) {
            perf::Timer timer(perf::frame.music);
            if(!music_start_devil(&engine))music("devil_p3");
            hell=true;
        }
        if(palace::starts(state)) {
            perf::Timer timer(perf::frame.music);
            music("king_dice");
        }
        if(palace::hushes(state))music_close(&engine);
        { perf::Timer timer(perf::frame.music); music_refill(&engine); }
        gu_begin();
        if(!show_results())gu_draw(state,!result_active());
        campaign_overlay(state);
        const char* info=cache_errors?"Error de textura. Comprueba assets/":(!engine.running || !audio_ok)?"Error de audio":nullptr;
        // Keep frame-driven results at display cadence. Gameplay uses the 60 Hz accumulator.
        const bool sync=psp_sync || state.hp <= 0 || state.level_won;
        gu_present(nullptr,info,sync);
#ifdef CUPHEAD_LIVE
        unsigned scene=live::result_scene();
        if(scene==live::Play){
            if(state.level_won)scene=state.win_timer>=3.425f?live::Fade:live::Victory;
            else if(state.hp<=0)scene=live::Death;
            else if(state.intro_state!=INTRO_STATE_FIGHT)scene=live::Intro;
        }
        if(scene!=live::Play)live::weapons.flush();
        live::frame(scene,state.level_id,state.level_id==LEVEL_DEVIL?
            unsigned(state.devil.boss_state):unsigned(state.enemy.phase),sync);
#endif
        perf::end(state,starting_level,action==RETRY);
#ifdef CUPHEAD_PSP_DEV
        if(!starting_level && state.hp>0 && !state.level_won && !show_results())
            powerlab::sample(state.level_id,psp_sync);
#endif
    }
#ifdef CUPHEAD_LIVE
    live::weapons.flush();
    tape::finish();
#endif
#ifdef CUPHEAD_PSP_DEV
    powerlab::boost();powerlab::flush();
    if(!menu){extern void report_fast_pages();report_fast_pages();}
#else
    powerlab::boost();
#endif
    campaign_stop();
    release_results();
    audio_shutdown(&engine);
    close_weapon_audio();
    close_super_audio();
    close_fight_audio();
    free_sound_bank(bank);
    gu_release();
    gu_stop();
#ifdef CUPHEAD_PSP_DEV
    perf::save();
#endif
#ifdef CUPHEAD_LIVE
    live_pad::stop_rec();
    live::flush();
    std::puts("CH_EXIT");
    std::fflush(stdout);
    // Let the connected monitor request XMB after cleanup, before PSPLink resets.
    sceKernelDelayThread(1500000);
#endif
    sceKernelExitGame();
    return 0;
}
