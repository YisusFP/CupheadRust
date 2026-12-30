#pragma once
#include "render_clown_fx.h"

// La montana rusa (ClownLevelCoasterHandler): el enganche, nueve vagones y la cola detras de la locomotora.
namespace beppi
{
class Train
{
public:
    Train(const Art &art, const ClownView &view, float lap_secs) : a(art), v(view), lap(lap_secs)
    {
        for (int i = 0; i < piece_count(v); ++i)
        {
            const ClownPiece &p = v.pieces[i];
            if (p.kind == CLOWN_PIECE_TRAIN_ENGINE) engine = &p;
            if (p.kind == CLOWN_PIECE_TRAIN_NOSE) nose = &p;
            if (p.kind == CLOWN_PIECE_TRAIN_CAR && n_cars < CARS) cars[n_cars++] = &p;
        }
    }

    // Segundos que lleva prendido el semaforo; negativo si esta apagado.
    float lit_for() const { return engine ? engine->t : -1.f; }

    // Capa Default: ruedas, respaldos y pasajeros del fondo, detras del jugador.
    void behind_player() const
    {
        if (!n_cars) return;
        const ClownPiece &last = *cars[n_cars - 1];
        a.at(RearWheel, last.x + TAIL_X - 2.3f, last.y + TOP_Y - .6f + 13.6f);
        for (int i = 0; i < n_cars; ++i)
            a.at(i ? Wheels : FrontWheel, cars[i]->x + TOP_X + (i ? 1.f : -2.f), cars[i]->y + TOP_Y + 16);
        passengers([&](float x, float y, bool front) {
            a.at(ChairBack, x + 4.7f, y + 1.5f);
            a.at(front ? BackDummy : BackRear, x + 5.3f, y - .2f);
        });
    }

    // Capa Player, orden 19 a 80: tapa al jugador, que va metido en el vagon. De la cola a la nariz.
    void before_player() const
    {
        if (!n_cars) return;
        const ClownPiece &last = *cars[n_cars - 1];
        a.at(RearCar, last.x + TAIL_X, last.y + TOP_Y - .6f);
        for (int i = n_cars - 1; i >= 0; --i)
        {
            passengers([&](float x, float y, bool front) {
                a.at(Chair, x + 4.7f, y + 1.5f);
                a.at(front ? Dummy : DummyRear, x, y);
            }, i);
            a.at(!i ? FrontCar : i % 2 ? Cart : Blue, cars[i]->x + TOP_X, cars[i]->y + TOP_Y);
        }
        if (engine) a.at(Engine, engine->x - 62.27f, engine->y + 22.2f, 1, lap);
        if (nose) a.at(Nose, nose->x + 11.6f, nose->y - 102, 1, lap);
    }

    // BackCoasterSetup: la misma vuelta por la via del fondo, a escala 0.44, inclinada 17.57 grados y mas oscura.
    void far_away() const
    {
        if (v.far_train < 0) return;
        const float cs = .95335f, sn = .30187f;
        auto part = [&](int clip, float x, float y, const Art *other = nullptr) {
            const float along = v.far_train - .44f * x;
            const float px = -313 + cs * along - sn * .44f * y, py = -205 + sn * along + cs * .44f * y;
            if (px > -760 && px < 760) (other ? *other : a).tinted(clip, px, py, 182 / 255.f, -.44f, -17.57f);
        };
        const int tail = CARS;
        for (int i = tail; i >= 0; --i)
        {
            const float x = i ? 590.4f + 264.3f * (i - 1) : 329.8f, y = -37.8f - .6f * std::max(i - 1, 0);
            part(!i ? FrontWheel : i == tail ? RearWheel : Wheels, x, y + 16);
            if (v.full_cars & (1u << i))
            {
                for (const float seat : {77.f, -42.f})
                {
                    part(ChairBack, x + seat + 4.7f, y + 53.5f);
                    part(seat < 0 ? BackDummy : BackRear, x + seat + 5.3f, y + 51.8f);
                    part(Chair, x + seat + 4.7f, y + 53.5f);
                    part(seat < 0 ? Dummy : DummyRear, x + seat, y + 52);
                }
            }
            part(!i ? FrontCar : i == tail ? RearCar : i % 2 ? Cart : Blue, x, y);
        }
        Art bite = a;
        bite.clock = lap;
        part(Engine, 0, 0, &bite);
        part(Nose, 0, 0, &bite);
    }

private:
    static constexpr int CARS = 10;
    // Del centro de la tapa de un vagon al pivote de su sprite, y al de la cola que cuelga del ultimo.
    static constexpr float TOP_X = -17.7f, TOP_Y = -19.1f, TAIL_X = TOP_X + 264.3f;

    const Art &a;
    const ClownView &v;
    const float lap; // lo que lleva la vuelta: la mordida corre desde que asoma por el fondo, a la par de su sonido
    const ClownPiece *engine = nullptr, *nose = nullptr, *cars[CARS] = {};
    int n_cars = 0;

    // Los pasajeros del vagon `car`, o de todos: primero el de adelante de cada pareja.
    template <class Draw>
    void passengers(Draw draw, int car = -1) const
    {
        bool front = true;
        for (int i = 0; i < piece_count(v); ++i)
        {
            const ClownPiece &p = v.pieces[i];
            if (p.kind != CLOWN_PIECE_TRAIN_RIDER) continue;
            if (car < 0 || std::abs(p.x - cars[car]->x) < 100) draw(p.x, p.y + 15, front);
            front = !front;
        }
    }
};
}
