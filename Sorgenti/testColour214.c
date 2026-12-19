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
static BYTE addon[0xa000],ctx[0x1000];
static BYTE stock[512] __attribute__((aligned(16)));
static DWORD db[4],table[128];
static BYTE entry[80] __attribute__((aligned(16)));
static void setup(void){
 Bind21((DWORD)addon);
 db[2]=(DWORD)stock;U(MODE)=U(CAR)=U(TRACK)=(DWORD)db;
 U(0x52c5d0)=(DWORD)ctx;U(0x52cb7c)=dataOf(db[2]);U(dataOf(db[2])+0x84)=10;limit97=3;
 U(dataOf(db[2])+0x140)=4;
 stock[16+0x22]=4;
 for(int k=0;k<4;k++)U(stock+16+0x4c+20*k)=2*k+1;
}
int main(int argc,char **argv){
 setup();
 if(argc==1)return 0;
 CHECK97(argc==5);
 int role=atoi(argv[1]);port=atoi(argv[2]);players=atoi(argv[3]);bots=atoi(argv[4]);
 CHECK97(players>=2&&players<=8&&bots>=0&&players+bots<=8);
 int total=players+bots;
 CHECK97(begin(role,1));DWORD start=GetTickCount();int stage=0,passed=0;
 while(GetTickCount()-start<9000){
  Sleep(8);
  EnterCriticalSection(&lock);
  if(!linked||!rx.ready||tx.humans!=players||tx.count!=players){LeaveCriticalSection(&lock);continue;}
  active=1;int host=role==1;
  if(stage==0){
   if(host){tx.plan.key=5;tx.plan.mode=1;}
   else if(!rx.plan.stage){LeaveCriticalSection(&lock);continue;}
   stage++;
  }
  if(stage==1){
   table[0]=1;table[1]=1;table[21]=(DWORD)stock;U(ctx+0xc08)=1+2*(tx.seat%4);Event(21,NULL);
   if(step(1,2,(DWORD)table)==2)stage++;
  }
  if(stage==2){
   table[0]=43;table[21]=(DWORD)stock;

   if(step(43,host?2:4,(DWORD)table)==2)stage++;
  }
  if(stage==3){
   table[0]=37;
   if(host){struct { Options settings;DWORD limit[2]; } o={{3,total-2,1,3},{10,3}};
    if(tx.plan.stage==2)CHECK97(Event(14,&o)&&o.settings.laps==3);
   }
   if(step(37,host?2:4,(DWORD)table)==2){

    racing=1;stage++;
    for(unsigned i=0;i<tx.humans;i++)CHECK97(tx.plan.paint[i]==1+2*(i%4));
   }
  }
  if(stage==4){
   for(unsigned i=0;i<total;i++){
    unsigned j=!tx.seat?i:!i?tx.seat:i==1?0:i==tx.seat?1:i;
    U(entry)=dataOf(db[2]);U(entry+16)=i;U(entry+0x24)=999;
    CHECK97(Event(202,entry)&&U(entry+0x24)==tx.plan.paint[j]);
    U(entry)=0;CHECK97(!Event(202,entry));
   }
   passed++;
  }
  LeaveCriticalSection(&lock);
  if(passed>60)break;
 }
 printf("seat %lu stage %d samples %d\n",tx.seat,stage,passed);
 reset();return passed>=12?0:1;
}
