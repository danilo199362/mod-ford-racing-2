#include "names.h"
typedef struct {int n;float mark,limit,lead,exit;} Zone;
static const Zone zones[]={
 {229,1686.22f,60.f/3.6f,240,40},{229,2247.82f,30,110,38},
 {289,3029.41f,30,105,42},
 {244,1624.40f,27,130,45},{244,2263.89f,27,125,44},
 {317,581.50f,25,118,45},{317,1270.77f,29,106,38},{317,2258.36f,33,102,40}
};
static int expert,routeN;
static float at187[1025];
static Vec18 route187[1024];
static void setup187(void *t,int n,int level){
 expert=level;routeN=0;
 if(!aiBraking)return;
 if(n!=208&&n!=257&&n!=229&&n!=289&&n!=244&&n!=317&&n!=326&&n!=260)return;
 Vec18 *p=*(Vec18**)t;
 for(unsigned k=0;k<sizeof names182/sizeof *names182;k++)
  if(names182[k].n==n&&fabsf(p[0].x-names182[k].x)<.1f&&fabsf(p[0].z-names182[k].z)<.1f)routeN=n;
 if(!routeN)return;
 memcpy(route187,p,n*sizeof *p);
 for(int i=0;i<n;i++){
  float x=p[(i+1)%n].x-p[i].x,z=p[(i+1)%n].z-p[i].z;
  at187[i+1]=at187[i]+sqrtf(x*x+z*z);
 }
}
/* 21.3: reverse centreline distance (metres, XZ). Separate the
   approach, target and end of contact instead of braking in flight. */
typedef struct { int n; float start,target,end,kmh,maxBrake; } Approach212;
static const Approach212 approaches212[]={
 // Reverse International and Club share the first bend. Release early on exit.
 {326,1070,1195,1220,144,10.5f},
 {260,1070,1195,1220,144,10.5f},
 {260,1470,1595,1630,165,9}, // Club only, before the next left

 {208,218,402,451,149,10},  // Downtown, first bend
 {208,759,970,1021,145,10}, // Downtown, second bend
 {257,548,625,642,113,11.5f}, // settle before the small bump and the jump around 700 m
 {257,1655,1851,1869,128,10}, // Ghost Town, lift before the ramp at 1876
 {257,2152,2329,2350,119,10}, // reduce speed before the rolling crest
 {257,2399,2447,2457,100,11.5f} // brake again after landing, release before takeoff
};
static float approach212(int n,float along,float speed,float *v,float dt){
 for(unsigned k=0;k<sizeof approaches212/sizeof *approaches212;k++){
  const Approach212 *a=approaches212+k;
  if(a->n!=n||along<=a->start||along>=a->end)continue;
  float limit=a->kmh/3.6f;
  float left=fmaxf(0.f,a->target-along);
  float excess=speed-sqrtf(limit*limit+10.f*left);
  if(excess<=0)return 0;
  float fade=fminf(1.f,fminf((along-a->start)/10.f,(a->end-along)/7.f));
  float dv=fminf(excess,dt*fade*fminf(a->maxBrake,4.f*excess));
  float scale=1.f-dv/speed;
  v[0]*=scale;v[2]*=scale;
  return dv;
 }
 return 0;
}
static float brake187(int seg,const float *p,float *v,float dt){
 if(!routeN||!isfinite(dt)||dt<=0||dt>.1f)return 0;
 float speed2=v[0]*v[0]+v[2]*v[2];
 if(!(speed2>16*16&&speed2<110*110))return 0;
 float best=18*18,along=-1,forward=0;
 if(seg<0||seg>=routeN)return 0;
 for(int k=-3;k<=3;k++){
  int i=(seg+k+routeN)%routeN;
  Vec18 a=route187[i],b=route187[(i+1)%routeN];
  float len=at187[i+1]-at187[i];if(len<.1f)continue;
  float x=p[0]-a.x,z=p[2]-a.z,dx=(b.x-a.x)/len,dz=(b.z-a.z)/len;
  float s=x*dx+z*dz;if(s<0)s=0;if(s>len)s=len;
  x-=dx*s;z-=dz*s;float gap=x*x+z*z;
  if(gap<best){best=gap;along=at187[i]+s;forward=v[0]*dx+v[2]*dz;}
 }
 if(along<0||forward<=0||forward*forward<.6f*speed2)return 0;
 if(routeN==208||routeN==257||routeN==326||routeN==260)return approach212(routeN,along,sqrtf(speed2),v,dt);
 for(unsigned j=0;j<sizeof zones/sizeof *zones;j++){
  const Zone *b=zones+j;float d=b->mark-along;
  if(b->n!=routeN||d>b->lead||d< -b->exit)continue;
  /* First reverse Railroad marker. Reach target before takeoff.
     While on the ramp, cancel excess horizontal speed only. */
  if(j==0){
   float speed=sqrtf(speed2);
   float goal=sqrtf(b->limit*b->limit+12.f*fmaxf(0,d-45));
   float excess=speed-goal;
   if(excess<=0)return 0;
   float fade=fminf(1.f,fminf((b->lead-d)/20.f,(b->exit+d)/16.f));
   float dv=fminf(excess,14.f*dt)*fade;
   float scale=1.f-dv/speed;
   v[0]*=scale;v[2]*=scale;
   return dv;
  }
  float excess=sqrtf(speed2)-sqrtf(b->limit*b->limit+10.f*fmaxf(0,d-20));
  if(excess<=0)return 0;
  float weight=fminf(1,fminf((b->lead-d)/22,(b->exit+d)/18));
  float dv=fminf(excess,fminf(8,excess*2)*dt*weight);
  float scale=1-dv/sqrtf(speed2);
  v[0]*=scale;v[2]*=scale;return dv;
 }
 return 0;
}
static void tune187(void *entity){
 if(!entity||(!routeN&&!expert)||(active&&tx.role!=1))return;
 BYTE *props=((BYTE**)entity)[1];
 if(!props||U(props+0x114)!=1)return;
 BYTE *wrapper=*(BYTE**)(props+0xc8);
 if(!wrapper)return;
 BYTE *body=*(BYTE**)wrapper;
 if(!body)return;
 DWORD j=*body,ctx=U(0x52c5d0);
 if(!ctx||j>=8||j<(active?tx.humans:U(ctx+0x58))||j==0||U(0x78e7c0+j*0x14c)!=(DWORD)body)return;
 float dv=brake187(U(props+0x10)>>16,(float*)(body+0x5e8),(float*)(body+0x638),*(float*)0x52e810);
 /* AI's native per-frame power multiplier is rebuilt by 49d5b0. */
 float *power=(float*)(wrapper+0xf4);
 if(expert&&!dv&&*power>.5f&&*power<1.15f)*power=*power*1.50f;
}




