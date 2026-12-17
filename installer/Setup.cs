using System;
using System.IO;
using System.IO.Compression;
using System.Reflection;
using System.Security.Cryptography;
using System.Collections.Generic;
using System.Linq;
using System.Windows.Forms;
using System.Drawing;
using System.Threading.Tasks;

class Setup : Form {
    const string Prefix="PSP/GAME/CupheadRustGU/";
    static Stream Embedded(string name){return Assembly.GetExecutingAssembly().GetManifestResourceStream(name);}
    static string Read(string key){using(var r=new StreamReader(Embedded(key)))return r.ReadToEnd().Trim();}
    static string VersionName=Read("revision");
    static string Hash(string path){
        using(var sha=SHA256.Create())
        using(var f=File.OpenRead(path))return BitConverter.ToString(sha.ComputeHash(f)).Replace("-","").ToLowerInvariant();
    }
    static string Root(string path){
        if(String.IsNullOrWhiteSpace(path)||!Directory.Exists(path))throw new IOException("Elige una carpeta de destino existente.");
        string dir=Path.GetFullPath(path).TrimEnd('\\','/');
        foreach(string part in new[]{"PSP","GAME","CupheadRustGU"}){
            dir=Path.Combine(dir+"\\",part);
        }
        return Path.GetFullPath(dir);
    }
    static void Safe(string path){
        for(var d=new DirectoryInfo(path);d!=null;d=d.Parent)
            if(d.Exists&&(d.Attributes&FileAttributes.ReparsePoint)!=0)throw new IOException("Destino con enlace de carpeta: "+d.FullName);
    }
    static Stream Source(string name,string input,ZipArchive zip){
        if(name=="EBOOT.PBP")return Embedded("boot");
        if(zip!=null){
            var e=zip.GetEntry(Prefix+name)??zip.GetEntry(name);
            if(e!=null)return e.Open();
        }else if(Directory.Exists(input)){
            foreach(var p in new[]{Path.Combine(input,name),Path.Combine(input,Prefix,name)})
                if(File.Exists(p))return File.OpenRead(p);
        }
        throw new IOException("Falta "+name+". Selecciona el ZIP completo "+VersionName+" o una carpeta preparada del port. Steam por sí solo aún no sirve como origen.");
    }
    static string Install(string input,string path,Action<int,string> status){
        var root=Root(path);
        Safe(root);
        var files=Read("files").Split(new[]{'\r','\n'},StringSplitOptions.RemoveEmptyEntries)
            .OrderBy(x=>x.EndsWith("EBOOT.PBP")).ToDictionary(x=>x.Substring(66),x=>x.Substring(0,64));
        var work=Path.Combine(Path.GetFullPath(path),"CupheadRust-temp-"+Guid.NewGuid().ToString("N"));
        var pending=new List<string>();
        var undo=new Stack<Action>();
        bool keep=false;
        try{
            int n=0;
            using(var zip=File.Exists(input)?ZipFile.OpenRead(input):null){
                foreach(var item in files){
                    string name=item.Key;
                    if(!(name=="EBOOT.PBP"||name.StartsWith("assets/"))||name.Contains("..")||name.Contains(":")||name.Contains("\\"))throw new IOException("Ruta inválida");
                    string target=Path.Combine(root,name), temp=Path.Combine(work,"new",name);
                    Safe(Path.GetDirectoryName(target));
                    status(++n*85/files.Count,"Verificando "+n+" de "+files.Count+"   ·   "+Path.GetFileName(name));
                    if(File.Exists(target)&&Hash(target)==item.Value)continue;
                    using(var src=Source(name,input,zip)){
                        Directory.CreateDirectory(Path.GetDirectoryName(temp));
                        using(var dest=File.Open(temp,FileMode.CreateNew))src.CopyTo(dest);
                    }
                    if(Hash(temp)!=item.Value)throw new IOException("Archivo dañado o de otra versión: "+name);
                    pending.Add(name);
                }
            }
            int done=0;
            foreach(var name in pending.OrderBy(x=>x=="EBOOT.PBP")){
                string target=Path.Combine(root,name), backup=Path.Combine(work,"old",name);
                status(85+15*done++/pending.Count,"Instalando "+Path.GetFileName(name));
                Directory.CreateDirectory(Path.GetDirectoryName(target));
                if(File.Exists(target)){
                    Directory.CreateDirectory(Path.GetDirectoryName(backup));
                    File.Move(target,backup);
                    undo.Push(()=>File.Move(backup,target));
                }
                File.Move(Path.Combine(work,"new",name),target);
                undo.Push(()=>File.Delete(target));
                if(Hash(target)!=files[name])throw new IOException("Error de escritura: "+name);
            }
            return VersionName+" verificada. Archivos actualizados: "+pending.Count+" de "+files.Count+".";
        }catch(Exception ex){
            while(undo.Count>0)try{undo.Pop()();}catch{keep=true;}
            if(keep)throw new IOException(ex.Message+" Revisa el respaldo en "+work);
            throw;
        }finally{
            if(!keep&&Directory.Exists(work))Directory.Delete(work,true);
        }
    }
    static string Pick(){
        using(var d=new FolderBrowserDialog())return d.ShowDialog()==DialogResult.OK?d.SelectedPath:null;
    }
    TextBox source=new TextBox(), destination=new TextBox();
    Label info=new Label();
    ProgressBar bar=new ProgressBar();
    bool running;
    void Add(Control control,int x,int y,int w,int h,string title){
        control.Text=title;control.SetBounds(x,y,w,h);Controls.Add(control);
    }
    Setup(){
        Text="CupheadRust   /   Instalador independiente"; Font=new Font("Segoe UI",10);
        ClientSize=new Size(650,390); StartPosition=FormStartPosition.CenterScreen;
        FormBorderStyle=FormBorderStyle.FixedDialog; MaximizeBox=false;
        BackColor=Color.FromArgb(250,245,227);
        Add(new Label{Font=new Font("Georgia",21,FontStyle.Bold)},22,18,610,44,"CupheadRust   ·   PSP  /  "+VersionName);
        Add(new Label(),25,71,600,25,"1. Paquete del port  ·  ZIP o carpeta con assets preparados");
        var zip=new Button();var folder=new Button();var browse=new Button();var go=new Button();
        var local=Path.GetFullPath(Path.Combine(AppDomain.CurrentDomain.BaseDirectory,"..","builds","psp"));
        Add(source,25,98,410,30,Directory.Exists(Path.Combine(local,"assets"))?local:"");
        Add(zip,442,96,72,30,"ZIP…");Add(folder,520,96,105,30,"Carpeta…");
        zip.Click+=delegate{using(var d=new OpenFileDialog{Filter="Paquete ZIP|*.zip"})if(d.ShowDialog()==DialogResult.OK)source.Text=d.FileName;};
        folder.Click+=delegate{source.Text=Pick()??source.Text;};
        Add(new Label(),25,132,600,28,"Puedes dejarlo vacío si la PSP ya tiene todos los recursos de esta versión.");
        Add(new Label(),25,171,600,25,"2. Raíz de la Memory Stick o carpeta de salida en el PC");
        Add(destination,25,198,490,30,"");Add(browse,520,196,105,30,"Elegir…");
        browse.Click+=delegate{destination.Text=Pick()??destination.Text;};
        Add(new Label(),25,230,605,28,"Se usará PSP\\GAME\\CupheadRustGU. Se conservan las partidas y los controles.");
        Add(bar,25,269,600,13,"");Add(info,25,292,600,32,"Listo para comprobar los archivos.");
        Add(go,352,330,273,41,"Verificar e instalar");
        go.BackColor=Color.FromArgb(155,43,34);go.ForeColor=Color.White;go.FlatStyle=FlatStyle.Flat;
        FormClosing+=(s,e)=>e.Cancel=running;
        go.Click+=async delegate{
            var src=source.Text.Trim();var dst=destination.Text.Trim();
            try{
                if(MessageBox.Show("¿Instalar "+VersionName+" en "+Root(dst)+"?",Text,MessageBoxButtons.YesNo)!=DialogResult.Yes)return;
                running=true;Enabled=false;bar.Value=0;
                info.Text=await Task.Run(()=>Install(src,dst,(v,t)=>BeginInvoke(new Action(()=>{bar.Value=v;info.Text=t;}))));
                bar.Value=100;
            }catch(Exception e){info.Text="Instalación incompleta.";MessageBox.Show(e.Message,Text);}
            finally{Enabled=true;running=false;}
        };
    }
    [STAThread]static int Main(string[] args){
        if(args.Length==3&&args[0]=="--install"){
            try{Console.WriteLine(Install(args[1],args[2],(v,t)=>{}));return 0;}
            catch(Exception ex){Console.Error.WriteLine(ex.Message);return 1;}
        }
        Application.EnableVisualStyles();Application.Run(new Setup());return 0;
    }
}
