// Run the actual x86 menu bridge with local font / graphics stand-ins.
// A driver may use every volatile XMM register during a draw call.
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdint.h>
static DWORD mem94[0x390000/4];
static uintptr_t map94(uintptr_t a){return a>=0x500000&&a<0x890000?(uintptr_t)mem94+a-0x500000:a;}
#define U(a) (*(DWORD*)map94((uintptr_t)(a)))
static WCHAR visible94[32][96];
static int calls94; volatile int reset94;
static float at94[32];
__attribute__((used,noinline,force_align_arg_pointer)) static void __cdecl capture94(const WCHAR *w,float y){
 if(calls94>=32||wcslen(w)>94)abort();
 at94[calls94]=480.f*y;
 wcscpy(visible94[calls94++],w);
}
__attribute__((naked)) static void drawTest94(void){
 __asm__ volatile("push 8(%esp); push %eax; call _capture94; add $8,%esp;"
  "cmpl $0,_reset94; je 1f;"
  "pxor %xmm0,%xmm0; pxor %xmm1,%xmm1; pxor %xmm2,%xmm2; pxor %xmm3,%xmm3;"
  "pxor %xmm4,%xmm4; pxor %xmm5,%xmm5; pxor %xmm6,%xmm6; pxor %xmm7,%xmm7;"
  "1: fldz; ret $12");
}
__attribute__((naked)) static void measureTest94(void){
 __asm__ volatile("xor %ecx,%ecx; 1: cmpw $0,(%eax,%ecx,2); je 2f; inc %ecx; jmp 1b;"
  "2: push %ecx; fildl (%esp); movl $64,(%esp); fidivl (%esp); add $4,%esp; ret");
}
__attribute__((naked)) static void rectTest94(void){__asm__ volatile("ret $4");}
__attribute__((naked)) static void fontTest94(void){__asm__ volatile("ret");}
#define BRIDGE_FONT94 fontTest94
#define BRIDGE_MEASURE94 measureTest94
#define BRIDGE_DRAW94 drawTest94
#define BRIDGE_RECT94 rectTest94
#include "race/race17.c"
static BYTE addon94[0xa000];
#define CHECK94(c) do{if(!(c)){fprintf(stderr,"Chat check at %d: %s\n",__LINE__,#c);for(int i=0;i<calls94;i++)fprintf(stderr,"y=%.1f %ls\n",at94[i],visible94[i]);exit(1);}}while(0)
static int contains94(const WCHAR *s){
 int n=0;
 for(int i=0;i<calls94;i++)if(!wcscmp(s,visible94[i]))n++;
 return n;
}
static void render94(void){
 Board81 b;
 CHECK94(snapshot81(&b)&&b.chat.visible);
 calls94=0;
 paint82(&b);
}
int main(void){
 Bind21((DWORD)addon94);
 InitializeCriticalSection(&lock);worker=(HANDLE)1;panelInstalled81=1;panel81(1);page=8;
 tx.role=1;tx.capacity=2;tx.humans=1;tx.count=1;tx.bots=6;strcpy(tx.name,"PILOTA");
 tickChat92(GetTickCount());
 for(int pass=0;pass<2;pass++){
  reset94=pass;
  int keys[]={20,46,23,30,24};
  for(unsigned k=0;k<5;k++)CHECK94(Event(256+keys[k],labels)==-2);
  CHECK94(wcslen(chat92.draft)==4);
  WCHAR w[128];wcscpy(w,chat92.draft);wcscat(w,L"_");
  render94();CHECK94(contains94(w)==1);w[4]=0;
  CHECK94(Event(256+28,labels)==-2&&Event(1,labels)==8);
  render94();
  CHECK94(chat92.count==1&&contains94(L"HOST  -  PILOTA")==1);
  CHECK94(contains94(w)==1);
  for(unsigned i=0;i<120;i++)w[i]=L'W';w[120]=0;
  CHECK94(submit92(w));
  render94();
  int total=0;
  for(int j=0;j<calls94;j++)if(visible94[j][0]=='W'&&at94[j]>=149&&at94[j]<=298)total+=wcslen(visible94[j]);
  CHECK94(total==120);
  append92("CLIENT",0,L"REPLY 94");render94();
  CHECK94(contains94(L"CLIENT")==1&&contains94(L"REPLY 94")==1);
  memset(&chat92,0,sizeof chat92);tickChat92(GetTickCount());
  printf("OK chat keyboard to native draw, solo host, 6 bots, 120 characters, guest, XMM reset=%d\n",pass);
 }
 return 0;
}
