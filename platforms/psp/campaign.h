#pragma once
#include "native.h"
#include "audio.h"
void controls_init();
unsigned game_buttons(unsigned raw);
void campaign_boot(AudioEngine&);
int campaign_step(const InputState&,unsigned edge);
void campaign_level(GameState&);
int campaign_result(GameState&,unsigned edge);
void campaign_return(bool title=false);
void campaign_enter_quick();
void campaign_stop();
void campaign_overlay(const GameState&);
bool result_active();
bool show_results();
void release_results();
const char* campaign_fight_music(int choice, const char* fallback);
enum { FRONT_WAIT=-1, FRONT_QUIT=-2, FRONT_QUICK=-3 };
enum { PLAY_ON, RETRY, EXIT_MAP, EXIT_TITLE, PAUSED, RESUMED, QUIT_NOW };
int pause_step(const GameState&,bool menu,bool quick,unsigned edge,unsigned char lx,unsigned char ly);
