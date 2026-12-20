// Standalone test, no FR2 process. 2..8 machines on the loopback adapter.
#include <stdint.h>
static uint32_t globals97[0x10000/4],limit97;
static uintptr_t address97(uintptr_t a){
 if(a>=0x520000&&a<0x530000)return (uintptr_t)globals97+a-0x520000;
 if(a==0x77f8f0)return (uintptr_t)&limit97;
 return a;
}
#define U(a) (*(DWORD*)address97((uintptr_t)(a)))
#include "race/race17.c"
#define CHECK97(x) do{if(!(x)){fprintf(stderr,"line %d %s\n",__LINE__,#x);exit(1);}}while(0)
static BYTE addon[0xa000],ctx[0x1000],model[24][512] __attribute__((aligned(16)));
static BYTE stock[512] __attribute__((aligned(16)));
static Catalog97 cat;
static BYTE paint[24];
static DWORD db[4],table[128];
static void setup(void){
 Bind21((DWORD)addon);cat.paint=paint;
 db[2]=(DWORD)stock;U(MODE)=U(CAR)=U(TRACK)=(DWORD)db;
 U(0x52c5d0)=(DWORD)ctx;U(0x52cb7c)=dataOf(db[2]);U(dataOf(db[2])+0x84)=10;limit97=3;
 U(dataOf(db[2])+0x140)=4;
 for(int k=0;k<24;k++){
  cat.node[k]=(DWORD)model[k];cat.category[k]=k<2?6:4;cat.colors[k]=4;paint[k]=k%4;
  model[k][16+0x22]=4;
 }
 Event(195,&cat);
 for(unsigned i=0;i<24;i++)CHECK97(lookup(CAR,100+i,0)==cat.node[i]&&lookup(CAR,0,cat.node[i])==100+i);
 CHECK97(!lookup(CAR,124,0)&&group(100)==6&&group(122)==4);
 for(unsigned i=0;i<=26;i++){
  Plan p={.course97=i};publish97(&p);
  CHECK97(U(raceBase+0x9008)==(i?raceBase+0x8900+(i-1)*64:0));
 }
}
static void waiting99(void){
 // Reproduce a return from results with last round still in the receive buffer.
 InitializeCriticalSection(&lock);
 tx.role=2;tx.seat=1;tx.round=rx.round=7;rx.plan.stage=4;
 linked=active=racing=1;table[0]=21;
 DWORD s[]={21,4,(DWORD)table};
 U(raceBase+0x96dc)=1;
 CHECK97(Event(17,s)==24&&!racing&&waitMode==2&&!U(raceBase+0x9008));
 for(int i=0;i<80;i++){
  s[1]=i%2?4:2;
  CHECK97(Event(17,s)==4);
  CHECK97(Event(22,(void*)0xcd)==1&&Event(22,(void*)0x1c)==1);
 }
 rx.round=8;rx.plan.stage=0;
 CHECK97(Event(17,s)==4);
 rx.plan.stage=1;rx.plan.key=5;rx.plan.mode=1;
 CHECK97(Event(17,s)==2&&tx.round==8&&!waitMode&&table[8/4]==5);
 s[0]=table[0]=1;s[1]=4;
 CHECK97(Event(17,s)==4&&!U(raceBase+0x96dc)&&!Event(22,(void*)0xcd));
 DeleteCriticalSection(&lock);
 active=linked=0;memset(&rx,0,sizeof rx);memset(&tx,0,sizeof tx);
 puts("OK client blocked until new host selection, then car enabled");
}
int main(int argc,char **argv){
 setup();waiting99();
 if(argc==1)return 0;
 CHECK97(argc==5);
 int role=atoi(argv[1]);port=atoi(argv[2]);players=atoi(argv[3]);bots=atoi(argv[4]);
 CHECK97(players>=2&&players<=8&&bots>=0&&players+bots<=8);
 int total=players+bots,first=total==2?1:22;
 CHECK97(begin(role,1));DWORD start=GetTickCount();int stage=0,passed=0;
 while(GetTickCount()-start<9000){
  Sleep(8);
  EnterCriticalSection(&lock);
  if(!linked||!rx.ready||tx.humans!=players||tx.count!=players){LeaveCriticalSection(&lock);continue;}
  active=1;int host=role==1;
  if(stage==0){
   if(host){tx.plan.key=5;tx.plan.mode=1;Event(56,(void*)3);}
   else if(!rx.plan.stage){LeaveCriticalSection(&lock);continue;}
   stage++;
  }
  if(stage==1){
   table[0]=1;table[1]=1;table[21]=cat.node[first-tx.seat];if(players==4){table[21]=cat.node[19];paint[19]=tx.seat%4;}confirmed=1;
   if(step(1,2,(DWORD)table)==2)stage++;
  }
  if(stage==2){
   table[0]=43;table[21]=(DWORD)stock;
   if(host)U(raceBase+0x9008)=raceBase+0x8900+25*64;
   if(step(43,host?2:4,(DWORD)table)==2)stage++;
  }
  if(stage==3){
   table[0]=37;
   if(host){struct { Options settings;DWORD limit[2]; } o={{6,total-2,1,3},{10,3}};
    if(tx.plan.stage==2)CHECK97(Event(14,&o)&&o.settings.laps==6);
   }
   if(step(37,host?2:4,(DWORD)table)==2){
    publish97(&tx.plan);racing=1;stage++;
    CHECK97(complete(&tx.plan)&&tx.plan.course97==26&&tx.plan.turbo==3&&tx.settings.laps==6);
    CHECK97(Event(214,NULL)==6);Paint98 data[8]={0};
    CHECK97(Event(201,data));
    for(unsigned i=0;i<total;i++){
     unsigned j=seat97(i,tx.seat);
     CHECK97(data[i].model==tx.plan.cars[j]&&data[i].paint==tx.plan.paint[j]);
    }
    CHECK97(Event(57,NULL)==4&&U(raceBase+0x9008)==raceBase+0x8f40);
    for(unsigned i=0;i<tx.humans;i++)CHECK97(players==4?(tx.plan.cars[i]==119&&tx.plan.paint[i]==i%4):(tx.plan.cars[i]==100+first-i&&tx.plan.paint[i]==(first-i)%4));
   }
  }
  if(stage==4){
   int ok=1;
   for(int i=0;i<total;i++){
    unsigned seat=seat97(i,tx.seat);
    Update97 u={.slot=i};
    if(owner(seat)){u.state.xyz[0]=100+seat;u.state.leg=seat%5;u.state.active=1;seen[seat]=GetTickCount();}
    int result=Event(197,&u);
    if(!owner(seat)&&(!result||u.state.xyz[0]!=100+seat||u.state.leg!=seat%5||!u.state.active))ok=0;
   }
   if(ok)passed++;
  }
  LeaveCriticalSection(&lock);
  if(passed>65)break;
 }
 printf("seat %lu stage %d samples %d frame %u seed %lu\n",tx.seat,stage,passed,sizeof(Frame),tx.plan.seed97);
 reset();return passed>=12?0:1;
}
