#pragma once
#include <cstdint>
#include <vector>
struct Cost{unsigned px=0,empty=0,opaque=0,noblend=0,texblocks=0,sprites=0,calls=0;};
struct DrawRec{Cost c;const char*tex;int prim;float x0,y0,x1,y1;};
extern uint32_t fb[272][512];extern Cost cost;extern std::vector<DrawRec> recs;extern bool keep;extern const char* curTex;
