#include "render_clown_boss.h"
#include "render_clown_fair.h"
#include "render_clown_props.h"
#include "render_clown_train.h"

// Beppi the Clown. Aqui solo se decide el orden, el mismo de Unity: capas Background, Default, Player, Projectiles,
// Effects y Foreground, y dentro de cada una su sortingOrder.
void draw_clown_world(SDL_Renderer *r, const GameState &s, const Assets &assets)
{
    using namespace beppi;
    isle2::begin(r, s);
    ClownView v = {};
    if (!clown_view(&s, &v)) return;
    const float ko = v.dead ? s.win_timer : 0.f, now = s.world_time;
    Art art{r, assets.isle2, clips, frames, now};
    const Art fair_art{r, assets.isle2_bg, bg::clips, bg::frames, now};
    art.hit_tint = true;
    art.tint = {154, 244, 255, 160}; // `HitFlash.damageColor` de este nivel

    static Playback play;
    play.update(v, piece_count(v), now);
    const Fair fair(fair_art, play, s.cam_x);
    const Train train(art, v, play.train_lap());
    const Props props{art, v};
    const Boss boss{art, v, play, ko, isle2::flash_turn(v.hit_flash) > .083f};
    const bool car = v.stage == CAR && !tank_rising(v);
    const bool wreck = car && v.transition > 0 && car_exit_age(v) >= CAR_BEHIND_TRACK;

    // Background
    fair.behind_far_train();
    train.far_away();
    fair.before_far_train();
    if (wreck) boss.car();

    // Default
    if (v.stage == SWING)
    {
        boss.tower_back();
        props.swings(false);
        boss.tower_face();
        props.swings(true);
        boss.umbrella_closed();
    }
    if (tank_rising(v) || v.stage == BALLOON) boss.balloon();
    fair.warning_box();
    fair.track();
    props.ducks();
    fair.warning_lights(train.lit_for());
    if (v.stage == HORSE) boss.horse();
    if (car && !wreck) boss.car();
    play.draw(art, Playback::BACK, boss.tank_drop());
    train.behind_player();

    // Player. Sin su sombra: en este nivel queda detras de la madera (playerShadowSortingOrder = 0).
    draw_vfx(r, s, assets, true);
    draw_player(r, s, assets.cuphead);
    props.shoes();
    train.before_player();
    fair.track_lip();
    boss.rider_falling();
    boss.umbrella_open();

    // Projectiles y Effects
    draw_bullets(r, s, assets.cuphead);
    props.dogs();
    props.penguins();
    draw_vfx(r, s, assets, false);
    play.draw(art, Playback::FRONT);
    props.balls();

    fair.foreground();
}
