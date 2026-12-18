// PC replay using the Live decoder and the unassisted release core.
#include "../platforms/psp/live_tape.h"
#include <cassert>
int main(int argc,char** argv){
    using namespace tape;
    assert(argc==3);
    auto f=std::fopen(argv[1],"rb");
    assert(f);
    auto n=std::fread(&data,1,sizeof(data),f);
    std::fclose(f);
    assert(valid(unsigned(n),0) && compatible());
    static GameState s{};
    game_init(&s,data.h.seed);
    equipSteam(s);
    InputState pad{};
    int intro=0;
    while(s.intro_state==INTRO_STATE_BATTLE && intro<600){
        game_update(&s,&pad,1.f/60);++intro;
    }
    assert(s.intro_state==INTRO_STATE_SPAWN);
    unsigned count=0,swaps=0;
    unsigned ko=0;
    while(count<data.h.count && s.hp>0){
        auto k=data.keys[count];
        decode(k,pad);
        assert(encode(pad,k&2048)==(k&4095));
        if(k&2048){game_switch_weapon(&s);++swaps;}
        bool hold=beforeEvents(s,k);
        game_update(&s,&pad,1.f/60);
        afterEvents(s,hold);
        if(!ko && s.level_won)ko=count+1;
        samples[count++]={s.x,s.y,s.hp,s.enemy.hp};
    }
    std::printf("intro=%d ticks=%u swaps=%u hp=%d boss=%.2f\n",intro,count,swaps,s.hp,s.enemy.hp);
    if(ko)std::printf("KO tick=%u\n",ko);
    f=std::fopen(argv[2],"wb");
    assert(f);
    assert(std::fwrite(&data.h,sizeof(Header),1,f)==1);
    assert(std::fwrite(samples,sizeof(Sample),count,f)==count);
    assert(std::fclose(f)==0);
}
