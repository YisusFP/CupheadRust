// El tren de `scene_level_train`: furgon de cola, nueve vagones y locomotora, en orden de `sortingOrder`. Las posiciones
// son las de la escena; el mundo es `x + offset`, porque `Train` empieza en x = 455 y corre entre fases.
#pragma once
#include "render_isle2.h"
#include "train_atlas.h"

namespace train_draw
{
using namespace train_art;

inline void sprite_alpha(const isle2::Art &art, int clip, float x, float y, float alpha, float sx)
{
    SDL_Texture *tex = art.pages[art.frame(clip, art.clock, true).page].tex;
    if (!tex) return;
    SDL_SetTextureAlphaMod(tex, Uint8(255.f * alpha));
    art.at(clip, x, y, sx);
    SDL_SetTextureAlphaMod(tex, 255);
}

// Vagones que cambian al llegar su jefe (`TrainLevelPassengerCar.Explode`); el resto de la lista es fijo.
enum Wreck : uint8_t { FIXED, SKELETON_A, SKELETON_B, CANNONS, GHOUL_A, GHOUL_B };

struct Prop
{
    uint8_t clip, wreck;
    int16_t x, y;
};

// El interior de los vagones rotos, detras de todo lo que asoma por el techo.
static constexpr Prop CAR_BACKS[] = {
    {CarBrokenABack, SKELETON_A, 931, -42}, {CarBrokenBBack, SKELETON_B, 1401, -42},
    {CarBrokenABack, SKELETON_A, 1871, -42}, {CarBrokenABack, GHOUL_A, 2343, -42},
    {CarCannonsBack, CANNONS, 2813, -42},    {CarBrokenBBack, GHOUL_B, 3283, -42},
};

static constexpr Prop CARS[] = {
    // sombras y ruedas
    {CabooseShadow, FIXED, 455, -51},   {CarShadow, FIXED, 931, -51},       {CarShadow, FIXED, 1401, -51},
    {CarShadow, FIXED, 1871, -51},      {CarShadow, FIXED, 2343, -51},      {CarShadow, FIXED, 2813, -51},
    {CarShadow, FIXED, 3283, -51},      {CarShadow, FIXED, 3762, -51},      {CarShadow, FIXED, 4232, -51},
    {CarShadow, FIXED, 4702, -51},      {CabooseWheels, FIXED, 455, -44},   {CabooseWheels, FIXED, 931, -44},
    {CabooseWheels, FIXED, 1401, -44},  {CabooseWheels, FIXED, 1871, -44},  {CabooseWheels, FIXED, 2343, -44},
    {CabooseWheels, FIXED, 2813, -44},  {CabooseWheels, FIXED, 3283, -44},  {CabooseWheels, FIXED, 3762, -44},
    {CabooseWheels, FIXED, 4232, -44},  {CabooseWheels, FIXED, 4702, -44},
    // furgon de cola
    {Caboose, FIXED, 455, -44},         {PlateSideB, FIXED, 273, -13},      {CabooseWindows, FIXED, 455, -44},
    // vagones del esqueleto
    {Car, SKELETON_A, 931, -42},        {PlateFront, FIXED, 1186, -2},      {PlateSideB, FIXED, 1091, -18},
    {Car, SKELETON_B, 1401, -42},       {Car, SKELETON_A, 1871, -42},       {PlateSideA, FIXED, 1735, -16},
    {CarWindows, FIXED, 931, -42},      {CarWindows, FIXED, 1401, -42},     {CarWindows, FIXED, 1871, -42},
    {SignB, FIXED, 943, -185},
    // vagones de los ghouls y los canones
    {Car, GHOUL_A, 2343, -42},          {PlateSideA, FIXED, 2199, -12},     {Car, CANNONS, 2813, -42},
    {PlateFront, FIXED, 3072, -4},      {PlateSideB, FIXED, 2924, -17},     {Car, GHOUL_B, 3283, -42},
    {CarWindows, FIXED, 2343, -42},     {CarWindows, FIXED, 2813, -42},     {CarWindows, FIXED, 3283, -42},
    {SignA, FIXED, 2819, -185},
    // vagones que pasan antes de la locomotora
    {Car, FIXED, 3762, -42},            {PlateSideA, FIXED, 3924, -13},     {PlateFront, FIXED, 4021, 0},
    {Car, FIXED, 4232, -42},            {PlateFront, FIXED, 4492, 0},       {PlateSideB, FIXED, 4399, -12},
    {Car, FIXED, 4702, -42},            {CarWindows, FIXED, 3762, -42},     {CarWindows, FIXED, 4232, -42},
    {CarWindows, FIXED, 4702, -42},     {SignA, FIXED, 3768, -183},         {SignB, FIXED, 4714, -183},
};

struct Rider
{
    uint8_t who; // 0 = A, 1 = B, 2 = C
    int8_t sx;
    int16_t x, y;
};

// Los pasajeros fantasma, asomados a las ventanillas (alfa 2/3 en la escena).
static constexpr Rider RIDERS[] = {
    {0, -1, 622, -110},  {0, 1, 1085, -111},  {1, 1, 889, -118},  {1, -1, 1468, -115}, {2, -1, 1570, -104},
    {0, -1, 1837, -105}, {1, 1, 2303, -116},  {2, 1, 2201, -106}, {2, -1, 2880, -97},  {1, 1, 3341, -115},
    {2, 1, 3437, -104},  {0, 1, 3824, -107},  {1, 1, 3918, -117}, {1, 1, 4192, -122},  {0, -1, 4672, -111},
    {0, 1, 4859, -105},  {2, -1, 4580, -99},
};

struct Cars
{
    const isle2::Art &art;
    const TrainView &v;
    float offset;

