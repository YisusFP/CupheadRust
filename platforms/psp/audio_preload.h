#pragma once
// Audio de la pantalla de resultados, leido mientras se ve la tarjeta de K.O.
// Son 11 archivos al final de assets/audio y abrir cada uno recorre la carpeta entera en la FAT
// (~190 ms): hacerlo al entrar congelaba el juego 2.1 s. Solo lo incluye audio.cpp.
namespace {
struct Preload {
    static constexpr int most=12;
    const char* path[most]={};
    SoundClip clip[most]={};
    int count=0;
    const char* music=nullptr;
    float volume=0;
    SceUID thread=-1;
    std::atomic<bool> stop{false};
    std::atomic<bool> music_ready{false};
} preload_audio;

int preload_main(SceSize,void*){
    auto& p=preload_audio;
    // La pista va primero: es la unica que debe sonar en el mismo cuadro del cambio.
    if(p.music && !p.stop.load() && prime_music(standby,p.music,p.volume,true))
        p.music_ready.store(true,std::memory_order_release);
    for(int i=0;i<p.count && !p.stop.load();++i)p.clip[i]=read_wav(p.path[i]);
    return 0;
}
void preload_join(){
    auto& p=preload_audio;
    if(p.thread<0)return;
    sceKernelWaitThreadEnd(p.thread,nullptr);
    sceKernelDeleteThread(p.thread);
    p.thread=-1;
}
bool preload_take(const char* path,SoundClip& out){
    auto& p=preload_audio;
    for(int i=0;i<p.count;++i)if(p.path[i] && !std::strcmp(p.path[i],path)){
        preload_join();
        out=p.clip[i];
        p.clip[i]={nullptr,0,256};
        p.path[i]=nullptr;
        return out.data!=nullptr; // Un fallo (suspension, tarjeta) vuelve a la lectura directa.
    }
    return false;
}
bool preload_take_music(const char* path){
    auto& p=preload_audio;
    if(!p.music || std::strcmp(p.music,path))return false;
    preload_join();
    p.music=nullptr;
    return p.music_ready.exchange(false,std::memory_order_acquire);
}
}

void audio_preload(const char* const* paths,int count,const char* music,float volume){
    auto& p=preload_audio;
    if(p.thread>=0 || p.count || p.music)return;
    if(count>Preload::most)count=Preload::most;
    for(int i=0;i<count;++i){p.path[i]=paths[i];p.clip[i]={nullptr,0,256};}
    p.count=count;
    p.music=standby.fp?nullptr:music;
    p.volume=volume;
    p.stop.store(false);
    // Por debajo del juego (0x20) y del lector de musica (0x19): solo usa los huecos del cuadro.
    p.thread=sceKernelCreateThread("audio_preload",preload_main,0x2c,0x8000,PSP_THREAD_ATTR_USER,nullptr);
    if(p.thread>=0 && sceKernelStartThread(p.thread,0,nullptr)<0){
        sceKernelDeleteThread(p.thread);
        p.thread=-1;
    }
    if(p.thread<0){p.count=0;p.music=nullptr;}
}

void audio_preload_drop(){
    auto& p=preload_audio;
    p.stop.store(true);
    preload_join();
    for(int i=0;i<p.count;++i)free_wav(&p.clip[i]);
    if(p.music_ready.exchange(false) && standby.fp){std::fclose(standby.fp);standby.fp=nullptr;}
    p.count=0;
    p.music=nullptr;
}
