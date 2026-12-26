#pragma once
// Hojas HD del Diablo en un solo archivo (devil_hd.bnd, pack_hd_bank.py). Lo incluye gu_assets.cpp.
// Sueltas son 328 archivos en una carpeta de 1200: abrir uno tarda ~110 ms y leerlo otros 26. Aqui el
// archivo ya esta abierto y cada hoja ocupa ~45 KB, asi que llega en uno o dos cuadros.
struct HdBank {
    struct Entry {unsigned path,offset,size;}; // Ordenadas por el hash de la ruta.
    static constexpr unsigned most=352;
    Entry entries[most];
    unsigned count=0;
    int file=-1;
    void close(){
        if(file>=0)sceIoClose(file);
        file=-1;count=0;
    }
    // limit: lo que cabe en la mitad del bufer de lectura.
    void open(const char* path,unsigned limit){
        close();
        const int f=sceIoOpen(path,PSP_O_RDONLY,0);
        if(f<0)return;
        unsigned h[2];
        const unsigned length=unsigned(sceIoLseek32(f,0,PSP_SEEK_END));
        bool ok=sceIoLseek32(f,0,PSP_SEEK_SET)==0 && sceIoRead(f,h,8)==8 && !memcmp(h,"HDB1",4) &&
            h[1] && h[1]<=most && sceIoRead(f,entries,h[1]*sizeof(Entry))==int(h[1]*sizeof(Entry));
        for(unsigned i=0;ok && i<h[1];++i){
            const auto& e=entries[i];
            ok=e.size>1028 && e.size<=limit && e.offset<=length && e.size<=length-e.offset &&
                (!i || entries[i-1].path<e.path);
        }
        if(!ok){sceIoClose(f);return;}
        file=f;count=h[1];
    }
    const Entry* find(const char* path)const{
        if(!count)return nullptr;
        const unsigned h=bank_hash(path,strlen(path));
        unsigned lo=0,hi=count;
        while(lo<hi){const unsigned mid=(lo+hi)/2;if(entries[mid].path<h)lo=mid+1;else hi=mid;}
        return lo<count && entries[lo].path==h?entries+lo:nullptr;
    }
    bool seek(const Entry& e){return file>=0 && sceIoLseek32(file,int(e.offset),PSP_SEEK_SET)==int(e.offset);}
};
HdBank hdBank;