    bool visible(float x) const { return std::abs(x) < 1100.f; }

    bool wrecked(uint8_t wreck) const
    {
        if (wreck == FIXED) return false;
        if (wreck == CANNONS) return v.stage >= 2 || (v.stage == 1 && v.between); // `Setup`, aun fuera de camara
        return v.stage >= (wreck < CANNONS ? 1 : 2);
    }

    void backs() const
    {
        for (const Prop &p : CAR_BACKS)
            if (visible(p.x + offset) && wrecked(p.wreck)) art.at(p.clip, p.x + offset, p.y);
    }

    // Lo que va delante de los pasajeros: los marcos de las ventanillas y los letreros.
    static bool is_front(uint8_t clip)
    {
        return clip == CarWindows || clip == CabooseWindows || clip == SignA || clip == SignB;
    }

    void body(bool front) const
    {
        static constexpr int WRECKS[] = {Car, CarBrokenA, CarBrokenB, CarCannons, CarBrokenA, CarBrokenB};
        for (const Prop &p : CARS)
            if (is_front(p.clip) == front && visible(p.x + offset))
                art.at(wrecked(p.wreck) ? WRECKS[p.wreck] : p.clip, p.x + offset, p.y);
    }

    void riders() const
    {
        for (const Rider &r : RIDERS)
        {
            if (!visible(r.x + offset)) continue;
            // `TrainLevelPassenger` cambia de pose cada 3-8 s; aqui cada uno lleva su propio compas
            const bool turned = std::fmod(art.clock + r.x * .013f, 11.f) > 5.5f;
            sprite_alpha(art, (turned ? RiderAB : RiderAA) + r.who, r.x + offset, r.y, .667f, r.sx);
        }
    }

    // La locomotora que pasa de largo; se enfurece mientras cruza la pantalla (`PlayRage` .. `End`).
    void engine() const
    {
        const float x = 5322.f + offset;
        if (v.stage != 2 || !v.between || !visible(x)) return;
        const bool rage = v.between_t > 297.f / 60 && v.between_t < 447.f / 60;
        art.at(CarEngineBackWheels, x, -60);
        art.at(CarEngineShadow, x, -60);
        art.at(CarEngineWheels, x, -60);
        art.at(rage ? CarEngineRage : CarEngine, x, -60);
        art.at(CarEngineTop, x, -60);
        // dos bocanadas (medidas en 235541) que se quedan donde salieron mientras el tren sigue a 480 px/s
        for (float puff : {344.f / 60, 413.f / 60})
        {
            const float t = v.between_t - puff;
            if (t >= 0 && t < .5f) art.at(CarEngineSteam, x + 198 + 480 * t, 105, 1, t);
        }
    }

    // Los techos que revientan al entrar el esqueleto y los ghouls (clip de 14 o 16 cuadros).
    void explosions(float since) const
    {
        if (since < 0 || since > .7f) return;
        const auto blow = [&](int clip, float x) {
            if (since < art.clips[clip].count / art.clips[clip].fps) art.at(clip, x + offset, -42, 1, since);
        };
        if (v.stage == 1) blow(ExplodeA, 931), blow(ExplodeB, 1401), blow(ExplodeA, 1871);
        if (v.stage == 2) blow(ExplodeA, 2343), blow(ExplodeB, 3283);
    }
};
}
