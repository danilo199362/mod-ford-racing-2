using System;
using System.IO;
using System.IO.Compression;
using System.Collections.Generic;
using System.Linq;
using System.Security.Cryptography;
using System.Diagnostics;
using System.Windows.Forms;
using System.Drawing;

[assembly: System.Reflection.AssemblyFileVersion("26.02.0.0")]
class Installer : Form {
 const string Clean="DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768";
 const string Title="Ford Racing 2   /   DLL Patch 26.02 (Public)";
 static string Hash(byte[] bytes){
  using(var sha=SHA256.Create())return BitConverter.ToString(sha.ComputeHash(bytes)).Replace("-","");
 }
 static void Check(bool ok,string msg){if(!ok)throw new IOException(msg);}
 static Dictionary<string,byte[]> Package(string dir){
  var files=new Dictionary<string,byte[]>();
  using(var z=new ZipArchive(typeof(Installer).Assembly.GetManifestResourceStream("files"))){
   foreach(var e in z.Entries)using(var data=new MemoryStream())using(var stream=e.Open()){
    stream.CopyTo(data);
    string key=e.FullName.Replace('/','\\');
    files.Add(key,data.ToArray());
   }
  }
  foreach(string key in new[]{"LAN10","NET19","R18H"})files.Add(@"UI\"+key+".UI",MenuBuilder.Make(dir,key));
  return files;
 }
 static void Put(string file,byte[] data){
  Directory.CreateDirectory(Path.GetDirectoryName(file));
  using(var f=new FileStream(file,FileMode.CreateNew,FileAccess.Write)){
   try{f.Write(data,0,data.Length);f.Flush(true);}catch{f.Close();File.Delete(file);throw;}
  }
 }
 const string Music=@"plugins\FR2WMA.asi",Plugin=@"plugins\FR2Mod21.asi";
 static bool Matches(string path,byte[] expected){
  return File.Exists(path)&&(File.GetAttributes(path)&FileAttributes.ReparsePoint)==0&&Hash(File.ReadAllBytes(path))==Hash(expected);
 }
 // Preserve the user's line endings, encoding, comments and other sections.
 static byte[] LanConfig(byte[] original){
  var enc=System.Text.Encoding.GetEncoding(28591);
  int offset=0;
  if(original.Length>=2&&original[0]==255&&original[1]==254){
   enc=new System.Text.UnicodeEncoding(false,false,true);offset=2;
  }else if(original.Length>=3&&original[0]==239&&original[1]==187&&original[2]==191)offset=3;
  string text=enc.GetString(original,offset,original.Length-offset);
  bool patch=false;
  var result=new System.Text.StringBuilder();
  foreach(System.Text.RegularExpressions.Match m in System.Text.RegularExpressions.Regex.Matches(text,@"[^\r\n]*(?:\r\n|\r|\n|$)")){
   string line=m.Value.Trim();
   if(line.StartsWith("["))patch=line.Equals("[Patch]",StringComparison.OrdinalIgnoreCase);
   if(patch){
    int i=line.IndexOf('=');
    string key=i<0?"":line.Substring(0,i).Trim();
    if(key.Equals("Internet",StringComparison.OrdinalIgnoreCase)||key.Equals("LongInvite",StringComparison.OrdinalIgnoreCase)||
       line=="; Invito di 13 caratteri. Usare 1 su entrambi i PC per 26 caratteri.")continue;
   }
   result.Append(m.Value);
  }
  return original.Take(offset).Concat(enc.GetBytes(result.ToString())).ToArray();
 }

 static readonly HashSet<string> EngineReleases = new HashSet<string>{
  "53102D0A2D0CD79398E9F5A7D0B7135571D7B457EBAD9C704C94A2491F1C943A",
  "D50CFD5D5A6484D195A051E5739F69A3118DC0389CBA63347158C09330554B85",
  "60265BD7A764131EDA1B98BD05770E31F185E3A10D7ECF1931A0E79590B8532F",
  "DFCF77220B0692123C027506FDB37828208C8EBB8D0A45945594DD4ACDD8661E",
  "9C011CCA9E47A26480EAFE2F0A9C12BB40EE5503EAF6BE3CA366AA36C51264BD",
 "DCBCB1A69ACDA1392E5A6B2DD2250832D0300CE7B5E331E6D15DD85E529C9619",
 "179C6B0FBA44734F8322D617D6A09757B409F89547B749D43BE218E44B4D4962",
  "0770C2D438C13D2C3EF2D57880D2A2242FDC086AAA2D2E5C6B13EF9DF877BDBC",
  "0E4EC6FB770C8DC5C7CFF8FF18DA7FDA224930181DA077C4C99D6662B56D7936",
  "11687A66A57BC1BFC8BBDAF52FFA09C7B5E8496BFFF0716835219C75E3938220",
  "135A2A56A8E2D8C67E4562809CA9FB5F9B05F128CFB8184790CB4D1D25D9EC3E",
  "4B6E09B03D0F18751631747893CD4A68AB8E188ED16D1EB21F9D3E466A180345",
  "5CE62023CFEDD72B1EBE09F34D0BFAF6CB8B5747821A345490D997769940804B",
  "6FE633E3D8653F79949FBE577DD4F9947BB81DDFE1B950FE4C79274810D6C5A8",
  "7D75C083D3EBB4CB9CB70C7C5429FEAC1C7A4E151320BC4995A35795E59685A3",
  "93F69235E9968E59988AE09E8854E39B89134EE6D4AC51665842C3E761864531",
  "9665BB2B59FC9F9EACC9260211B921ACADFB1EFDC5D568155C47484CC4046BF5",
  "CD65B0EF199BA4CDDF615EF861445BFB064D63A83704F3A205D81A040D7CDA5C",
  "D89F3100993F9A95951FD0A203EC619E53D1D309B86EF8026A7598492D7735BE",
  "E5FAD1A85BAE343CBD8CF99159B045491CDB5B4F76080224BC2EFBB0075AD150",
  "E7BC781CB26035550CF338AFFE34263002E191A8E5D2C2D05479230AAE78A0C8"
 };
 static bool KnownEngine(string dir, Dictionary<string,byte[]> files){
  const string key=@"FR2Mod\FR2Race21.dll";
  string path=Path.Combine(dir,key);
  if(!File.Exists(path)||(File.GetAttributes(path)&FileAttributes.ReparsePoint)!=0)return false;
  string hash=Hash(File.ReadAllBytes(path));
  return hash==Hash(files[key])||hash=="3B9E95117584DF8E5A3C7397A68618E08D2DB0B7E68C2F72523610DD9597106D"||EngineReleases.Contains(hash);
 }
 static string Upgrade(string dir,Dictionary<string,byte[]> files){
  const string Race=@"FR2Mod\FR2Race21.dll";
  const string Prev23="A02EAC21CC3EC7BEC8C1AE028F755435E7E90E219BACCDF218C2E348467BC0E5";
  const string Prev228="3FF71ED1060A77B391679FB949E952929F9723E8C10CC50EEFD76DE95AA9FE25";
  const string Prev227="8C3062533CC8ECCEB3591915EDFA046D1B37CCEB01E385DA9DA37BBCD7942746";
  const string Prev226="FEA59059605F7A4CE0A3F4A80C6A63F9A035AC09FEFBD1CF065A69D662B84117";
  const string Prev225="D676E5AED0464EBB05E4B80C6FDF12FE2BDBEBC6F2C167BD489DC564F27E88FE";
  const string Prev224="1F9A98E1449617373F0F058F8933B37D902F8AA0071CB995CB2B67BAAC8B8173";
  const string Prev223="071BC1EA462FF392100A75A0C91EC91F50190E0A664712499F0438DCE7593DD3";
  const string Prev222="1373B40B1235292ED987F4F139A00984D65142617A5DB1EECF31971E8101879D";
  const string Prev221="576F18926C2262B4F102A4213AC8BA76A82CD74A54EFC94C3E61743D412FB403";
  const string Prev="9399F0F372895B3D2F3E3BE3A50BF2B0BEF536BFB3AC379D24674A67FA5374AE";
  string backup=Path.Combine(dir,"FR2-Backup-Expansion");
  bool expanded=Directory.Exists(backup)||File.Exists(Path.Combine(dir,"Expansion.ini"));
  bool knownEngine=KnownEngine(dir,files);
  if(expanded){
   Check(File.Exists(Path.Combine(backup,"manifest.txt"))&&File.Exists(Path.Combine(dir,"Expansion.ini"))&&
     (Matches(Path.Combine(dir,Plugin),files[Plugin])||(File.Exists(Path.Combine(dir,Plugin))&&Hash(File.ReadAllBytes(Path.Combine(dir,Plugin)))=="E0942E503AFF3591BF8A51C3C4E8E30ECBD3640FED8395F0BA6890523ACF0AAA"))&&Matches(Path.Combine(dir,@"plugins\FR2Lan25.asi"),files[@"plugins\FR2Lan25.asi"])&&
     knownEngine&&File.Exists(Path.Combine(dir,@"FR2Mod\FR2X82.dll")),
     "Could not verify the installed expansion or its base patch. Check the game folder and patch edition.");
  }
  var prior=new Dictionary<string,string>{{Plugin,"2141A4B021F63D4DDC2E4EDFD6269CFA054F521BA296CDF136E2ED72B3B341D9"},{Race,"667972B0AFE4A71F43D268F685BD10E16A7F389D6C665A7BBDC72E6143D27862"}};
  var old=new Dictionary<string,byte[]>();
  foreach(var item in files){
   string key=item.Key,path=Path.Combine(dir,key);
   if((knownEngine||key==@"plugins\FR2Lan25.asi"||key==@"plugins\FR2Stock253.asi"||key==@"plugins\FR2Draft254.asi")&&!File.Exists(path)){
    Check(!Directory.Exists(path),"Path already in use: "+key);
    old.Add(key,null);continue;
   }
   Check(File.Exists(path)&&(File.GetAttributes(path)&FileAttributes.ReparsePoint)==0,"File missing or linked: "+key);
   if(Matches(path,item.Value))continue;
   if(key==@"FR2Mod\Config.ini"){
    byte[] original=File.ReadAllBytes(path);
    byte[] clean=LanConfig(original);
    if(!original.SequenceEqual(clean))old.Add(key,original);
    continue;
   }
   byte[] data=File.ReadAllBytes(path);
   bool stock25=!expanded&&((key==Plugin&&Hash(data)=="0C71B9F31BA5D4E0B42AAF206CD474007ED9DBAC93DF7AE7B2743AC6F584D0C9")||
     (key==@"plugins\FR2Lan25.asi"&&Hash(data)=="9C457605A9CB3AF123D61AEF996C092B9F2F1DAF86B1E11499D55FD650460421"));
   Check((key==Plugin&&Hash(data)=="E0942E503AFF3591BF8A51C3C4E8E30ECBD3640FED8395F0BA6890523ACF0AAA")||(key==Race&&Hash(data)=="3B9E95117584DF8E5A3C7397A68618E08D2DB0B7E68C2F72523610DD9597106D")||(key==Race&&Hash(data)=="DCBCB1A69ACDA1392E5A6B2DD2250832D0300CE7B5E331E6D15DD85E529C9619")||(key==Race&&Hash(data)=="179C6B0FBA44734F8322D617D6A09757B409F89547B749D43BE218E44B4D4962")||(!expanded&&((key==Race&&Hash(data)=="530199CB801157F7C756DC120686B01B33A8049B939D8A518653BED00D95A3F0")||(key==Plugin&&Hash(data)=="986FE244BEB268C31DFC1D3814C9F232A1AC803931FFBAF98203FCF3B36D93F8")))||(key==Race&&Hash(data)=="9C011CCA9E47A26480EAFE2F0A9C12BB40EE5503EAF6BE3CA366AA36C51264BD")||(key==Race&&Hash(data)=="DFCF77220B0692123C027506FDB37828208C8EBB8D0A45945594DD4ACDD8661E")||(key==Race&&Hash(data)=="60265BD7A764131EDA1B98BD05770E31F185E3A10D7ECF1931A0E79590B8532F")||(key==Race&&Hash(data)=="D50CFD5D5A6484D195A051E5739F69A3118DC0389CBA63347158C09330554B85")||(key==Race&&Hash(data)=="53102D0A2D0CD79398E9F5A7D0B7135571D7B457EBAD9C704C94A2491F1C943A")||stock25||(key==Race&&knownEngine)||(key==Race&&Hash(data)=="D89F3100993F9A95951FD0A203EC619E53D1D309B86EF8026A7598492D7735BE")||(key==Race&&Hash(data)=="E7BC781CB26035550CF338AFFE34263002E191A8E5D2C2D05479230AAE78A0C8")||(key==Race&&Hash(data)=="7D75C083D3EBB4CB9CB70C7C5429FEAC1C7A4E151320BC4995A35795E59685A3")||(key==Race&&Hash(data)=="CD65B0EF199BA4CDDF615EF861445BFB064D63A83704F3A205D81A040D7CDA5C")||(key==Race&&Hash(data)=="6FE633E3D8653F79949FBE577DD4F9947BB81DDFE1B950FE4C79274810D6C5A8")||(key==Race&&Hash(data)=="0E4EC6FB770C8DC5C7CFF8FF18DA7FDA224930181DA077C4C99D6662B56D7936")||(key==@"plugins\FR2Stock253.asi"&&Hash(data)=="E58F835458C60C1A279FB5A48DC56EE0B0B68EB8160BB1E96E0E5F6A534147AC")||(key==Race&&Hash(data)=="135A2A56A8E2D8C67E4562809CA9FB5F9B05F128CFB8184790CB4D1D25D9EC3E")||(key==Race&&Hash(data)=="5CE62023CFEDD72B1EBE09F34D0BFAF6CB8B5747821A345490D997769940804B")||(key==Race&&Hash(data)=="E5FAD1A85BAE343CBD8CF99159B045491CDB5B4F76080224BC2EFBB0075AD150")||(key==Race&&Hash(data)=="4B6E09B03D0F18751631747893CD4A68AB8E188ED16D1EB21F9D3E466A180345")||(key==Race&&Hash(data)=="93F69235E9968E59988AE09E8854E39B89134EE6D4AC51665842C3E761864531")||(key==Race&&Hash(data)=="11687A66A57BC1BFC8BBDAF52FFA09C7B5E8496BFFF0716835219C75E3938220")||(key==Race&&Hash(data)=="0770C2D438C13D2C3EF2D57880D2A2242FDC086AAA2D2E5C6B13EF9DF877BDBC")||(key==@"plugins\FR2Draft254.asi"&&Hash(data)=="00D6744F8422DD04CC7113514D2B966D728A98E5FDB5FBF582A6333B7C417A66")||(key==@"plugins\FR2Draft254.asi"&&Hash(data)=="01B0091A9D3C31D6E731F09BE20AD6A3059B30ABA45E777C9D80A4741A4BE5AB")||(key==@"plugins\FR2Draft254.asi"&&Hash(data)=="2EF918D46B956A0280B89652F22955B958246A77CA513129A6F730C5FA7DFFFD")||(key==@"plugins\FR2Draft254.asi"&&Hash(data)=="FB865E7A8C895B3424A6CE7CB2E390C0637DFE067946D50B276225B69A74835D")||(key==Race&&(Hash(data)==Prev||Hash(data)==Prev221||Hash(data)==Prev222||Hash(data)==Prev223||Hash(data)==Prev224||Hash(data)==Prev225||Hash(data)==Prev226||Hash(data)==Prev227||Hash(data)==Prev228||Hash(data)==Prev23))||(!expanded&&prior.ContainsKey(key)&&Hash(data)==prior[key]),"Use the same patch edition to update. Unrecognized file: "+key);
   old.Add(key,data);
  }
  if(old.Count==0)return "Patch 26.02 is already installed.";
  var done=new Stack<string>();
  try{
   foreach(string key in old.Keys.OrderBy(k=>k==Plugin?1:0)){
    string path=Path.Combine(dir,key);
    if(old[key]==null){
     Put(path,files[key]);done.Push(key);
     Check(Matches(path,files[key]),"Verification failed: "+key);continue;
    }
    Check(Matches(path,old[key]),"File changed during setup: "+key);
    File.Delete(path);done.Push(key);
    var bytes=key==@"FR2Mod\Config.ini"?LanConfig(old[key]):files[key];
    Put(path,bytes);Check(Matches(path,bytes),"Verification failed: "+key);
   }
  }catch{
   foreach(string key in done){
    string path=Path.Combine(dir,key);
    if(File.Exists(path))File.Delete(path);
    if(old[key]!=null)Put(path,old[key]);
   }
   throw;
  }
  return "Patch 26.02 installed. Your settings and profiles have been preserved.";
 }
 static string Run(string dir,bool remove){
  dir=Path.GetFullPath(dir.Trim().Trim('"'));
  var exe=Path.Combine(dir,"fr2.exe");
  Check(File.Exists(exe),"Select the folder containing fr2.exe.");
  Check(Process.GetProcessesByName("fr2").Length==0,"Close Ford Racing 2 before continuing.");
  using(var guard=File.Open(exe,FileMode.Open,FileAccess.Read,FileShare.Read)){
   Check(Hash(File.ReadAllBytes(exe))==Clean,"The original 2004 PC version of fr2.exe is required. Select the game folder containing the original executable.");
   foreach(string component in new[]{"UI","plugins","FR2Mod"}){
    string sub=Path.Combine(dir,component);
    Check(!Directory.Exists(sub)||(File.GetAttributes(sub)&FileAttributes.ReparsePoint)==0,"Linked folders are not supported: "+sub);
   }
   var files=Package(dir);
   Check(files.ContainsKey(Music)&&files.ContainsKey(@"plugins\FR2Stock253.asi")&&files.ContainsKey(@"plugins\FR2Draft254.asi"),"The audio package is incomplete.");
   if(!remove&&(File.Exists(Path.Combine(dir,Plugin))||KnownEngine(dir,files)))return Upgrade(dir,files);
   if(remove)Check(!Directory.Exists(Path.Combine(dir,"FR2-Backup-Expansion"))&&!File.Exists(Path.Combine(dir,"Expansion.ini")),"Uninstall the expansion first using its installer.");
   if(!remove){
    string previous=Path.Combine(dir,"FR2Mod");
    if(Directory.Exists(previous)){
     Check((File.GetAttributes(previous)&FileAttributes.ReparsePoint)==0,"FR2Mod is a link. Select a game folder without linked folders.");
     foreach(string entry in Directory.EnumerateFileSystemEntries(previous))
      Check(((new[]{"Startup.log","LAN.log","Expansion-score.txt"}.Contains(Path.GetFileName(entry))&&File.Exists(entry))
          ||(Path.GetFileName(entry)=="Telemetry"&&Directory.Exists(entry)))
          &&(File.GetAttributes(entry)&FileAttributes.ReparsePoint)==0,"FR2Mod contains other files. Use a clean copy of the game.");
    }
    foreach(string folder in new[]{"plugins","scripts","update","modloader"})
     Check(!Directory.Exists(Path.Combine(dir,folder)),"Folder already exists: "+folder+". Use a clean copy of the game.");
    foreach(string glob in new[]{"*.asi","dsound.ini","global.ini","dinput8.dll","winmm.dll","version.dll","Expansion.ini"})
     Check(Directory.GetFiles(dir,glob).Length==0,"Possible conflict: "+glob);
   }
   foreach(string key in files.Keys){
    string path=Path.Combine(dir,key);
    if(!remove)Check(!File.Exists(path)&&!Directory.Exists(path),"Setup cannot overwrite the existing file or folder: "+key);
    else if(File.Exists(path)&&key!=@"FR2Mod\Config.ini")
     Check(Hash(File.ReadAllBytes(path))==Hash(files[key]),"Uninstall canceled because this file has changed: "+key);
   }
   bool done=false;
   var operations=new Stack<Action>();
   string saved="";
   try{
    if(remove){
     Check(File.Exists(Path.Combine(dir,@"plugins\FR2Mod21.asi"))||File.Exists(Path.Combine(dir,@"FR2Mod\FR2Race21.dll")),"Patch 26.02 was not found.");
     var ini=Path.Combine(dir,@"FR2Mod\Config.ini");
     if(File.Exists(ini)&&Hash(File.ReadAllBytes(ini))!=Hash(files[@"FR2Mod\Config.ini"])){
      saved=Path.Combine(dir,"FR2-config-"+DateTime.Now.ToString("yyyyMMdd-HHmmss")+".ini");
      File.Copy(ini,saved);
     }
    }
    foreach(string key in files.Keys.OrderBy(k=>k=="dsound.dll"?(remove?-1:1):0)){
     string path=Path.Combine(dir,key);
     if(remove){
      if(!File.Exists(path))continue;
      byte[] old=File.ReadAllBytes(path);
      File.Delete(path);operations.Push(()=>Put(path,old));
     }else{
      Put(path,files[key]);operations.Push(()=>File.Delete(path));
      Check(Hash(File.ReadAllBytes(path))==Hash(files[key]),"File verification failed: "+key);
     }
    }
    Check(Hash(File.ReadAllBytes(exe))==Clean,"Final verification of fr2.exe failed.");
    done=true;
   }catch{
    foreach(Action undo in operations)undo();
    throw;
   }finally{
    if(remove||!done)
     foreach(string folder in new[]{"FR2Mod","plugins"}){
      var path=Path.Combine(dir,folder);
      try{if(Directory.Exists(path)&&!Directory.EnumerateFileSystemEntries(path).Any())Directory.Delete(path);}catch(IOException){}
     }
   }
   return (remove?"Patch uninstalled.":"Installation verified. Run fr2.exe as usual.\nSettings are in FR2Mod\\Config.ini.")+
    "\nThe SHA-256 hash of fr2.exe is unchanged."+(saved==""?"":"\nSettings saved to "+saved);
  }
 }
 TextBox folder=new TextBox();
 Button install=new Button(),uninstall=new Button();
 void ActionButton(bool remove){
  try{
   Enabled=false;UseWaitCursor=true;
   string msg=Run(folder.Text,remove);
   MessageBox.Show(msg,Title,MessageBoxButtons.OK,MessageBoxIcon.Information);
  }catch(Exception e){MessageBox.Show(e is UnauthorizedAccessException?"Access denied. Choose a writable folder or run the installer as administrator.":e.Message,Title,MessageBoxButtons.OK,MessageBoxIcon.Warning);}
  finally{Enabled=true;UseWaitCursor=false;}
 }
 Installer(){
  Text=Title;Font=new Font("Segoe UI",10);ClientSize=new Size(604,275);
  FormBorderStyle=FormBorderStyle.FixedDialog;MaximizeBox=false;StartPosition=FormStartPosition.CenterScreen;
  var title=new Label{Text="FORD RACING 2    /    DLL PATCH 26.02",Font=new Font(Font.FontFamily,15,FontStyle.Bold),ForeColor=Color.White,BackColor=Color.FromArgb(22,51,86),TextAlign=ContentAlignment.MiddleLeft,Padding=new Padding(16,0,0,0)};
  title.SetBounds(0,0,604,58);
  var hint=new Label{Text="Public patch for the 2004 PC game.\nLAN lobby chat. Press T to type.\nYou can update the same edition without uninstalling the previous patch."};
  hint.SetBounds(20,73,570,48);
  hint.MaximumSize=new Size(570,0);
  hint.AutoSize=true;
  folder.Text=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ProgramFilesX86),@"Empire Interactive\Ford Racing 2");
  folder.SetBounds(20,129,462,29);
  var browse=new Button{Text="Browse..."};browse.SetBounds(490,126,94,32);
  browse.Click+=delegate{using(var dlg=new OpenFileDialog{Title="Select fr2.exe in your Ford Racing 2 folder",Filter="Ford Racing 2|fr2.exe",FileName="fr2.exe"})if(dlg.ShowDialog()==DialogResult.OK)folder.Text=Path.GetDirectoryName(dlg.FileName);};
  var info=new Label{Text="Close the game. Installing in Program Files may require administrator rights."};info.SetBounds(20,171,570,29);
  var config=new Button{Text="Open Config.ini folder"};config.SetBounds(20,215,200,40);
  config.Click+=delegate{
   try{
    string sub=Path.GetFullPath(Path.Combine(folder.Text,@"FR2Mod"));
    if(File.Exists(Path.Combine(sub,"Config.ini")))Process.Start("explorer.exe","\""+sub+"\"");
    else MessageBox.Show("Setup creates Config.ini when you install the patch.",Title);
   }catch(Exception e){MessageBox.Show(e.Message,Title);}
  };
  Controls.Add(config);
  install.Text="Install / Update";install.SetBounds(437,215,147,40);install.BackColor=Color.Gold;
  uninstall.Text="Uninstall";uninstall.SetBounds(296,215,134,40);
  install.Click+=delegate{ActionButton(false);};uninstall.Click+=delegate{ActionButton(true);};
  Controls.AddRange(new Control[]{title,hint,folder,browse,info,install,uninstall});
  // Reserve room for all wrapped lines at the current Windows font size.
  EventHandler fitHint=delegate{
   int offset=hint.Bottom+10-browse.Top;
   if(offset<=0)return;
   SuspendLayout();
   ClientSize=new Size(ClientSize.Width,ClientSize.Height+offset);
   foreach(Control c in new Control[]{folder,browse,info,config,install,uninstall})c.Top+=offset;
   ResumeLayout();
  };
  hint.SizeChanged+=fitHint;
  fitHint(hint,EventArgs.Empty);
 }
 [STAThread] static int Main(string[] args){
  if(args.Length==2&&(args[0]=="--install"||args[0]=="--remove")){
   try{Run(args[1],args[0]=="--remove");return 0;}catch(Exception e){Console.Error.WriteLine(e.Message);return 1;}
  }
  Application.EnableVisualStyles();Application.Run(new Installer());return 0;
 }
}


