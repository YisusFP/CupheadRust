// g++ -std=c++17 check_pacer.cpp && ./a.out   Bucle de main.cpp y gu_present con tiempos simulados.
#include "frame_pacer.h"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <utility>
struct Result {double fps,ticks;unsigned zero,most;double ahead;};
static Result run(double tick,double draw,bool third,int hitch){
    pacer::Policy p;
    double t=0,last=0;unsigned debt=0,frames=0,total=0,zero=0,most=0,ahead=0;
    const double v=pacer::vblankUs;
    auto count=[&]{return unsigned(t/v);};
    auto vblank=[&]{t=(count()+1)*v+1;};
    std::srand(7);
    while(t<60e6){
        const unsigned measured=unsigned(t-last);last=t;
        const unsigned e=third?p.elapsed(measured):measured;
        debt+=(e>100000?100000:e)*60;
        unsigned n=0;
        while(debt>=1000000){debt-=1000000;++n;}
        zero+=!n;if(n>most)most=n;total+=n;++frames;
        t+=450+n*tick+draw*(.96+.08*(std::rand()%1000)/1000.);
        if(frames%hitch==0)t+=12000;
        const unsigned entered=count();
        if(third && !p.ahead && p.late(entered) && entered-p.queued<4){p.ahead=true;p.easy=0;}
        if(!p.ahead){vblank();p.show(count());continue;}
        ++ahead;
        const double from=t;
        const bool pending=entered<p.queued;
        if(pending)vblank();
        p.show(count()+1);
        p.waited(pending?unsigned(t-from):0);
        if(!p.ahead)vblank();
    }
    return {frames/60.,total/60.,zero,most,100.*ahead/frames};
}
int main(){
    // Tiempos por paso y por dibujo del bosque, PSP-1000 a 99 MHz, 23 de diciembre.
    for(auto [tick,draw]:{std::pair{3420.,12200.},{3070.,13100.},{3230.,12300.},{3400.,9500.},{2700.,8200.},{3000.,15500.}}){
        const auto two=run(tick,draw,false,150),three=run(tick,draw,true,150);
        std::printf("paso %.1f dibujo %.1f ms: dos buferes %.1f FPS, tres %.1f FPS (%.1f pasos/s, cuadros sin paso %u, maximo %u, en cola %.0f%%)\n",
            tick/1e3,draw/1e3,two.fps,three.fps,three.ticks,three.zero,three.most,three.ahead);
        assert(three.fps>=two.fps-.5 && three.ticks>59.5 && three.ticks<60.6 && three.zero<=2);
    }
    const auto light=run(1000,5000,true,100000);
    assert(light.ahead<1 && light.fps>59);
}
