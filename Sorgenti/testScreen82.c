// Standalone simulated UI state test. Link with -Wl,--image-base,0x10000000 and include the generated menus.h directory.
#include <stdint.h>
static uint32_t mem[0x390000/4];
static uintptr_t map82(uintptr_t a){return a>=0x500000&&a<0x890000?(uintptr_t)mem+a-0x500000:a;}
#define U(a) (*(DWORD*)map82((uintptr_t)(a)))
#include "race/race17.c"
#define check(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;}}while(0)
static BYTE data[24][512],addon[0xa000],model[24][512] __attribute__((aligned(16)));
static DWORD root[10],items[24][6],db[4],strings[16];
static Catalog97 cat;
static const WCHAR *controls[]={L"TITLE",L"LANWINDOW",L"NETWINDOW",L"MODENAME",L"BUTTONSWINDOW",L"DARKPANEL",L"MODEDESC",L"PLAYERTEXT",L"COLOUR_ICON",L"COLOUR_TEXT",L"SLIDINGWINDOW",L"FORDLOGO",L"HELPBAR",L"BACK_ICON",L"FORWARD_TEXT",L"TOPBAR",L"BOTTOMBAR"};
int main(void){
 Bind21((DWORD)addon);InitializeCriticalSection(&lock);worker=(HANDLE)1;linked=1;
 root[1]=(DWORD)data[0];U(0x77be24)=(DWORD)root;data[0][0xa4]=16;U(data[0]+0x98)=(DWORD)items[0];
 for(int i=0;i<17;i++){
  items[i][0]=2;items[i][1]=(DWORD)data[i+1];U(data[i+1]+0xb8)=(DWORD)controls[i];
  data[i+1][0xa4]=i==6?0:17;
  U(data[i+1]+0x9c)=i==16?0:(DWORD)items[i+1];
 }
 U(0x779b70+8)=0x460580;U(0x77aeac+8)=0x466ee0;
 U(data[1]+0x138)=(DWORD)L"OLD";U(data[1]+0x13c)=35;
 U(CAR)=(DWORD)db;db[2]=(DWORD)model[0];
 U(dataOf(db[2])+0x38)=3;U(0x52bd10)=(DWORD)strings;strings[3]=(DWORD)L"FORD GT";
 for(int n=0;n<24;n++)cat.node[n]=(DWORD)model[n];
 check(!model82(100));catalog97=&cat;
 check(!wcscmp(model82(1),L"FORD GT")&&!model82(2)&&!model82(999999));
 for(int i=100;i<124;i++)check(model82(i)&&*model82(i));
 tx.humans=tx.capacity=8;tx.bots=0;tx.role=1;tx.plan.stage=1;tx.plan.cars[0]=1;
 strcpy(tx.name,"HOST");
 for(int j=1;j<8;j++){
  guest[j].admitted=1;Frame *f=&guest[j].frame;f->seat=j;f->plan.cars[0]=1;f->plan.stage=1;
  sprintf(f->name,"CLIENT%d",j);f->plan.cars[j]=100+j;
 }
 BYTE backup[sizeof(data)];memcpy(backup,data,sizeof data);
 for(int lang=0;lang<6;lang++)for(int mode=1;mode<=5;mode++)for(int mask=1;mask<256;mask+=2){
  addon[0x1ff0]=lang;
  for(int j=1;j<8;j++)guest[j].frame.plan.stage=(mask>>j)&1;
  Board81 s;panel81(mode);check(snapshot81(&s));check(s.picked==mask);
  for(int j=0;j<8;j++)check(s.model[j]==((mode==2&&(mask&(1<<j)))?(j?100+j:1):0));
  Saved82 t={0};replace82(&t,&s);
  check(t.title==(DWORD)data[1]&&!U(data[1]+0x13c)&&t.count==9);
  for(int j=1;j<=10;j++)check(!(data[j+1][0xa4]&16));
  for(int j=11;j<17;j++)check(data[j+1][0xa4]==17);
  restore82(&t);check(!memcmp(data,backup,sizeof data));
 }
 printf("OK 3840 native screen snapshots, 24 imported models, stock ID lookup, Ford bars intact and screen state restored.\n");
 return 0;
}

