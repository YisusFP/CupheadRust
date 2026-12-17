package io.yisusfp.cupheadrust;

import android.content.Context;
import android.content.SharedPreferences;
import android.graphics.*;
import android.view.View;
import java.util.Locale;

final class PerfHud extends View {
    private static native void reset(boolean enabled);
    private static native void readStats(float[] sample);
    private final float[] data=new float[143];
    private final PerfLog log;
    private final Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG);
    private final SharedPreferences prefs;
    private final float scale;
    private int mode;
    private boolean active;
    private String fps="— FPS", frame="",cpu="",peak="",present="";
    private final Runnable sample=new Runnable(){
        @Override public void run(){
            if(!active)return;
            readStats(data);
            log.append(data);
            if(mode==0){postDelayed(this,1000);return;}
            fps=String.format(Locale.US,"%.0f FPS",data[0]);
            if(mode==2){
                frame=String.format(Locale.US,"%.1f ms",data[6]);
                cpu=String.format(Locale.US,"CPU %.0f%%    RAM %.0f MiB",data[2],data[7]);
                peak=String.format(Locale.US,"Pico %.1f ms    >25 ms: %.0f",data[3],data[4]);
                present=String.format(Locale.US,"%s  %.1f ms%s",data[138]==0?"LIBRE":"VSYNC",data[1],
                    data[139]<0?"":"   Enemigos: "+(int)data[139]);
            }
            invalidate();
            postDelayed(this,1000);
        }
    };

    PerfHud(Context ctx){
        super(ctx);
        log=new PerfLog(ctx);
        scale=getResources().getDisplayMetrics().heightPixels/720f;
        prefs=ctx.getSharedPreferences("performance",Context.MODE_PRIVATE);
        mode=prefs.getInt("mode",1);
        paint.setTypeface(Typeface.create(Typeface.MONOSPACE,Typeface.BOLD));
        setContentDescription("Rendimiento. Toca para cambiar de vista, mantén para reiniciar.");
        setOnClickListener(v->{
            mode=(mode+1)%3;
            prefs.edit().putInt("mode",mode).apply();
            requestLayout();
            frame=cpu=peak=present="";
            invalidate();
        });
        setOnLongClickListener(v->{if(mode!=0)restart();return true;});
    }
    void resume(){active=true;restart();}
    void stop(){
        if(active){readStats(data);if(data[128]>50)log.append(data);}
        active=false;removeCallbacks(sample);reset(false);
    }
    private void restart(){
        removeCallbacks(sample);
        reset(active);
        java.util.Arrays.fill(data,0);
        fps="— FPS";frame=cpu=peak=present="";
        if(active)postDelayed(sample,1000);
        invalidate();
    }
    @Override protected void onMeasure(int w,int h){
        setMeasuredDimension(Math.round(scale*(mode==2?366:mode==1?144:104)),
                            Math.round(scale*(mode==2?226:84)));
    }
    @Override protected void onDraw(Canvas canvas){
        canvas.save();
        canvas.scale(scale,scale);
        paint.setColor(mode==0?0x66000000:0xd0141b24);
        canvas.drawRoundRect(14,16,mode==2?364:mode==1?142:102,mode==2?224:78,16,16,paint);
        paint.setColor(mode==0?0xbbeef6fc:data[0]>=55?0xff83f6c0:data[0]>=40?0xffffd377:0xffff958b);
        paint.setTextSize(mode==0?21:25);
        canvas.drawText(mode==0?"FPS":fps,32,55,paint);
        if(mode==2){
            paint.setColor(0xffeef6fc);
            paint.setTextSize(20);
            canvas.drawText(frame,208,54,paint);
            paint.setTextSize(18);
            canvas.drawText(cpu,32,84,paint);
            canvas.drawText(peak,32,110,paint);
            canvas.drawText(present,32,136,paint);
            paint.setColor(0x55ffffff);
            canvas.drawRect(32,188,344,190,paint);
            int n=(int)data[5];
            for(int i=0;i<n;i++){
                float ms=data[8+i],x=32+(120-n+i)*2.6f;
                paint.setColor(ms>33.34f?0xffff736f:ms>20?0xffffcb68:0xff78dcc3);
                canvas.drawRect(x,209-Math.min(60,ms*1.2f),x+2,209,paint);
            }
        }
        canvas.restore();
    }
}
