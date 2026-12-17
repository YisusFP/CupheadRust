#pragma once
// One point represents the slowest frame in a 40 ms interval.
struct HudHistory {
    unsigned times[200], cursor, used, bars[75], next, partial, peak;
    void push(unsigned dt){
        times[cursor]=dt;
        cursor=(cursor+1)%200;
        if(used<200)++used;
        if(dt>peak)peak=dt;
        partial+=dt;
        while(partial>=40000){
            bars[next]=peak;
            next=(next+1)%75;
            partial-=40000;
            peak=partial?dt:0;
        }
    }
    unsigned low()const{
        if(used<200)return 0;
        unsigned a=0,b=0;
        for(unsigned t:times){
            if(t>=a){b=a;a=t;}
            else if(t>b)b=t;
        }
        return a?unsigned(2000000ull/(a+b)):0;
    }
};
struct HudAttempt {
    unsigned long long elapsed;
    unsigned count,worst,slow,strong;
    void push(unsigned dt){
        elapsed+=dt;
        ++count;
        if(dt>worst)worst=dt;
        slow+=dt>16667;
        strong+=dt>50000;
    }
    unsigned fps()const{return elapsed?unsigned(1000000ull*count/elapsed):0;}
};
