#pragma once
#include <cstdint>
// Los sonidos de una pelea en avion (pack_sfx.py): primero los del jefe y, desde `boss`, los del avion en este orden.
struct VoiceTakes {uint8_t first,count;float volume;};
enum PlaneVoice {Engine,FireLoop,FireEnd,SuperStart,TickTock,Explosion,Shrink,Expand,Player}; // Player: los bits de PSFX_*
