// FR2 PC 2004: render during the native screen pass, before it closes.
// Coordinates below use the game's 640x480 reference grid. No separate
// scene, font file, window, GPU resource or graphic copied from the game.
#define WHITE82 0xffffffffu
#define YELLOW82 0xfffff987u
#define ICE82 0xffd8eaf2u
#include "popup90.h"
#ifndef MENU82_TEST
#ifndef BRIDGE_FONT94
#define BRIDGE_FONT94 0x410630
#define BRIDGE_MEASURE94 0x410c30
#define BRIDGE_DRAW94 0x410c90
#define BRIDGE_RECT94 0x4191d0
#endif
// Native font and graphics calls use the 32-bit Windows ABI. In
// particular, drawing the sender can overwrite the width constants
// still needed by the next row. Do not retain SIMD values across calls.
#define VOLATILE94 "xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7"
static void font82(DWORD id){
 __asm__ volatile("call *%1":"+a"(id):"r"(BRIDGE_FONT94):"edx","ecx","memory","cc",VOLATILE94);
}
static float extent82(const WCHAR *str){
 float v;
 __asm__ volatile("call *%2":"=t"(v),"+a"(str):"r"(BRIDGE_MEASURE94):"edx","ecx","memory","cc",VOLATILE94);
 return v*640.f;
}
static void draw82(const WCHAR *str,float x,float y,DWORD color){
 float pos[2]={x/640.f,y/480.f};
 U(0x54c150)=color;
 __asm__ volatile("push $0; push 4(%1); push (%1); call *%2; fstp %%st(0)"
   :"+a"(str):"r"(pos),"r"(BRIDGE_DRAW94):"ecx","edx","memory","cc",VOLATILE94);
}
static void rect89(int x,int y,int width,int height,DWORD color){
 DWORD surf=U(0x5297ac);
 int w=surf?*(WORD*)(surf+4):U(0x54dcfc),h=surf?*(WORD*)(surf+6):U(0x54dd00);
 int left=(x*w+320)/640,top=(y*h+240)/480,right=((x+width)*w+320)/640-1,bottom=((y+height)*h+240)/480-1;
 __asm__ volatile("push %4; call *%5":"+a"(left),"+d"(top),"+b"(right),"+c"(bottom):
                  "r"(color),"r"(BRIDGE_RECT94):"cc","memory",VOLATILE94);
}
static void strip82(int y,int height,DWORD color){rect89(0,y,640,height,color);}
static const WCHAR *model82(DWORD index){
 static const WCHAR *const imported[]={
 #include "models2582.inc"
 };
 if(index>=100&&index<124)return catalog97&&catalog97->node[index-100]?imported[index-100]:NULL;
 if(!index||index>=100)return NULL;
 DWORD node=lookup(CAR,index,0),table=U(0x52bd10);
 if(!node||!table)return NULL;
 // Same localized CARNAME id as the native car menu at 477F10.
 DWORD id=U(dataOf(node)+0x38);
 if(!id||id>2048)return NULL;
 return (const WCHAR*)U(table+4*id);
}
#endif
static void wide82(WCHAR *out,const char *s){
 if(!MultiByteToWideChar(CP_UTF8,0,s,-1,out,96))out[0]=0;
}
static void field82(int left,int right,int y,int align,int size,DWORD color,const WCHAR *s){
 if(!s||!*s)return;
 WCHAR buf[96];int len=0;
 while(len<94&&s[len]){buf[len]=s[len];len++;}
 buf[len]=0;
 font82(size);
 float w=extent82(buf);
 if(w>right-left&&size>1){size=1;font82(size);w=extent82(buf);}
 while(w>right-left&&len>3){
  --len;buf[len]=0;buf[len-1]=buf[len-2]=buf[len-3]='.';w=extent82(buf);
 }
 if(w<=0||w>right-left)return;
 float x=align<0?left:align>0?right-w:(left+right-w)*.5f;
 draw82(buf,x,y-(size==2?13:10),color);
}
static void label82(int l,int r,int y,int a,int font,DWORD c,const char *s){
 WCHAR buf[96];wide82(buf,s);field82(l,r,y,a,font,c,buf);
}
#include "driftPanel95.h"
// Use the game's localized confirmation title and both button captions.
// Short PC dialogs occupy 60% x 45% of the 640 x 480 reference surface.
static const WCHAR *caption89(DWORD id,const WCHAR *fallback){
#ifndef MENU82_TEST
 DWORD words=0x785990;
 const WCHAR *text=(const WCHAR*)U(words+4*id);
 if(text&&*text)return text;
#endif
 return fallback;
}
static void popup89(const Board81 *s){
 int ok=s->exitChoice==EXIT_OK89;
 rect89(0,0,640,480,0xc0000000u);
 rect89(128,132,384,216,0xfa929292u);
 rect89(128,149,384,30,0x64000000u);
 rect89(128,318,384,2,0xdf101010u);
 field82(138,502,164,0,2,YELLOW82,caption89(0x2a2,L"CONFIRM?"));
 WCHAR question[96];wide82(question,TXT(close89));
 font82(0);
 if(extent82(question)<=354)field82(140,500,240,0,0,WHITE82,question);
 else{
  // Preserve the whole question when the localized line is too wide.
  int cut=0,len=(int)wcslen(question);
  for(int i=1;i<len-1;i++)
   if(question[i]==L' '&&(!cut||abs(i-len/2)<abs(cut-len/2)))cut=i;
  if(cut){
   question[cut]=0;
   field82(136,504,229,0,0,WHITE82,question);
   field82(136,504,251,0,0,WHITE82,question+cut+1);
  }else field82(136,504,240,0,1,WHITE82,question);
 }
 field82(177,309,334,0,ok?2:1,ok?YELLOW82:WHITE82,caption89(0xf2,L"OK"));
 field82(313,481,334,0,ok?1:2,ok?WHITE82:YELLOW82,caption89(0xe3,L"CANCEL"));
}
#include "menu92.h"
static void paint82(const Board81 *s){
 unsigned n=s->humans<8?s->humans:8;
 char line[160];
 if(s->mode==2){
  // Same native bands, columns and typefaces as the room, without host actions.
  unsigned readyCount=0;
  for(unsigned j=0;j<n;j++)readyCount+=(s->picked>>j)&1;
  strip82(104,30,0x66000000);
  strip82(134,23,0x45000000);
  if(n)strip82(157,24*n,0x31000000);
  if(s->seat<n)strip82(157+24*s->seat,24,0x66000000);
  strip82(354,32,0x66000000);
  label82(43,385,119,-1,2,YELLOW82,TXT(cars81));
  snprintf(line,sizeof line,"%s    %u / %u",TXT(ready),readyCount,n);
  label82(397,597,119,1,2,WHITE82,line);
  label82(84,250,146,-1,1,ICE82,TXT(left81));
  if(s->host)label82(260,363,146,0,1,ICE82,TXT(status81));
  label82(382,597,146,1,1,ICE82,s->host?TXT(auto82):TXT(status81));
  for(unsigned j=0;j<n;j++){
   int y=169+j*24,done=(s->picked>>j)&1;
   DWORD c=j==s->seat?YELLOW82:WHITE82;
   snprintf(line,sizeof line,"%u",j+1);
   label82(42,72,y,0,1,c,line);
   label82(84,s->host?248:325,y,-1,1,c,s->name[j]);
   if(s->host){
    label82(254,365,y,0,1,done?WHITE82:YELLOW82,done?TXT(ready):TXT(pick82));
    const WCHAR *model=done?model82(s->model[j]):NULL;
    field82(374,597,y,1,1,c,model&&*model?model:L"-");
   }else{
    if(!j||s->seat==j)label82(329,410,y,0,1,YELLOW82,j?TXT(you81):TXT(host));
    label82(417,597,y,1,1,done?WHITE82:YELLOW82,done?TXT(ready):TXT(select81));
   }
  }
  if(!s->host&&preview81&&!confirmed)snprintf(line,sizeof line,"F8    %s",TXT(back221));
  else snprintf(line,sizeof line,"%s",readyCount<n?TXT(waiting):s->host?TXT(ready):TXT(wait82));
  label82(36,604,370,0,2,YELLOW82,line);
  return;
 }

 if(s->mode==5){label82(40,600,240,0,2,WHITE82,TXT(set82));return;}
 if(s->mode!=1){
  label82(32,608,223,0,2,YELLOW82,s->mode==3?TXT(out81):s->busy?TXT(inProgress):TXT(check));
  if(s->mode==3&&s->block)snprintf(line,sizeof line,"%s   %lu S",TXT(rejoin81),s->block);
  else snprintf(line,sizeof line,"%s",s->mode==3?TXT(back221):s->busy?TXT(nextRace):TXT(wait));
  label82(32,608,256,0,2,WHITE82,line);return;
 }
 // Ford title and help bars occupy the top and bottom fifths of the screen.
 // The transparent bands use the same native fill as UI_TYPE_BASIC.
 strip82(104,30,0x66000000);
 strip82(134,23,0x45000000);
 strip82(157,24*n,0x31000000);
 if(!s->chat.visible&&s->mark&&s->mark<n)strip82(157+24*s->mark,24,0x88000000);
 strip82(354,32,0x66000000);
 label82(43,304,119,-1,2,YELLOW82,TXT(room81));
 snprintf(line,sizeof line,"%lu / %lu    +    %d %s",s->count,s->cap,s->bots,s->bots==1?TXT(bot):TXT(bots));
 label82(310,597,119,1,2,WHITE82,line);
 if(s->chat.visible){
  drawChat92(s,n);
  if(s->chat.typing){
   snprintf(line,sizeof line,"%s   %s",TXT(ok81),TXT(send92));
   label82(38,305,370,-1,1,YELLOW82,line);
   snprintf(line,sizeof line,"ESC   %s",TXT(cancel92));
   label82(315,602,370,1,1,WHITE82,line);
   return;
  }
 }else{
 label82(84,304,146,-1,1,ICE82,TXT(left81));
 label82(382,597,146,1,1,ICE82,TXT(status81));
 for(unsigned j=0;j<n;j++){
  int y=169+j*24,focus=s->mark&&s->mark==j;
  DWORD c=focus?YELLOW82:WHITE82;
  snprintf(line,sizeof line,"%u",j+1);
  label82(42,72,y,0,1,c,line);
  label82(84,325,y,-1,focus?2:1,c,s->name[j]);
  if(!j||s->seat==j)label82(329,410,y,0,1,YELLOW82,j?TXT(you81):TXT(host));
  label82(420,597,y,1,1,c,TXT(joined81));
 }
 }
 if(!s->host){label82(36,604,370,0,2,YELLOW82,TXT(wait82));return;}
 if(s->confirm&&s->mark&&s->mark<n){
  snprintf(line,sizeof line,"%s %s ?    %s",TXT(kick81),s->name[s->mark],TXT(again81));
  label82(26,614,370,0,1,YELLOW82,line);return;
 }
 if(n>1){
  snprintf(line,sizeof line,"<  %s  >     %s  %s",TXT(left81),TXT(selectKey81),TXT(kick81));
  label82(32,389,370,-1,1,WHITE82,line);
 }
 label82(n>1?400:36,604,370,n>1?1:0,2,YELLOW82,s->can?TXT(next):TXT(need81));
}

