package io.yisusfp.cupheadrust;

import org.libsdl.app.SDLActivity;
import android.graphics.*;
import android.os.Bundle;
import android.view.*;
import static android.view.KeyEvent.*;

public final class Game extends SDLActivity {
    private Pad pad;
    private PerfHud perf;
    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        if(mLayout==null)return;
        pad=new Pad();
        mLayout.addView(pad,new ViewGroup.LayoutParams(-1,-1));
        perf=new PerfHud(this);
        mLayout.addView(perf);
    }
    @Override protected void onResume(){
        super.onResume();
        if(perf!=null)perf.resume();
    }
    @Override protected void onPause(){
        if(perf!=null)perf.stop();
        if(pad!=null)pad.release();
        super.onPause();
    }
    @Override public void onWindowFocusChanged(boolean focus){
        if(!focus&&pad!=null)pad.release();
        super.onWindowFocusChanged(focus);
    }
    @Override public void onBackPressed(){
        if(pad!=null){onNativeKeyDown(KEYCODE_ESCAPE);onNativeKeyUp(KEYCODE_ESCAPE);}
    }
    private final class Pad extends View {
        private final Paint paint=new Paint(Paint.ANTI_ALIAS_FLAG);
        private final int[] key={KEYCODE_DPAD_LEFT,KEYCODE_DPAD_RIGHT,KEYCODE_DPAD_UP,KEYCODE_DPAD_DOWN,
            KEYCODE_Z,KEYCODE_X,KEYCODE_SHIFT_LEFT,KEYCODE_V,KEYCODE_C,KEYCODE_Q,KEYCODE_E,KEYCODE_ESCAPE};
        private final String[] labels={"","","","","SALTO","TIRO","DASH","EX","FIJAR","ARMA","EQUIPO","II"};
        // Units at 720 high. Actions follow the right edge and ARMA follows the left.
        private final int[] dx={0,0,0,0,126,312,120,270,471,91,222,96};
        private final int[] y={0,0,0,0,599,607,410,455,616,352,78,78};
        private final int[] radius={0,0,0,0,77,66,63,62,49,49,44,44};
        private static final float X=210,Y=535,R=119,TRAVEL=77;
        private int stickId=-1;
        private float tx,ty;
        private int held;
        private boolean visible=true;
        private float w,scale;
        Pad(){super(Game.this);paint.setTextAlign(Paint.Align.CENTER);paint.setTypeface(Typeface.DEFAULT_BOLD);}
        @Override protected void onSizeChanged(int width,int height,int oldw,int oldh){
            scale=Math.min(height/720f,width/1080f); w=width/scale;
        }
        private float cx(int i){return i==9?dx[i]:w-dx[i];}
        private void update(int mask){
            int changed=held^mask;
            if(changed==0)return;
            for(int i=0;i<key.length;i++){
                int bit=1<<i;
                if((changed&bit)!=0){
                    if((mask&bit)!=0)onNativeKeyDown(key[i]);else onNativeKeyUp(key[i]);
                }
            }
            held=mask;
            invalidate();
        }
        void release(){
            stickId=-1;
            tx=ty=0;
            update(0);
            invalidate();
        }
        private int direction(float x,float y){
            float d=(float)Math.hypot(x,y);
            float k=d>TRAVEL?TRAVEL/d:1;
            tx=x*k; ty=y*k;
            if(d<23)return 0;
            int m=0;
            if(Math.abs(x)>.414214f*Math.abs(y))m|=x<0?1:2;
            if(Math.abs(y)>.414214f*Math.abs(x))m|=y<0?4:8;
            return m;
        }
        private int button(float x,float py){
            for(int i=4;i<key.length;i++){
                float a=x-cx(i),b=py-y[i],r=radius[i]+7;
                if(a*a+b*b<=r*r)return 1<<i;
            }
            return 0;
        }
        @Override public boolean onTouchEvent(MotionEvent e){
            int action=e.getActionMasked(),idx=e.getActionIndex();
            if(action==MotionEvent.ACTION_CANCEL||action==MotionEvent.ACTION_UP){
                release();return true;
            }
            if(scale<=0)return true;
            float x=e.getX(idx)/scale,py=e.getY(idx)/scale;
            if(action==MotionEvent.ACTION_DOWN&&Math.abs(x-w*.5f)<66&&py<88){
                release(); visible=!visible;invalidate();return true;
            }
            if(!visible)return true;
            if((action==MotionEvent.ACTION_DOWN||action==MotionEvent.ACTION_POINTER_DOWN)
                    &&stickId<0&&Math.hypot(x-X,py-Y)<=R+25){
                stickId=e.getPointerId(idx);
            }
            int next=0;
            boolean hasStick=false;
            for(int i=0;i<e.getPointerCount();i++){
                if(action==MotionEvent.ACTION_POINTER_UP&&i==idx)continue;
                float px=e.getX(i)/scale, yy=e.getY(i)/scale;
                if(e.getPointerId(i)==stickId){
                    next|=direction(px-X,yy-Y);
                    hasStick=true;
                } else next|=button(px,yy);
            }
            if(!hasStick){stickId=-1;tx=ty=0;}
            update(next);
            invalidate();
            return true;
        }
        private void disc(Canvas c,float x,float y,float r,boolean down){
            paint.setStyle(Paint.Style.FILL);
            paint.setColor(down?0xa1ffdfa4:0x720c0d11);
            c.drawCircle(x,y,r,paint);
            paint.setStyle(Paint.Style.STROKE);
            paint.setStrokeWidth(4);
            paint.setColor(0x88000000);
            c.drawCircle(x,y,r,paint);
            paint.setStrokeWidth(2);
            paint.setColor(down?0xeaffffff:0x60ffffff);
            c.drawCircle(x,y,r-7,paint);
            paint.setStyle(Paint.Style.FILL);
        }
        @Override protected void onDraw(Canvas c){
            c.save();c.scale(scale,scale);
            paint.setStyle(Paint.Style.FILL);
            paint.setColor(0x55111111);
            c.drawRoundRect(w*.5f-55,22,w*.5f+55,70,22,22,paint);
            paint.setColor(0xbaffffff);
            paint.setTextSize(18);
            c.drawText(visible?"OCULTAR":"MANDO",w*.5f,53,paint);
            if(visible){
                disc(c,X,Y,R,false);
                paint.setColor(0x85ffffff);
                paint.setStrokeWidth(6);
                c.save();
                for(int i=0;i<4;i++){
                    c.drawLine(X-13,Y-83,X,Y-96,paint);
                    c.drawLine(X+13,Y-83,X,Y-96,paint);
                    c.rotate(90,X,Y);
                }
                c.restore();
                paint.setColor(stickId<0?0x82ffffff:0xdfffffff);
                c.drawCircle(X+tx,Y+ty,32,paint);
                for(int i=4;i<key.length;i++){
                    boolean down=(held&(1<<i))!=0;
                    float x=cx(i),cy=y[i];
                    disc(c,x,cy,radius[i],down);
                    paint.setColor(down?0xff211b15:0xcaffffff);
                    paint.setTextSize(i==10?15:i==11||i==7?34:i==8||i==9?19:26);
                    c.drawText(labels[i],x,cy-(paint.descent()+paint.ascent())*.5f,paint);
                }
            }
            c.restore();
        }
    }
}
