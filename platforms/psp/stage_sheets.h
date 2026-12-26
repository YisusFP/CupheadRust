#pragma once
// Que hojas tocan unos clips de un atlas cortado en trozos (SpritePart). Solo lo incluye gu_world.cpp.
struct AtlasSheets {
    const Sprite* pages;
    const SpriteAnimDef* clips;
    const uint16_t* first;
    const SpritePart* parts;
};
// Hojas sin repetir, en el orden en que se piden.
struct SheetList {
    static constexpr int most=128;
    SDL_Texture* list[most];
    int count=0;
    void add(const Sprite& page){
        for(int i=0;i<count;++i)if(list[i]==page.tex)return;
        if(page.tex && count<most)list[count++]=page.tex;
    }
    // Los cuadros `from` a `from+n-1` de un clip; si es un bucle, dan la vuelta.
    __attribute__((noinline)) void frames(const AtlasSheets& a,int clip,int from,int n){
        const auto& c=a.clips[clip];
        if(n>c.count)n=c.count;
        int last=-1;
        for(int k=0;k<n;++k){
            const int at=a.first[c.start+((from+k)%c.count+c.count)%c.count];
            if(at==last)continue;
            last=at;
            for(const auto* p=a.parts+at;;++p){
                if(p->w)add(a.pages[p->page]);
                if(!p->more)break;
            }
        }
    }
    void clips(const AtlasSheets& a,int from,int to){for(;from<=to;++from)frames(a,from,0,1<<15);}
};
