#pragma once
// Una hoja nitida que llega tarde no se cambia por la normal, que en el infierno tiene un cuarto de los texeles:
// se deja en pantalla la ultima pose nitida de ese clip, como mucho 0,2 s. A 12 poses por segundo son una o dos.
namespace perf {unsigned now();}
struct PoseHold {
    struct Held {const Sprite* page;DevilSpriteFrame frame;unsigned at;int key;};
    static constexpr unsigned most=200000;
    Held rows[16]{};
    bool late=false; // Lo marcan los *_detail.h: la pose tiene hoja nitida, pero aun no esta en memoria.
    unsigned held=0,normal=0;
    static int key(bool first,int id){
        // El cuerpo en el trono y la cabeza de arana tambien son uno solo.
        if(first)switch(id){
            case DEVIL_P1_SPIDER_START:case DEVIL_P1_SPIDER_LOOP:case DEVIL_P1_SPIDER_END:
            case DEVIL_P1_DRAGON_START:case DEVIL_P1_DRAGON_LEFT:case DEVIL_P1_DRAGON_RIGHT:
            case DEVIL_P1_DRAGON_MID_L:case DEVIL_P1_DRAGON_MID_R:case DEVIL_P1_DRAGON_END:return 1001;
            case DEVIL_P1_SPIDER_FALL:case DEVIL_P1_SPIDER_SPLAT:case DEVIL_P1_SPIDER_UP:return 1002;
            default:return 1+id;
        }
        // La cabeza es una sola: al cambiar de clip vale la ultima pose del anterior. BOMB_R se dibuja volteada.
        switch(id){
            case DEVIL_P3_HEAD_BOMB_L:case DEVIL_P3_HEAD_SPIRAL:case DEVIL_P3_HEAD_TRANS_A:case DEVIL_P3_HEAD_TRANS_B:
            case DEVIL_P3_HEAD_GRIMACE:case DEVIL_P3_HEAD_WHINCE_S:case DEVIL_P3_HEAD_WHINCE:case DEVIL_P3_HEAD_WHINCE_E:
            case DEVIL_P3_HEAD_CRY_START:case DEVIL_P3_HEAD_CRY:return 1000;
        }
        return 300+id;
    }
    const Sprite* pose(bool first,int id,const Sprite* page,DevilSpriteFrame& frame){
        const int k=key(first,id);
        const unsigned now=perf::now();
        const bool waiting=late;
        late=false;
        Held* row=nullptr;
        for(auto& r:rows)if(r.key==k){row=&r;break;}
        if(page){
            if(!row){
                row=rows;
                for(auto& r:rows)if(!r.key || int(r.at-row->at)<0){row=&r;if(!r.key)break;}
            }
            *row={page,frame,now,k};
            return page;
        }
        if(!waiting)return nullptr; // Ese dibujo solo existe en la hoja normal, que ya es nitida.
        if(row && now-row->at<most && row->page->tex->slot>=0){
            ++held;
            frame=row->frame;
            return row->page;
        }
        ++normal;
        return nullptr;
    }
    void reset(){for(auto& r:rows)r={};late=false;}
};
static PoseHold poses;
