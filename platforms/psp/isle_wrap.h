#pragma once
#include ".isle/bitmap_font.h"
#include ".isle/lang.h"
#include <cstring>

// Word wrap the small dialogue pages without allocating strings per frame.
struct IsleText {
    char text[2048]{};
    int lines=1;
    float widest=0,last=0;

    IsleText(BitmapFontId id,float scale,float width,const char* raw,bool upper=false) {
        char* start=text;
        char* end=text;
        auto measure=[&](){return bmf_measure_line(id,start,end,scale);};
        auto finish=[&](){
            last=measure();
            if(last>widest) widest=last;
        };
        while(*raw) {
            while(*raw==' ') ++raw;
            if(!*raw) break;
            if(*raw=='\n'){
                if(end==text+sizeof(text)-1) break;
                finish();
                *end++=*raw++;
                start=end;
                ++lines;
                continue;
            }
            const char* word=raw;
            while(*raw && *raw!=' ' && *raw!='\n') ++raw;
            char* gap=end;
            const auto len=raw-word;
            if(text+sizeof(text)-end <= len+(end!=start)) break;
            if(end!=start) *end++=' ';
            for(unsigned char prev=0;word!=raw;){
                const unsigned char c=*word++;
                *end++=upper?char(upper_byte(prev,c)):char(c);
                prev=c;
            }
            if(gap!=start && measure()>width){
                char* tail=end;
                end=gap;
                finish();
                *gap='\n';
                start=gap+1;
                end=tail;
                ++lines;
            }
        }
        finish();
    }
};
