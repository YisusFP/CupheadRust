#!/bin/bash
# Uso (Linux o WSL, con g++, cargo y liblz4):
#   bash tools/psp_ge_sim/run.sh carpeta_psp nivel cuadros cada salida [modo] [fotos]
# carpeta_psp contiene assets/ como en la Memory Stick. nivel: 0 verduras, 1 Diablo, 2 Goopy, 3 ranas,
# 4 Cagney, 5 Hilda, 6 bosque, 7 arbol, 9 tutorial de avion, 12 Beppi, 13 la Baronesa, 14 Djimmi, 15 Wally, 16 Grim, 17 la abeja, 18 Brineybeard, 19 Werner, 20 el Dr. Kahl, 21 Sally (CANDELABRO=1 va por el convento), 22 Cala Maria, 23 el Phantom Express, 24 Funfair Fever, 25 Funhouse Frazzle, 26 Rugged Ridge, 27 Perilous Piers, 28 el tablero del Rey Dado y su pelea (CASILLA=n empieza en la n, TIRO=1 a 3 fija el dado; si cae en Tipsy Troop, Chips Bettigan, Mr. Wheezy, Pip and Dot, Hopus Pocus, Phear Lap, Pirouletta, Mangosteen o Mr. Chimes, lo juega y vuelve), 29 Tipsy Troop, 30 Chips Bettigan, 31 Mr. Wheezy, 32 Pip and Dot, 33 Mangosteen, 34 Phear Lap (BOMBAS=1 y ENCOGE=1, como en Wally), 35 Mr. Chimes (parrea parejas; FALLA=1 las falla todas), 36 Hopus Pocus, 37 Pirouletta (cada 9 s parrea una ficha y se sube). modo 1 baja la vida del jefe para pasar por todas sus fases.
# 8, 38 y 39 son los mausoleos I, II y III (PIERDE=1 deja pasar a los fantasmas).
# salida.csv trae pixeles, bloques de textura y rectangulos de un cuadro de cada `cada`.
# Variables: COMPARA=1 dibuja cada muestra con y sin recorte y cuenta diferencias; EXACTO=1 quita el
# redondeo a 1/16 de los vertices (sin el, los bordes varian hasta 25/255); SINRECORTE=1; HILDA=1 lista
# los clips de la jefa; SUPER=1, 2 o 3 lanza esa Super Art; MUGMAN=1; FALLOS=archivo guarda hojas y franjas descomprimidas en vivo por cuadro.
# TRAZA=archivo.csv juega con las entradas y la posicion de una grabacion de Steam (niveles 24 y 26), desde Level.Started.
# POSES=1 pasa al jugador a pie por el dash, agacharse, girar, apuntar a los ocho lados y el parry, uno tras otro.
# TARDE=1 lista cada hoja que se descomprime en vivo, con su cuadro.
# MONTON=bytes: monton usado por el sonido. LIBRE=bytes: memoria libre al cargar (libre estimado de release_check - 528 KB). LENTA=2: tarjeta al doble de lenta, como a 99 MHz. ESTADOS=1 guarda el GameState de cada muestra. SEMILLA, DIFICULTAD (0 a 2).
# FRENTE=1 compila la campana (titulo, libro, casa...) en vez de una pelea. Argumentos: carpeta_psp cuadros cada
# salida [cuadros en los que se pulsa X...]. INICIO=titulo, casa, casa1..casa4, tutorial, viaje2 y viaje3 (la escena de la primera llegada a esas islas), mapa, mapa2, mapa3 y mapa4 (islas 1 a 3 y el infierno; SITIO="x y", y desde la 2 PASO=mascara de niveles superados; RUMBO="cuadro:x,y ..." camina hacia ahi desde ese cuadro; PORTON=1 abre la torre del Diablo al llegar) entra directo; mausoleo, mausoleo2 y mausoleo3 juegan ese mausoleo y vuelven al mapa (PIERDE=1, HECHOS=mascara de Super Arts); CAMINA=1 mueve al jugador. MUGMAN=1. Lista
# los cuadros de mas de 18 ms y la hoja que faltaba. LECTURAS=1 lista cada archivo que se lee de golpe. En el mapa: ENTRADA=n
# (MAP_ENTRY_*) o NPC=n colocan al jugador ahi, TRI=f y CIR=f pulsan triangulo y circulo, CONTRATO=n muestra el del jefe n. BANDERAS=n y MUERTES=n ponen npc_flags y death_count. ABAJO=f y ABAJO2=f bajan en un menu.
# INICIO=tienda abre la de Porkrind: MONEDAS=n, ARMAS y AMULETOS=mascaras ya compradas, PULSA="200:D 330:X 600:O" (cuadro y boton: D, I, X, O).
# MIDE=1: pantallas pintadas por cuadro.
# INICIO=unhp prueba el modo 1 HP: MODO=1 (jefe), 2 (isla) o 3 (partida) e ISLA=1 o 2.
# SINGRANO=1 quita el grano de pelicula (COMPARA=1 tambien). PANTALLA565=1 redondea la pantalla a 5-6-5 como la consola: con eso
# se mira el tramado del grano; sin eso, los colores salen a 8 bits.
# Una franja cuenta 0.85 ms, lo medido en una PSP-1000 a 99 MHz. No mide el tiempo del GE.
set -e
here=$(cd "$(dirname "$0")" && pwd); root=$(cd "$here/../.." && pwd)
export CARPETA=$(cd "$1" && pwd); shift
work=${TMPDIR:-/tmp}/psp_ge_sim; dir=$work/platforms/psp
if [ -z "$RAPIDO" ]; then
rm -rf "$work"; mkdir -p "$work/platforms"
cp -r "$root/platforms/psp" "$work/platforms/"; cp -r "$root/shared" "$work/"
cp "$here"/*.cpp "$here"/*.h "$dir/"; cd "$dir"; rm -rf obj
# El avion de Hilda muere en segundos con un piloto tan simple: aqui es inmortal.
cp -r "$root/core" "$work/core"; rm -rf "$work/core/src/tests/traces"
sed -i 's/self.health -= 1;/self.health -= 0;/' "$work/core/src/plane/status.rs"
cat >> "$work/core/src/lib.rs" <<'X'
#[unsafe(no_mangle)]
pub extern "C" fn clown_debug_hurt(state: *mut GameState, dmg: f32) {
    unsafe { levels::clown::apply_damage(&mut *state, dmg) }
}
#[unsafe(no_mangle)]
pub extern "C" fn baroness_debug_hurt(state: *mut GameState, dmg: f32) {
    unsafe { levels::baroness::apply_damage(&mut *state, dmg) }
}
#[unsafe(no_mangle)]
pub extern "C" fn grim_debug_hurt(state: *mut GameState, dmg: f32) {
    unsafe { levels::grim::apply_damage(&mut *state, dmg) }
}
#[unsafe(no_mangle)]
pub extern "C" fn wally_debug_step(state: *mut GameState, hurt: f32) {
    levels::wally::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn robot_debug_step(state: *mut GameState, target: i32, hurt: f32) {
    levels::robot::debug_step(unsafe { &mut *state }, target, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn bee_debug_hurt(state: *mut GameState, dmg: f32) {
    unsafe { levels::bee::apply_damage(&mut *state, dmg) }
}
#[unsafe(no_mangle)]
pub extern "C" fn pirate_debug_hurt(state: *mut GameState, dmg: f32) {
    unsafe { levels::pirate::apply_damage(&mut *state, dmg) }
}
#[unsafe(no_mangle)]
pub extern "C" fn mouse_debug_hurt(state: *mut GameState, dmg: f32) {
    unsafe { levels::mouse::apply_damage(&mut *state, dmg) }
}
#[unsafe(no_mangle)]
pub extern "C" fn mermaid_debug_hurt(state: *mut GameState, dmg: f32) {
    unsafe { levels::mermaid::apply_damage(&mut *state, dmg) }
}
#[unsafe(no_mangle)]
pub extern "C" fn sally_debug_step(state: *mut GameState, hurt: f32, cupids: i32) {
    levels::sally::debug_step(unsafe { &mut *state }, hurt, cupids)
}
#[unsafe(no_mangle)]
pub extern "C" fn train_debug_step(state: *mut GameState, hurt: f32, tail: i32) {
    levels::train::debug_step(unsafe { &mut *state }, hurt, tail != 0)
}
#[unsafe(no_mangle)]
pub extern "C" fn court_debug_step(state: *mut GameState, hurt: f32, _spare: i32) {
    levels::dice_palace::court::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn booze_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::booze::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn chips_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::chips::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn cigar_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::cigar::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn domino_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::domino::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn rabbit_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::rabbit::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn roulette_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::roulette::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn eightball_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::eightball::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn horse_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::horse::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn memory_debug_step(state: *mut GameState, hurt: f32) {
    levels::dice_palace::memory::debug_step(unsafe { &mut *state }, hurt)
}
#[unsafe(no_mangle)]
pub extern "C" fn djimmi_debug_step(state: *mut GameState, hurt: f32) {
    levels::djimmi::debug_step(unsafe { &mut *state }, hurt)
}
X
# Wally, Djimmi y el Dr. Kahl van en avion: aqui no muere, y cada parte de la pelea dura lo que diga el piloto de host.cpp.
cat >> "$work/core/src/levels/wally/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    game(state).rig.plane.status.health = 3;
    if hurt > 0.0 {
        hits::apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/robot/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, target: i32, hurt: f32) {
    game(state).rig.plane.status.health = 3;
    if target >= 0 {
        game(state).target = target as u8;
        hits::apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/sally/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32, cupids: i32) {
    for y in game(state).church.cupid_y.iter_mut().take(cupids as usize) {
        *y = 399.0; // bajo el pestillo: ya no sube
    }
    if hurt > 0.0 {
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/train/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32, tail: bool) {
    if hurt > 0.0 {
        apply_damage(state, hurt);
    }
    if tail {
        let mut g = *game(state);
        let p = g.props();
        g.engine.parry_tail(&p.engine);
        *game(state) = g;
    }
}
X
cat >> "$work/core/src/levels/dice_palace/court/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        game(state).target = hits::Target::Boss;
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/booze/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        let who = game_ref(state).main_target() as u8;
        game(state).target = hits::Target::Drink(who);
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/chips/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        game(state).target = hits::Target::Head;
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/cigar/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        game(state).target = hits::Target::Boss;
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/eightball/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/roulette/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/rabbit/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        game(state).blocked = false;
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/domino/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    if hurt > 0.0 {
        game(state).target = hits::Target::Pair;
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/horse/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    game(state).rig.plane.status.health = 3;
    if hurt > 0.0 {
        game(state).target = hits::ID_BOSS;
        apply_damage(state, hurt);
    }
}
X
cat >> "$work/core/src/levels/dice_palace/memory/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    game(state).rig.plane.status.health = 3;
    if hurt > 0.0 {
        apply_damage(state, hurt); // solo con el mono abierto
    }
}
X
cat >> "$work/core/src/levels/djimmi/mod.rs" <<'X'
pub fn debug_step(state: &mut GameState, hurt: f32) {
    game(state).rig.plane.status.health = 3;
    if hurt > 0.0 {
        let head = (targets::ID_HEAD..targets::ID_TINY).find(|&i| targets::target(game(state), i).is_some());
        if let Some(id) = head { targets::damage(state, id, 50.0); }
        targets::damage(state, targets::ID_TINY, hurt);
        targets::damage_boss(state, hurt);
    }
}
X
(cd "$work/core" && cargo build --release --offline --quiet --features psp_layout)
[ -f .isle/lang.cpp ] || python3 stage_isle.py $(sed -n 's/^ISLE = //p' Makefile)
cat > vector_copy.h <<'X'
#pragma once
bool vector_copy=false,vector_failed=false;
void toggle_vector_copy(){}
static unsigned vectorBytes=0;
static void copy_pixels(unsigned char* d,const unsigned char* s,unsigned n){memcpy(d,s,n);}
X
python3 - <<'Y'
import re
def edit(p,f):
    t=open(p).read();n=f(t);assert n!=t,p;open(p,'w').write(n)
edit('gu_backend.cpp',lambda t:re.sub(r'asm volatile\("mtv.*?\);','ca=1;sa=0;(void)quarterTurns;',t,flags=re.S).replace(
  'void gu_bind(const SDL_Texture* t,const void* image,const uint32_t* palette){',
  'void ge_name(const void*,const char*,bool);\nvoid gu_bind(const SDL_Texture* t,const void* image,const uint32_t* palette){ge_name(image,t->path,t->cover!=nullptr);'))
for p in 'super_bank.h','pose_bank.h','player_hold.h':edit(p,lambda t:t.replace('memalign(','monton(').replace('free(','suelta(').replace('mallinfo().uordblks','usado_heap()'))
edit('page_fill.h',lambda t:t.replace('if(!page_lz::decode_block(','reloj(850);if(!page_lz::decode_block(').replace(
  'gu_kick(); // Descomprimir','if(getenv("TARDE"))printf("tarde %u %s franjas %x%s\\n",gu_ticks_total(),slots[i].owner->path,mask&~f.have,f.kind==Fill::Card?" de la tarjeta":"");\n    gu_kick(); // Descomprimir'))
# Una hoja suelta: 70 ms por abrirla y 20 por leer 257 KB, lo medido en una PSP-1000 a 333 MHz (perf-mapa.csv).
FALTA='if(!ok){io_report("leer_hoja",t.path,readErr);return false;}'
edit('gu_assets.cpp',lambda t:t.replace(FALTA,'{const unsigned c=lenta(70000+unsigned((bytes+1040)*.08f));reloj(c);if(getenv("LECTURAS"))printf("  lee %s %u KB %u ms\\n",t.path,(bytes+1040)/1024,c/1000);}'+FALTA))
edit('gu_assets.cpp',lambda t:'void reloj(unsigned);unsigned lenta(unsigned);\nunsigned gu_ticks_total();\n#include <cstdlib>\nunsigned usado_heap();void*monton(size_t,size_t);void suelta(void*);\n'+re.sub(r'\bmemalign\(','monton(',re.sub(r'\bfree\(','suelta(',t)).replace('mallinfo().uordblks','usado_heap()')+
  '\nunsigned hud_fallos(){return bandsNeeded;}unsigned hud_tarjeta(){return cardBands;}int hud_huecos(){return liveCount;}\n')
Y
FLAGS="-fpermissive -D__psp__ -D__PSP__ -std=gnu++17 -O2 -fno-exceptions -w -I$here/stub -I. -I../../shared -I../../third_party/stb -DCUPHEAD_PSP_OPT $SAN"
PC="-DSoundBank=PcBank -DSoundClip=PcClip -DAudioEngine=PcAudio -DVoice=PcVoice -DMusicStream=PcMusic"
ISLE="-DSoundBank=IsleBank -DInputTracker=IsleTracker -DFrameInput=IsleFrame"
MODULOS="lang forest_enemy_fx tree_enemy_fx tree_enemy_fx_parts atlas_text render_tree bitmap_font render_mausoleum render_shmup_tutorial render_dice_gate house_tutorial"
if [ -n "$FRENTE" ]; then
echo 'HouseState* casa_estado(){return &room;}' >> campaign.cpp
for f in snd ge gu_backend; do echo "$f.cpp"; done > lista
for f in front campaign port_credits island_map equip_native island_results pause controls; do echo "$f.cpp $ISLE"; done >> lista
MODULOS="$MODULOS render_end render_end_blimp title_menu menu_profile challenge_mode intro_cutscene isle_cutscene worldmap worldmap2 worldmap_entry worldmap_card shop_scene equip_menu equip_menu_render"
else
for f in host snd ge gu_backend; do echo "$f.cpp"; done > lista
fi
for f in gu_assets gu_world tree_windows; do echo "$f.cpp $PC"; done >> lista
for f in forest forest_enemies tree_enemies player player_body supers ui weapons veggies slime frogs flower blimp blimp_bg blimp_objects devil devil_bg clown baroness djimmi grim bee wally pirate mouse mermaid robot sally train circus circus_actors funhouse funhouse_draw funhouse_pieces mountain mountain_actors harbour harbour_actors dice_rey dice_booze dice_chips dice_cigar dice_domino dice_rabbit dice_horse dice_memory dice_roulette dice_eightball; do echo "../../shared/render_$f.cpp $PC"; done >> lista
for f in circus_fx mountain_fx mountain_fx_actors harbour_fx; do echo "../../shared/$f.cpp $PC"; done >> lista
for f in $MODULOS; do echo ".isle/$f.cpp $ISLE"; done >> lista
xargs -P"$(nproc)" -I{} sh -c "set -- {}; g++ $FLAGS -c \$* -o \$(echo \$1 | tr '/.' '__').o" < lista
g++ $SAN *.o "$work/core/target/release/libcuphead_core.a" -lpthread -ldl -lm -l:liblz4.so.1 -o "$work/sim"
fi
exec "$work/sim" "$@"
