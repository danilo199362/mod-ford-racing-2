using System;
using System.IO;
using System.Text;
using System.Security.Cryptography;

// Generate UI rows from the local FR2 templates. No UI files are embedded.
internal static class MenuBuilder {
 static string Hash(byte[] data){
  using(var h=SHA256.Create())return BitConverter.ToString(h.ComputeHash(data)).Replace("-","");
 }
 static string Network(string game,bool lan){
  string type=":TYPE UI_TYPE_BUTTON",prefix=lan?"LAN":"NET";
  int a=game.IndexOf(type,StringComparison.Ordinal);
  int b=game.IndexOf(type,a+1,StringComparison.Ordinal);
  string button=game.Substring(a,b-a);
  var output=new StringBuilder(game.Substring(0,a)
      .Replace("GAMEF.UI",lan?"LAN10.UI":"NET19.UI").Replace("MOVINGWINDOW",prefix+"WINDOW"));
  string[] ys=lan?new[]{"0.202000","0.329000","0.445000"}:new[]{"0.269000","0.385000","0.501000"};
  for(int i=0;i<3;i++){
   string row=button.Replace("BUTTON1",prefix+(lan?i:i+1)).Replace("0.320833",ys[i])
       .Replace(":TEXT TXT_MENU_BUTTON_QUICKRACE","//:TEXT 0");
   if(lan&&i==0)row=row.Replace("UI_TYPE_BUTTON","UI_TYPE_TEXT").Replace(":DRAWABLE 0",":DRAWABLE 1")
      .Replace(":FONT 3",":FONT 2").Replace(":CLEAR 0",":CLEAR 1");
   output.Append(row);
  }
  output.Append(":E}*****<<<\n:E}*****<<<\n");
  int count=lan?2:3;
  for(int i=1;i<=count;i++)
   output.AppendFormat(":CONNECTION \"{0}{1}\" \"{0}{2}\" \"{0}{3}\" \"none\" \"none\"\n",prefix,i,i==1?count:i-1,i%count+1);
  return output.ToString();
 }
 static string Direction(string ui){
  string marker="\t:TYPE UI_TYPE_BUTTON";
  int i=ui.LastIndexOf(marker,ui.IndexOf(":OBJECT_ID DIFF\n",StringComparison.Ordinal),StringComparison.Ordinal);
  int j=ui.LastIndexOf(marker,StringComparison.Ordinal);
  string row=ui.Substring(i,j-i).Replace(":TEXT TXT_RACE_OPTIONS_DIFFICULTY","//:TEXT 0")
    .Replace("DIFF","DIR18").Replace("0.520000","0.605000").Replace("0.536250","0.621250");
  return (ui.Substring(0,j)+row+ui.Substring(j).Replace("0.650000","0.710000"))
   .Replace(@"UI\ROPT.UI",@"UI\R18H.UI").Replace("0.220000 0.100000","0.390000 0.100000")
   .Replace("\"DIFF\" \"FIELD\" \"RACE\"","\"DIFF\" \"FIELD\" \"DIR18\"")
   .Replace(":CONNECTION \"RACE\" \"DIFF\"",":CONNECTION \"DIR18\" \"DIFF\" \"RACE\" \"none\" \"none\"\n:CONNECTION \"RACE\" \"DIR18\"");
 }
 internal static byte[] Make(string dir,string key){
  bool race=key=="R18H",lan=key=="LAN10";
  if(!race&&!lan&&key!="NET19")throw new ArgumentException(key);
  string src=Path.Combine(dir,"UI",race?"ROPT.UI":"GAMEF.UI");
  byte[] input=File.ReadAllBytes(src);
  if(Hash(input)!=(race?"6B7788BA6725B281A567CDF35BBB45DAF087595B07E44CC67E24BC63691EF18A":"0F8AC528EDE15F5ECF9B0A80DFCD098BDCD58B38A6ECA2857E948838BEABB394"))throw new IOException("Incompatible original menu file: "+src);
  string ui=Encoding.ASCII.GetString(input).Replace("\r\n","\n");
  var data=Encoding.ASCII.GetBytes((race?Direction(ui):Network(ui,lan)).Replace("\n","\r\n"));
  if(Hash(data)!=(race?"7007DDCD831C240379BAE1120BD883E5B73294192E50E33C7A951802FFC36952":lan?"9173CA992EA7CC53BE85AF80AA2910D00A5AA3FB9E21AEAD639718C526ACB1ED":"03E9128179925606A9FDF03CD381AE6217A3924C32BBF5C9BA424EB82C3597F1"))throw new IOException("Menu verification failed: "+key);
  return data;
 }
#if MENU_TOOL
 static void Main(string[] args){
  foreach(string key in new[]{"LAN10","NET19","R18H"})
   File.WriteAllBytes(Path.Combine(args[1],key+".UI"),Make(args[0],key));
 }
#endif
}
