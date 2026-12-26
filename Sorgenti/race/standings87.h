// FR2 2004 LAN. The second local screen is the host on every guest PC.
// Keep wire identifiers independent of scene objects and Relay car models.
static int grid87(void){
 return active&&racing&&tx.humans>=2&&tx.humans<=8&&tx.bots<=8-tx.humans&&
        tx.seat<tx.humans&&tx.plan.seed97;
}
static int valid87(const Stand87 *s){
 unsigned n=tx.humans+tx.bots,seen=0;
 if(!grid87()||s->round!=tx.round||s->seed!=tx.plan.seed97||s->count!=n||
    s->done>1||s->arrived>>n)return 0;
 for(unsigned j=0;j<n;j++){
  unsigned k=s->rank[j];
  if(!k||k>n||(seen&(1u<<k)))return 0;
  seen|=1u<<k;
 }
 return 1;
}
#include "drift95.h"
static void ranks87(BYTE **props,unsigned n,DWORD now){
 if(!grid87()||ended||n!=tx.humans+tx.bots)return;
 if(tx.role==1){
  if(tx.board.done)return;
  Stand87 next={.round=tx.round,.seed=tx.plan.seed97,.count=n};
  for(unsigned j=0;j<n;j++){
   next.rank[j]=props[j][0x12d];
   if(props[j][0x12c]==1&&!retired100(j))next.arrived|=1u<<j;
  }
  if(valid87(&next))tx.board=next;
 }else if(tx.role==2&&linked&&now-last<500&&valid87(&rx.board)){
  for(unsigned i=0;i<n;i++)props[i][0x12d]=rx.board.rank[seat97(i,tx.seat)];
 }
}
// The native sorter has completed both passes. Read its temporary list
// only here and resolve each body anew after any vehicle handover.
__attribute__((used,noinline,force_align_arg_pointer)) static void __cdecl sorted87(DWORD *order){
 if(drift95.on){apply95();return;}
 if(!active||!racing||ended||!worker)return;
 EnterCriticalSection(&lock);
 if(grid87()){
  BYTE *bySlot[8]={0};
  unsigned n=tx.humans+tx.bots;
  for(unsigned k=0;k<n;k++){
   DWORD e=order[k],p=e?U(e+4):0,w=p?U(p+0xc8):0,b=w?U(w):0;
   if(!b)goto leave;
   unsigned i=*(BYTE*)b;
   if(i>=n||bySlot[i]||U(0x78e7c0+i*0x14c)!=b)goto leave;
   bySlot[i]=(BYTE*)p;
  }
  ranks87(bySlot,n,GetTickCount());
 }
leave:
 LeaveCriticalSection(&lock);
}
// 4B0B93 can complete the last car between two sorts. Take its actual
// finish bit before sending stop. Retain the final packet during the
// lobby, tagged with the old round and grid seed, until the next grid.
static void finish87(BYTE *first,BYTE *second){
 Stand87 *s=&tx.board;
 if(tx.role!=1||!valid87(s)||s->done)return;
 BYTE *p[]={first,second};
 for(int i=0;i<2;i++)if(p[i]&&p[i][0x12c]==1&&!retired100(i))s->arrived|=1u<<i;
 s->done=1;
}
static void result87(const Stand87 *s,BYTE *ctx,BYTE *local,BYTE *other){
 if(tx.role!=2||!ctx||!valid87(s)||!s->done)return;
 BYTE *p[]={local,other};
 for(unsigned i=0;i<2;i++){
  unsigned j=seat97(i,tx.seat);
  ctx[0xd66+i]=(s->arrived>>j)&1;
  U(ctx+0xd9c+4*i)=s->rank[j];
  if(p[i])p[i][0x12d]=s->rank[j];
 }
 // A forced transition used to leave the completed flag unset too.
 if(ctx[0xd66]&&ctx[0xd67])ctx[0xd65]=1;
}
static void settle87(void){
 if(!grid87()||tx.plan.key!=5||U(0x785288)!=2)return;
 DWORD a=U(0x785290),b=U(0x785294),ctx=U(0x52c5d0);
 if(!ctx||!a||!b||!U(a+4)||!U(b+4))return;
 BYTE *p=(BYTE*)U(a+4),*q=(BYTE*)U(b+4);
 if(tx.role==1){
  finish87(p,q);
  if(worker&&tx.board.done){pendingPose=1;SetEvent(wakeNet);}
 }else if(tx.role==2&&valid87(&rx.board)&&rx.board.done){
  const Stand87 *s=&rx.board;
  result87(s,(BYTE*)ctx,p,q);
  if(s->rank[0]==1&&(s->arrived&1))U(0x78528c)=b;
  else if(s->rank[tx.seat]==1&&(s->arrived&(1u<<tx.seat)))U(0x78528c)=a;
  else if(U(0x78528c)==a||U(0x78528c)==b)U(0x78528c)=0;
 }
}
// A guest whose local simulation finished early must not close the
// race ahead of the host. Event 23 handles the host end or a lost link.
__attribute__((used,noinline,force_align_arg_pointer)) static int __cdecl close87(int gate){
 if(drift95.on&&drift95.board.done){settle95();return 0;}
 if(!active||!racing||!worker)return 0;
 EnterCriticalSection(&lock);
 int wait=gate&&tx.role==2&&!ended&&linked&&tx.plan.key==5&&
          valid87(&rx.board)&&!rx.board.done&&!rx.stop&&rx.round==tx.round&&
          GetTickCount()-last<500;
 if(!wait)settle87();
 LeaveCriticalSection(&lock);
 return wait;
}
#define SAVE87 "pushfl; pushal; cld; mov %esp,%ebx; sub $528,%esp; and $-16,%esp; fxsave (%esp); fninit; "
#define RESTORE87 "add $4,%esp; fxrstor (%esp); mov %ebx,%esp; popal; popfl; "
__attribute__((naked)) static void onSort87(void){
 __asm__ volatile(SAVE87 "lea -64(%ebp),%eax; push %eax; call _sorted87; " RESTORE87 "mov $11,%edx; ret");
}
__attribute__((naked)) static void onGate87(void){
 __asm__ volatile(SAVE87 "push $1; call _close87; test %eax,%eax; jz 1f; movl $0x4b0c4a,36(%ebx); "
                  RESTORE87 "ret; 1: " RESTORE87 "push $0x4ad630; ret");
}
__attribute__((naked)) static void onResults87(void){
 __asm__ volatile(SAVE87 "push $0; call _close87; " RESTORE87 "push $0x4b0ca0; ret");
}
#undef SAVE87
#undef RESTORE87
static void install87(void){
 static int installed;
 if(installed||GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe"))return;
 BYTE *site[]={(BYTE*)0x49d5b3,(BYTE*)0x4b0c8a,(BYTE*)0x4b0c34};
 void (*hook[])(void)={onSort87,onResults87,onGate87};
 const char *expect[]={"\xba\x0b\x00\x00\x00","\xe8\x11\x00\x00\x00","\xe8\xf7\xc9\xff\xff"};
 DWORD old[3],tmp;
 for(int i=0;i<3;i++)if(memcmp(site[i],expect[i],5)){logmsg("rank hook mismatch");return;}
 int n=0;
 for(;n<3;n++)if(!VirtualProtect(site[n],5,PAGE_EXECUTE_READWRITE,old+n))break;
 if(n==3){
  for(int i=0;i<3;i++){
   DWORD rel=(DWORD)hook[i]-(DWORD)(site[i]+5);
   site[i][0]=0xe8;memcpy(site[i]+1,&rel,4);
   FlushInstructionCache(GetCurrentProcess(),site[i],5);
  }
  installed=1;logmsg("host standings 26.02");
 }
 while(n){n--;VirtualProtect(site[n],5,old[n],&tmp);}
}