#ifndef MENU82_TEST
// First-level controls only. Never detach children, change selection or
// edit a UI file. The native pass still draws the Ford logo, key icons,
// help strip, animated background and screen transitions.
typedef struct { DWORD data; BYTE visible; } Hidden82;
typedef struct { Hidden82 hidden[48]; unsigned count; DWORD title,ptr,id; WCHAR caption[96]; } Saved82;
static void replace82(Saved82 *t,const Board81 *s){
 static const WCHAR *const body[]={L"LANWINDOW",L"NETWINDOW",L"BUTTONSWINDOW",L"MODENAME",L"MODEDESC",L"DARKPANEL",L"SLIDINGWINDOW",L"PLAYERTEXT",L"COLOUR_ICON",L"COLOUR_TEXT"};
 unsigned pass=0;
 for(DWORD root=U(0x77be24);root&&pass++<24;root=U(root+0x18)){
  DWORD d=U(root+4);if(!d||!(*(BYTE*)(d+0xa4)&16))continue;
  unsigned item=0;
  for(DWORD el=U(d+0x98);el&&item++<128;){
   DWORD data=U(el+4),kind=U(el);if(!data||kind>=9)break;
   const WCHAR *name=(const WCHAR*)U(data+0xb8);
   if(name&&U(0x779b70+kind*4)==0x460580){
    if(!t->title&&!wcscmp(name,L"TITLE")&&U(0x77aeac+kind*4)==0x466ee0){
     t->title=data;t->ptr=U(data+0x138);t->id=U(data+0x13c);
     wide82(t->caption,TXT(network));
     U(data+0x138)=(DWORD)t->caption;U(data+0x13c)=0;
    }
    for(unsigned n=0;n<sizeof body/sizeof body[0];n++){
     if(wcscmp(name,body[n]))continue;
     BYTE *flags=(BYTE*)(data+0xa4);
     if((*flags&16)&&t->count<48){
      t->hidden[t->count++]=(Hidden82){data,*flags&16};*flags&=~16;
     }
     break;
    }
   }
   el=U(data+0x9c);
  }
 }
}
static void restore82(const Saved82 *t){
 for(unsigned n=0;n<t->count;n++)*(BYTE*)(t->hidden[n].data+0xa4)|=t->hidden[n].visible;
 if(t->title){U(t->title+0x138)=t->ptr;U(t->title+0x13c)=t->id;}
}
__attribute__((used,noinline,force_align_arg_pointer)) static void __cdecl menu82(void){
 Board81 s;Saved82 saved={0};
 int active82=snapshot81(&s)&&U(0x528f24)&&U(0x528f20)>=3&&U(0x529188);
 int native90=sync90(active82?s.exitChoice:0);
 if(active82)replace82(&saved,&s);
 __asm__ volatile("call *%0"::"r"(0x465650):"eax","ecx","edx","memory","cc",VOLATILE94);
 if(!active82){results95();return;}
 restore82(&saved);
 if(native90)return;
 DWORD font=U(0x528f30),data=U(0x528f28),color=U(0x54c150),style=U(0x54c14c);
 paint82(&s);
 if(s.exitChoice)popup89(&s);
 U(0x528f30)=font;U(0x528f28)=data;U(0x54c150)=color;U(0x54c14c)=style;
}
__attribute__((naked)) static void dispatch82(void){
 __asm__ volatile("pushfl; pushal; cld; call _menu82; popal; popfl; ret");
}
static void installPanel81(void){
 if(panelInstalled81||GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe"))return;
 BYTE *p=(BYTE*)0x457c59;
 if(memcmp(p,"\xe8\xf2\xd9\x00\x00\xe8",6))return;
 DWORD old,tmp,offset=(DWORD)&dispatch82-(DWORD)(p+5);
 if(!VirtualProtect(p,5,PAGE_EXECUTE_READWRITE,&old))return;
 memcpy(p+1,&offset,4);VirtualProtect(p,5,old,&tmp);
 FlushInstructionCache(GetCurrentProcess(),p,5);keys90=(volatile DWORD*)0x541070;panelInstalled81=1;
}
#else
static void installPanel81(void){}
#endif

