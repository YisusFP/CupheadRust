#pragma once
// Layout matches pack_head_v2.py. Keep the previous bank as a fallback.
struct HeadDetail {
    Sprite pages[52]{};
    unsigned hits[DEVIL_P3_ANIM_COUNT]{},miss[DEVIL_P3_ANIM_COUNT]{};
    bool enabled=false;
    int current=-1,next=-1,ear=-1;

    static int base(int id){
        switch(id){
        case DEVIL_P3_HEAD_BOMB_L:return 0;
        case DEVIL_P3_HEAD_BOMB_R:return 9;
        case DEVIL_P3_HEAD_SPIRAL:return 18;
        case DEVIL_P3_HEAD_GRIMACE:return 25;
        case DEVIL_P3_HEAD_WHINCE_S:return 32;
        case DEVIL_P3_HEAD_WHINCE:return 36;
        case DEVIL_P3_HEAD_WHINCE_E:return 38;
        case DEVIL_P3_HEAD_CRY:return 41;
        default:return -1;
        }
    }
    void open(){
        *this=HeadDetail{};
        static SDL_Texture textures[52];
        for(int i=0;i<52;++i){
            auto& t=textures[i];
            t={};
            snprintf(t.path,sizeof t.path,"assets/head_v2_%d.gu",i);
            if(i==0 || i==51){
                SceIoStat st{};
                if(sceIoGetstat(t.path,&st)<0 || st.st_size!=263184)return;
            }
            t.w=t.h=t.tw=t.th=512;
            t.slot=-1;
            t.u_scale=t.v_scale=1.f;
            t.crop={0,0,512,512};
            t.color={255,255,255,255};
            t.mode=SDL_BLENDMODE_BLEND;
            pages[i]={&t,512,512};
        }
        enabled=true;
    }
    void predict(int id,DevilStream& stream){
        int b=base(id);
        if(!enabled || b<0)return;
        stream.add(pages[b]);
        stream.add(pages[b+1]);
        if(b==0 || b==9)stream.add(pages[b==0?50:51]);
        if(b==25)stream.add(pages[32]);
        if(b==32){stream.add(pages[34]);stream.add(pages[35]);stream.add(pages[36]);}
        if(b==36){stream.add(pages[38]);stream.add(pages[39]);stream.add(pages[40]);}
        if(b==38){stream.add(pages[40]);}
    }
    bool pump(){
        for(int* pending:{&current,&ear,&next}){
            int i=*pending;
            *pending=-1;
            if(i>=0 && pages[i].tex->slot<0 && queue_page(pages[i],true))return true;
        }
        return false;
    }
    const Sprite* get(int id,int local,DevilSpriteFrame& f){
        int b=base(id);
        if(!enabled || b<0)return nullptr;
        const auto& anim=DEVIL_P3_ANIMS[id];
        if(unsigned(local)>=unsigned(anim.count))return nullptr;
        int i=b+local/4;
        if(i>=50)return nullptr;
        current=i;
        next=(local/4+1)*4<anim.count?i+1:(anim.loop?b:(b==32?36:(b==36?38:-1)));
        if((b==0 || b==9) && local<27)ear=b==0?50:51;
        if(pages[i].tex->slot<0){++miss[id];poses.late=true;return nullptr;}
        ++hits[id];
        f.page=0; f.x=3+256*(local%2); f.y=3+256*(local/2%2);
        f.w=f.h=250;
        return &pages[i];
    }
    const Sprite* foreground(bool right,int tick,DevilSpriteFrame& f){
        int n=tick-(right?39:35);
        if(!enabled || n<0 || n>=(right?14:15))return nullptr;
        int i=right?51:50;
        if(pages[i].tex->slot<0){ear=i;++miss[DEVIL_P3_HEAD_BOMB_MASK];return nullptr;}
        ++hits[DEVIL_P3_HEAD_BOMB_MASK];
        int pose=n+int(right);
        f=DEVIL_P3_FRAMES[DEVIL_P3_ANIMS[DEVIL_P3_HEAD_BOMB_MASK].start+(pose<12?pose:11)];
        f.page=0; f.x=3+128*(n%4); f.y=3+128*(n/4);
        f.w=f.h=122;
        return &pages[i];
    }
};
