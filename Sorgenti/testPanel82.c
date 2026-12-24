// Check layouts without requiring a GPU or a local copy of the game.
#define MENU82_TEST
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
static int size82,mode82,calls82,lanes82,models82;
static void require82(int ok){if(!ok)abort();}
static void font82(DWORD id){size82=id;}
static float extent82(const WCHAR *w){return wcslen(w)*(size82==2?14.f:11.f);}
static int rectangles89,buttons89,choice89;
static void rect89(int x,int y,int w,int h,DWORD c){
 require82(x>=0&&y>=0&&x+w<=640&&y+h<=480&&w>0&&h>0);
 if(choice89&&!rectangles89)require82(w==640&&h==480);
 rectangles89++;
}
static void strip82(int y,int h,DWORD c){
 require82((mode82==1||mode82==2)&&h>0&&y>=100&&y+h<=388&&(c>>24)<255);lanes82++;
}
static void draw82(const WCHAR *w,float x,float y,DWORD c){
 require82(*w&&x>=0&&x+extent82(w)<=641&&y>95&&y<382);
 if(y>=320&&choice89){
  int selected=(x<310)==(choice89==2);
  require82(c==(selected?0xfffff987u:0xffffffffu));
  require82(size82==(selected?2:1));buttons89++;
 }
 if(mode82==5)require82(c==0xffffffffu);
 calls82++;
}
static const WCHAR *model82(DWORD model){require82(model>0&&model<=124);models82++;return L"2005 AIR FORCE RESERVE FORD FOCUS";}
static int opened90,closed90,tones90,focus90;
static DWORD open90(void){opened90++;focus90=1;return 77;}
static int attached90(void){return opened90!=closed90;}
static void dismiss90(void){closed90++;}
static void move90(int target,int sound){
 if(sound)require82(target!=focus90);
 focus90=target;tones90+=sound;
}
#include "race/race17.c"
static BYTE addon[0xa000];
int main(void){
 Bind21((DWORD)addon);require82(YELLOW82==0xfffff987u);
 volatile DWORD keys[256]={0};keys90=keys;
 for(int repetition=0;repetition<32;repetition++){
  exit89=0;tones90=0;
  require82(exitKey89(1)==1&&sync90(exit89)&&focus90==EXIT_CANCEL89);
  int arrows[]={0xcb,0xcb,0xc8,0xcd,0xd0,0xcd,0xcb,0xcd};
  int tones[]={1,1,1,2,2,2,3,4};
  for(int n=0;n<8;n++){
   int key=arrows[n];keys[key]=1;keys[0x1e]=1;
   require82(exitKey89(key)==1);consume90(key);
   require82(!keys[key]&&keys[0x1e]==1);
   for(int frame=0;frame<240;frame++)require82(sync90(exit89));
   require82(tones90==tones[n]&&focus90==exit89);
  }
  require82(exitKey89(28)==1&&!sync90(exit89)&&closed90==opened90);
 }
 keys90=NULL;
 puts("OK 25.94 native popup state, 61440 frames, 128 selection cues, held keys, dismissal");
 for(unsigned lang=0;lang<9;lang++)for(int role=0;role<2;role++)for(int n=1;n<=8;n++){
  addon[0x1ff0]=lang<6?lang:0;addon[0x1ff4]=lang<6?0:lang;
  choice89=0;mode82=1;
  Board81 b={0};b.host=role;b.mode=1;b.cap=8;b.can=1;b.count=b.humans=n;
  b.seat=role?0:n-1;b.chat.visible=1;b.chat.count=9;
  for(unsigned j=0;j<8;j++)strcpy(b.name[j],"WWWWWWWWWWWWWWW");
  for(int j=0;j<9;j++){
   Line92 *l=&b.chat.lines[j];l->host=j%2;strcpy(l->name,"WWWWWWWWWWWWWWW");
   for(int k=0;k<120;k++)l->text[k]=b.chat.draft[k]='W';
  }
  WCHAR rows[8][96];unsigned width=wrap92(b.chat.draft,rows),chars=0;
  for(unsigned j=0;j<width;j++){require82(extent82(rows[j])<=349);chars+=wcslen(rows[j]);}
  require82(chars==120);
  for(int edit=0;edit<2;edit++){
   b.mark=role?n-1:0;b.chat.typing=edit;calls82=rectangles89=0;
   paint82(&b);require82(rectangles89>=4&&calls82>=n+10);
  }
 }
 puts("OK 25.94 chat, 288 layouts, 9 languages, 120 wide characters");
 int tested=0;
 for(unsigned lang=0;lang<9;lang++){
  addon[0x1ff0]=lang<6?lang:0;addon[0x1ff4]=lang<6?0:lang;
  for(choice89=1;choice89<=2;choice89++){
   mode82=1;Board81 s={0};s.host=1;s.exitChoice=choice89;
   calls82=buttons89=rectangles89=0;popup89(&s);
   require82(calls82>=4&&buttons89==2&&rectangles89==4);
  }
  choice89=0;
  for(unsigned host=0;host<2;host++)for(int n=1;n<=8;n++)for(mode82=1;mode82<=5;mode82++){
   Board81 b={0};b.host=host;b.humans=b.count=n;b.mode=mode82;b.cap=8;b.can=1;
   b.picked=0x55;b.mark=host?n-1:0;b.seat=host?0:n-1;
   for(int i=0;i<n;i++){strcpy(b.name[i],"WWWWWWWWWWWWWWW");b.model[i]=i+1;}
   calls82=lanes82=models82=0;paint82(&b);tested++;
   require82(calls82>0);
   if(mode82==2)require82(models82==(host?(n+1)/2:0)&&calls82>=n*3+5&&lanes82>=4);
   if(mode82==1){require82(lanes82>=4);b.confirm=1;paint82(&b);}
   else if(mode82!=2)require82(!lanes82);
  }
 }
 puts("OK 25.94 confirmation layouts, 9 languages, OK and Cancel");
 printf("OK 25.83 native menu, %d layouts, selection list, host-only models\n",tested);
 return 0;
}
