package io.yisusfp.cupheadrust;

import android.content.Context;
import android.util.Log;
import java.io.*;
import java.util.*;
import java.util.concurrent.*;

final class PerfLog {
    private static final String[] modes={"titulo","intro","casa","tutorial","mapa","sandbox",
        "verduras","diablo","goopy","ranas","flor","hilda","bosque","arbol","mausoleo",
        "tutorial_avion","puerta","tienda","transicion","pausa","resultados","mixta"};
    private static final String header="unix_ms,escena,periodo_ms,cuadros,fps,intervalos,media_ms,pico_ms,mas25,mas50,mas100,presentar_ms,cpu_pct,ram_mib,sin_cuadro_ms,vsync_solicitado,bosque_max,x_pico,flores_pico,spikers_pico\n";
    private static final ExecutorService writer=Executors.newSingleThreadExecutor();
    private final File folder;
    private File file;
    private boolean failed;
    PerfLog(Context ctx){folder=ctx.getExternalFilesDir("performance");}
    void append(float[] data){
        if(folder==null)return;
        final long now=System.currentTimeMillis();
        final float[] d=data.clone();
        writer.execute(()->{
            if(failed)return;
            try {
                if(file==null||file.length()>=2097152){
                    file=new File(folder,"perf-"+now+".csv");
                    if(!file.createNewFile())throw new IOException("Registro duplicado");
                    File[] all=folder.listFiles((dir,name)->name.matches("perf-[0-9]+[.]csv"));
                    if(all!=null){
                        Arrays.sort(all);
                        for(int i=0;i<all.length-12;i++)if(!file.equals(all[i]))all[i].delete();
                    }
                }
                String scene=modes[(int)d[135]];
                String row=String.format(Locale.US,"%d,%s,%.2f,%.0f,%.2f,%.0f,%.3f,%.3f,%.0f,%.0f,%.0f,%.3f,%.1f,%.1f,%.2f,%.0f,%.0f,%.1f,%.0f,%.0f\n",
                    now,scene,d[128],d[129],d[0],d[136],d[130],d[131],d[132],d[133],d[134],d[1],d[2],d[7],d[137],d[138],d[139],d[140],d[141],d[142]);
                try(FileOutputStream stream=new FileOutputStream(file,true)){
                    if(file.length()==0)stream.write(header.getBytes("UTF-8"));
                    stream.write(row.getBytes("UTF-8"));
                }
            } catch(Exception e){
                failed=true;
                Log.e("PerfLog","No se pudo escribir el registro",e);
            }
        });
    }
}
