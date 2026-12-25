#pragma once
// Tercer bufer para no caer de 60 a 30 FPS. Lo incluye gu_backend.cpp; check_pacer.cpp prueba la politica.
//
// Con dos buferes, un cuadro que termina tarde espera al refresco siguiente. El otro ya debe dos pasos de
// logica, tambien termina tarde y el nivel se queda a 30 aunque un paso y su dibujo quepan en 16,7 ms.
// Al primer retraso se deja de esperar: el cuadro listo queda en cola y se sigue dibujando en el bufer que
// ya no se ve. Con medio segundo de margen seguido se vuelve a dos buferes, que tienen un cuadro menos de retardo.
namespace pacer {
constexpr unsigned vblankUs=16683;
constexpr unsigned slackUs=2500; // Espera minima para contar un cuadro como holgado.
constexpr unsigned calm=30;
struct Policy {
    bool ahead=false;
    unsigned easy=0;
    unsigned queued=0;            // Refresco en el que se ve el ultimo cuadro presentado.
    unsigned before=0;            // y el del anterior.
    void show(unsigned at){before=queued;queued=at;}
    // Con dos buferes: llega tarde si ya paso el refresco que tocaba.
    bool late(unsigned vcount)const{return vcount!=queued;}
    void waited(unsigned us){
        easy=us>=slackUs?easy+1:0;
        if(easy>=calm){ahead=false;easy=0;}
    }
    // Tiempo entre los dos ultimos cuadros vistos. Tras una pausa o una carga manda el reloj.
    unsigned elapsed(unsigned measured)const{
        const unsigned seen=(queued-before)*vblankUs;
        const unsigned gap=seen>measured?seen-measured:measured-seen;
        return queued!=before && gap<=35000?seen:measured;
    }
};
}
