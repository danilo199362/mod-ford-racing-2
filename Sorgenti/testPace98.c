#ifdef NDEBUG
#undef NDEBUG
#endif
#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>
#include <stdlib.h>
// Exercise the actual race callback with isolated x86 fixtures.
static int balancedBots98=1;
static int active,ended,racing=1,expert,catalog97=1;
static struct { int on; } drift95;
static struct {int role;unsigned humans;struct {unsigned expert,turbo;} plan;} tx;
static BYTE base[0xa000],ctx[0x1000],scene[128],course[128],engine[16];
static DWORD raceBase;
typedef struct {DWORD e[2]; BYTE p[512],w[512],b[2048],model[512];} Rig;
static Rig cars[8];
static DWORD context,eng,track,tick,reg[8],rival,draft,seconds;
static DWORD *lookup98(DWORD a){
 switch(a){
 case 0x52c5d0:return &context;
 case 0x52cf9c:return &eng;
 case 0x7997a0:return &track;
 case 0x52e810:return &tick;
 case 0x7853f0:return &rival;
 case 0x7851f4:return &draft;
 case 0x7851dc:return &seconds;
 }
 for(int j=0;j<8;j++)if(a==0x78e7c0+j*0x14c)return reg+j;
 return (DWORD*)a;
}
#define U(a) (*lookup98((DWORD)(a)))
#define F(a) (*(float*)(a))
#include "race/pace98.h"
static void init(unsigned mode,int level,int extra){
 resetPace98();
 raceBase=(DWORD)base;eng=(DWORD)engine;track=(DWORD)course;context=(DWORD)ctx;
 U(engine+4)=(DWORD)scene;U(scene+0x6c)=level;U(ctx)=mode;U(ctx+0x58)=1;
 U(base+0x9038)=extra;F(course+0x48)=2500;F(&tick)=.01f;F(&seconds)=13;
 for(unsigned i=0;i<8;i++){
  Rig *r=cars+i;
  r->e[1]=(DWORD)r->p;U(r->p+0xc8)=(DWORD)r->w;U(r->w)=reg[i]=(DWORD)r->b;
  *r->b=i;U(r->p+0x114)=i?1:4;U(r->p+0x134)=(DWORD)r->model;
  F(r->model+0x14c)=192;F(r->w+0xf4)=1.03f;F(r->w+0x30)=1;
  F(r->p+0x68)=.45f+.002f*i;F(r->b+0x638)=75;F(r->b+0x63c)=.5f;
  F(r->b+0x5e8)=5*i;
 }
 rival=draft=(DWORD)cars[1].e;
}
static void run(int i){pace98(cars[i].e);}
static int changed(int i){return F(cars[i].w+0xf4)!=1.03f||F(cars[i].b+0x638)!=75;}
// Simplified powered opponent, regularly spaced jumps and a steady driver.
// Use course lengths from the installed racing lines, with a finish crossing.
static float simulate260(const char *token,float length,int level,int hz,int mode,int extra,int duration){
 init(mode,level,extra);
 U(base+0x900c)=(DWORD)(base+0x8900);strcpy((char*)base+0x8900,token);
 F(course+0x48)=length;float dt=1.f/hz;F(&tick)=dt;
 float human=length-380,bot=human+100,v=39;
 BYTE w[4*0x104]={0};
 U(cars[1].b+0x6d8)=(DWORD)w;
 for(int k=0;k<duration*hz;k++){
  int air=(k%(3*hz))<hz*.65f;
  w[0x74]=!air;
  F(cars[0].b+0x638)=32;F(cars[0].b+0x63c)=air?7:0;
  F(cars[0].w+0x30)=air?.55f:1;
  F(cars[0].p+0x68)=fmodf(human,length)/length;run(0);
  F(cars[1].b+0x638)=v;F(cars[1].b+0x63c)=0;F(cars[1].w+0xf4)=1.03f;
  F(cars[1].p+0x68)=fmodf(bot,length)/length;run(1);
  float power=F(cars[1].w+0xf4),after=F(cars[1].b+0x638);
  assert(power<=1.03f&&after<=v&&v-after<=6.41f*dt);
  assert(F(cars[1].b+0x63c)==0&&F(cars[0].b+0x638)==32);
  if(air)assert(power==1.03f&&after==v);
  else v=after+dt*(4.5f*power-.0025f*after*after);
  human+=dt*32;bot+=dt*v;
  if(bot<=human)break;
 }
 U(cars[1].b+0x6d8)=0;
 return bot-human;
}
int main(void){
 for(int mode=0;mode<=8;mode++)for(int lvl=1;lvl<=4;lvl++)for(int extra=0;extra<=4;extra++){
  init(mode,lvl,extra);run(0);run(1);
  int should=(lvl==2||lvl==3)&&(mode==1||mode==8||mode==3||(mode==5&&extra!=2&&extra!=4));
  assert(changed(1)==should&&!changed(0));
 }
 init(5,3,0);U(base+0x1f28)=5;run(0);run(1);assert(!changed(1));U(base+0x1f28)=0;
 U(base+0x9e00)=1;run(0);run(1);assert(!changed(1));U(base+0x9e00)=0;
 init(8,3,0);run(0);run(2);assert(!changed(2));rival=(DWORD)cars[2].e;run(2);assert(changed(2));
 init(1,2,0);run(0);run(2);assert(!changed(2));draft=(DWORD)cars[2].e;run(2);assert(changed(2));
 init(5,3,0);active=1;tx.role=2;tx.humans=2;run(0);run(2);assert(!changed(2));
 tx.role=1;run(0);run(1);run(2);assert(!changed(0)&&!changed(1)&&changed(2));active=0;
 init(5,3,0);U(ctx+0xb80)=3;run(0);run(1);run(2);assert(!changed(1)&&changed(2));U(ctx+0xb80)=0;
 init(5,3,0);run(0);for(int i=1;i<8;i++){run(i);assert(changed(i));}
 assert(fabsf(wrap98(.01f-.99f)-.02f)<1e-5f);
 for(int level=2;level<=3;level++){
  assert(fraction98(level,5,-5,.5f,2500,0)==1);
  assert(fraction98(level,5,-2,.5f,2500,0)<1);
  for(int g=-7;g<160;g++)
   assert(fraction98(level,5,g,.5f,2500,0)>=fraction98(level,5,g+1,.5f,2500,0));
 }
 assert(fraction98(2,5,50,.5f,2500,0)<fraction98(3,5,50,.5f,2500,0));
 assert(fraction98(3,8,80,.95f,2500,0)<fraction98(3,8,80,.1f,2500,0));
 assert(fraction98(3,1,100,.5f,2500,5)<fraction98(3,1,100,.5f,2500,55));
 init(5,3,0);for(int i=0;i<60;i++)run(0);
 F(cars[1].p+0x68)=.4488f;F(cars[1].b+0x5e8)=-3;F(cars[1].b+0x638)=78;
 run(1);assert(F(cars[1].w+0xf4)<1&&F(cars[1].b+0x638)<78&&F(cars[1].b+0x63c)==.5f);
 F(cars[0].w+0x30)=0;run(0);F(cars[1].b+0x638)=78;F(cars[1].w+0xf4)=.85f;
 run(1);assert(F(cars[1].b+0x638)==78&&F(cars[1].w+0xf4)==.85f);
 init(5,3,1);for(int i=0;i<60;i++)run(0);F(cars[1].b+0x638)=95;run(1);
 assert(F(cars[1].b+0x638)==95);
 resetPace98();assert(!drivers98[0].valid);
 // Ramp beyond 150 m, behind-to-ahead sign and split-screen isolation.
 assert(gap99(1,0,3,.49f,2500,100)>1200);
 assert(gap99(1,0,3,-.49f,2500,150)>1250);
 assert(gap99(1,1,3,-.49f,2500,150)<0);
 assert(gap99(1,0,8,-.49f,2500,155)<0);
 resetPace98();
 assert(gap99(1,0,3,-.49f,2500,200)<0);
 for(int level=2;level<=3;level++){
  Driver98 h={.speed=40,.top=60,.vx=40,.steady=1,.rolling=42};
  assert(far99(&h,5,150)==0&&far99(&h,3,200)>0&&far99(&h,3,350)==1);
  Adjustment98 road=limit98(&h,level,3,0,300,3300,0,.4f,60,300,0,41,0,.01f,1);
  h.dirt=1;
  assert(far99(&h,3,110)>0&&far99(&h,3,95)==0);
  Adjustment98 dirt=limit98(&h,level,3,0,300,3300,0,.4f,60,300,0,41,0,.01f,1);
  assert(dirt.power<road.power&&dirt.scale<1);
  for(int i=0;i<30;i++)terrain99(&h,1,1,1,.01f);
  assert(h.rough==1&&h.rolling==42);
  for(int i=0;i<750;i++)terrain99(&h,1,0,0,.01f);
  assert(h.rough==0&&h.rolling==42);
  for(int hz=30;hz<=120;hz*=2){
   // Fast rival closing in the next lane at +36 km/h.
   float speed=50,dist=45,dt=1.f/hz;
   h.clean=h.steady=1;
   for(int i=0;i<5*hz;i++){
    Adjustment98 o=limit98(&h,level,5,0,-dist,3300,0,.4f,65,-dist,3.8f,speed,0,dt,1.04f);
    assert(o.power<=1&&o.scale<=1&&speed*(1-o.scale)<=3.801f*dt);
    speed*=o.scale;dist-=(speed-40)*dt;
   }
   assert(dist>15&&speed<41.5f);
   printf("level %d, %d Hz: closing delta after 5 s %.2f km/h, gap %.1f m (coasting)\n",level,hz,(speed-40)*3.6,dist);
  }
  Adjustment98 behind=limit98(&h,level,5,0,-5,3300,0,.4f,65,-5,3.8f,39,0,.01f,1.04f);
  assert(behind.power==1&&behind.scale==1);
  assert(fabsf(approach99(5)*3.6f-1)<.01f);
  h.clean=h.steady=0;
  Adjustment98 brake=limit98(&h,level,5,0,-10,3300,0,.4f,65,-10,0,46,0,.01f,1);
  assert(brake.scale==1);
 }
 init(3,3,0);U(cars[0].model+0x140)=3;run(0);assert(drivers98[0].dirt);
 U(cars[0].model+0x140)=4;
 for(int k=0;k<4;k++){
  const char *names[]={"ALASBF","ALASBR","PACAF","PACCR"};
  U(base+0x900c)=(DWORD)(base+0x8900);
  strcpy((char*)base+0x8900,names[k]);run(0);assert(drivers98[0].dirt);
 }
 strcpy((char*)base+0x8900,"JAPBF");run(0);assert(!drivers98[0].dirt);
 BYTE contact[4*0x104]={0};
 U(cars[1].b+0x6d8)=(DWORD)contact;
 F(cars[1].p+0x68)=.60f;run(1);assert(!changed(1));
 contact[0x74]=1;run(1);assert(changed(1));
 U(cars[1].b+0x6d8)=0;
 Catch260 probe={0};
 for(int i=0;i<200;i++)pressure260(&probe,70,.01f,10*i,1);
 assert(probe.pressure>.7f);
 assert(pressure260(&probe,-2,.01f,2010,1)==0&&!probe.valid);
 for(int i=0;i<200;i++)pressure260(&probe,70-i*.1f,.01f,10*i,1);
 assert(probe.pressure==0);
 for(int level=2;level<=3;level++){
  for(int hz=30;hz<=120;hz*=2){
   float remain=simulate260("ALASBF",2614.527344f,level,hz,3,0,25);
   printf("Elimination %d %d Hz: initial lead 100m, remaining after <=25s %.2fm\n",level,hz,remain);
   assert(remain<10);
   assert(simulate260("ALASBF",2614.527344f,level,hz,3,0,35)<=0);
   assert(simulate260("ALASBR",2607.397217f,level,hz,3,0,25)<30);
   assert(simulate260("PACAF",2956.380859f,level,hz,5,0,25)<50);
  }
 }
 assert(simulate260("ALASBF",2614.527344f,1,60,3,0,25)>100);
 assert(simulate260("ALASBF",2614.527344f,4,60,3,0,25)>100);
 simulate260("ALASBF",2614.527344f,3,60,5,1,25);
 assert(!catch260[1][0].valid);
 // Close, behind, coasting, and weak native power.
 Driver98 driver={.speed=32,.trail=32,.effort=1};
 Adjustment98 normal={.89f,1};
 for(int g=-80;g<=0;g++){
  Adjustment98 z=trail260(normal,&driver,3,3,g,1,1,36,.01f);
  assert(z.power==normal.power&&z.scale==1);
 }
 Adjustment98 close=trail260(normal,&driver,3,3,3,1,1,32,.01f);
 assert(close.power<normal.power&&close.scale<1);
 Adjustment98 low=trail260((Adjustment98){.2f,1},&driver,3,3,80,1,1,40,.01f);
 assert(low.power<=.2f);
 driver.effort=0;
 Adjustment98 stop=trail260(normal,&driver,3,3,170,1,1,32,.01f);
 assert(stop.power==normal.power&&stop.scale==1);
 // Adaptive: controlled closure, a sustained stalemate, a new target and
 // an overtake in each eligible mode. No faster than native or slower than Dynamic.
 balancedBots98=2;
 for(int level=2;level<=3;level++)for(int hz=30;hz<=120;hz*=2){
  float dt=1.f/hz;
  for(int mode=1;mode<=8;mode++){
   if(mode!=1&&mode!=3&&mode!=5&&mode!=8)continue;
   Driver98 h={.model=2,.pos=.30f,.speed=40,.effort=1};
   Follow262 p={0};
   DWORD t=0;
   for(int k=0;k<6*hz;k++){
    t+=1000/hz;
    update262(&p,&h,3,level,mode,70,2600,40,dt,t);
   }
   assert(p.weight>.99f);
   for(int k=0;k<4*hz;k++){
    t+=1000/hz;
    update262(&p,&h,3,level,mode,70-10*k*dt,2600,40,dt,t);
    Adjustment98 mix=adaptive262((Adjustment98){.43f,.984f},1.03f,p.weight);
    assert(mix.power>=.42999f&&mix.power<=1.03f&&mix.scale>=.984f&&mix.scale<=1);
   }
   assert(p.weight==0);
   update262(&p,&h,4,level,mode,55,2600,40,dt,t+1);
   assert(!p.sampled&&!p.stalled);
   assert(update262(&p,&h,4,level,mode,-4,2600,40,dt,t+2)==1);
   assert(update262(&p,&h,4,level,mode,-15,2600,40,dt,t+3)>.1f);
   assert(update262(&p,&h,4,level,mode,-31,2600,40,dt,t+4)==0);
   h.pos=.96f;
   assert(desired262(&h,level,8,50,2600,0)>desired262(&h,level,5,50,2600,0));
   assert(desired262(&h,level,1,50,2600,7)>desired262(&h,level,1,50,2600,50));
  }
  float snow=simulate260("ALASBF",2614.527344f,level,hz,3,0,40);
  printf("Adaptive: snow fixture %d at %d Hz, remaining %.2f m\n",level,hz,snow);
  assert(snow<=0);
  assert(simulate260("ALASBR",2607.397217f,level,hz,3,0,40)<=0);
 }
 for(int mode=0;mode<=8;mode++)for(int lvl=1;lvl<=4;lvl++)for(int extra=0;extra<=4;extra++){
  init(mode,lvl,extra);
  F(cars[1].p+0x68)=.49f;
  for(int k=0;k<600;k++){F(cars[1].w+0xf4)=1.03f;F(cars[1].b+0x638)=75;run(0);run(1);}
  int enabled=(lvl==2||lvl==3)&&(mode==1||mode==8||mode==3||(mode==5&&extra!=2&&extra!=4));
  assert(changed(1)==enabled&&!changed(0));
  assert(!enabled||follow262[1][0].weight>.99f);
 }
 init(5,3,0);active=1;tx.role=2;tx.humans=2;run(0);run(2);
 assert(!changed(2)&&!follow262[2][0].valid);
 tx.role=1;U(cars[1].p+0x114)=4;
 F(cars[1].p+0x68)=.50f;
 run(0);run(1);run(2);assert(follow262[2][0].valid&&follow262[2][1].valid);
 assert(follow262[2][0].last>0&&follow262[2][1].last<0&&!changed(1));
 active=0;resetPace98();assert(!follow262[2][0].valid&&!follow262[2][1].valid);
 puts("26.02: AI levels, modes, handover, 5 m, coast, host/split, turbo and wrap OK");
 return 0;
}
