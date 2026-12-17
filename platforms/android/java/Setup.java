package io.yisusfp.cupheadrust;

import android.app.Activity;
import android.content.Intent;
import android.graphics.*;
import android.net.Uri;
import android.os.Bundle;
import android.view.*;
import android.widget.*;
import java.io.*;
import java.security.MessageDigest;
import java.util.*;
import java.util.zip.*;

public final class Setup extends Activity {
    private TextView text;
    private Button select;
    private ProgressBar bar;
    private volatile boolean busy;
    private final List<String> entries=new ArrayList<>();
    private String version;
    private File marker;

    private static String hex(byte[] bytes) {
        StringBuilder out=new StringBuilder();
        for(byte b:bytes) out.append(Character.forDigit((b>>4)&15,16)).append(Character.forDigit(b&15,16));
        return out.toString();
    }
    private void launch(){
        startActivity(new Intent(this,Game.class));
        finish();
    }
    @Override protected void onCreate(Bundle state) {
        super.onCreate(state);
        LinearLayout layout=new LinearLayout(this);
        layout.setOrientation(LinearLayout.VERTICAL);
        layout.setGravity(Gravity.CENTER);
        layout.setBackgroundColor(0xff19202a);
        setContentView(layout);
        TextView title=new TextView(this);
        title.setText("CupheadRust   /   Android");
        title.setTextColor(0xffffcb71);
        title.setTextSize(26);
        title.setTypeface(Typeface.SERIF,Typeface.BOLD);
        layout.addView(title);
        text=new TextView(this);
        text.setPadding(38,24,38,24);
        text.setGravity(Gravity.CENTER);
        text.setTextSize(16);
        layout.addView(text);
        bar=new ProgressBar(this,null,android.R.attr.progressBarStyleHorizontal);
        bar.setVisibility(View.GONE);
        layout.addView(bar,getResources().getDisplayMetrics().widthPixels/2,-2);
        select=new Button(this);
        select.setText("Elegir recursos.zip");
        layout.addView(select);
        select.setOnClickListener(v -> {
            try {
                startActivityForResult(new Intent(Intent.ACTION_OPEN_DOCUMENT)
                    .addCategory(Intent.CATEGORY_OPENABLE).setType("*/*"),7);
            } catch(android.content.ActivityNotFoundException e) {
                text.setText("No se encontró un selector de archivos.");
            }
        });
        try(BufferedReader r=new BufferedReader(new InputStreamReader(getAssets().open("files.txt"),"UTF-8"))) {
            MessageDigest hash=MessageDigest.getInstance("SHA-256");
            for(String line;(line=r.readLine())!=null;){
                entries.add(line);
                hash.update((line+"\n").getBytes("UTF-8"));
            }
            version=hex(hash.digest());
            marker=new File(getFilesDir(),"ready-"+version);
            if(marker.isFile() && new File(getFilesDir(),"assets/hud_atlas.png").isFile()){
                launch();return;
            }
            text.setText("Selecciona el ZIP sin descomprimirlo.\nReserva 1,6 GB adicionales para la instalación.");
        } catch(Exception e) {
            select.setEnabled(false);
            text.setText("Manifiesto no disponible. Reinstala el APK.");
        }
    }
    @Override protected void onActivityResult(int req,int result,Intent data){
        super.onActivityResult(req,result,data);
        if(req!=7||result!=RESULT_OK||data==null||data.getData()==null||busy)return;
        Uri uri=data.getData();
        busy=true;
        select.setEnabled(false);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        text.setText("Verificando y copiando los recursos…");
        bar.setMax(entries.size());
        bar.setVisibility(View.VISIBLE);
        new Thread(()->{
            try {
                install(uri);
                runOnUiThread(()->{busy=false;if(!isDestroyed()&&!isFinishing())launch();});
            } catch(Exception e){
                android.util.Log.e("Setup","Import",e);
                runOnUiThread(()->{
                    busy=false;
                    getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
                    text.setText("No se pudo importar. Revisa el ZIP y el espacio libre.\n"+e.getMessage());
                    select.setEnabled(true);
                });
            }
        },"import").start();
    }
    private void install(Uri uri) throws Exception {
        File root=new File(getFilesDir(),"assets");
        MessageDigest hash=MessageDigest.getInstance("SHA-256");
        byte[] buf=new byte[131072];
        try(InputStream source=getContentResolver().openInputStream(uri);
            ZipInputStream zip=new ZipInputStream(new BufferedInputStream(source,131072))){
            int count=0;
            for(String line:entries){
                String[] fields=line.split(" ",3);
                long size=Long.parseLong(fields[1]);
                ZipEntry entry=zip.getNextEntry();
                if(entry==null||!fields[2].equals(entry.getName()))throw new IOException("El ZIP no corresponde al APK.");
                File dst=new File(root,fields[2]);
                if(!dst.getCanonicalPath().startsWith(root.getCanonicalPath()+"/"))throw new IOException("Ruta no válida");
                File dir=dst.getParentFile();
                if(!dir.isDirectory()&&!dir.mkdirs())throw new IOException("No se pudo crear la carpeta");
                File part=new File(dir,dst.getName()+".part");
                hash.reset();
                long n=0;
                try(FileOutputStream out=new FileOutputStream(part)){
                    for(int len;(len=zip.read(buf))!=-1;){
                        n+=len;
                        if(n>size)throw new IOException("Tamaño incorrecto");
                        hash.update(buf,0,len);
                        out.write(buf,0,len);
                    }
                }
                if(n!=size||!fields[0].equals(hex(hash.digest())))throw new IOException("Archivo incompleto: "+fields[2]);
                if(!part.renameTo(dst))throw new IOException("No se pudo guardar "+fields[2]);
                int done=++count;
                if(done%10==0||done==entries.size())runOnUiThread(()->bar.setProgress(done));
            }
            if(zip.getNextEntry()!=null)throw new IOException("Hay archivos adicionales");
        }
        marker.createNewFile();
    }
    @Override public void onBackPressed(){if(!busy)super.onBackPressed();}
}
