/* No game files needed. Build in the same x86 configuration as race17.
   Optional stdin rows from check212.py exercise real centrelines. */
#ifdef NDEBUG
#undef NDEBUG
#endif
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>
#define U(a) (*(DWORD*)(uintptr_t)(a))
static int aiBraking=1,active;
static struct {int role;unsigned humans;} tx;
#include "race/reverse.h"
#include "race/tune.h"
static void run(int n,float x,float z,float from,float to,float kmh,float target,float step){
 Vec18 line[326]={0},*p=line;
 for(int k=0;k<n;k++){line[k].x=x+15*k;line[k].z=z;}
 setup187(&p,n,0);assert(routeN==n);
 float v[]={kmh/3.6f,3,0};
 for(float m=from;m<to;m+=v[0]*step){
  float pos[]={x+m,0,z};
  float dv=brake187((int)(m/15),pos,v,step);
  assert(dv>=0&&dv<=11.5f*step+.00001f&&v[1]==3&&v[2]==0);
 }
 printf("%d at %.0fm from %.0f to %.1f km/h\n",n,to,kmh,v[0]*3.6f);
 assert(v[0]*3.6f>=target-.02f&&v[0]*3.6f<=target+3);
 float pos[]={x+to-10,0,z},w[]={15,2,0};
 assert(!brake187((int)((to-10)/15),pos,w,step));
 w[0]=-60;assert(!brake187((int)((to-10)/15),pos,w,step));
 line[0].x+=10;setup187(&p,n,0);assert(!routeN);
 line[0].x=x;aiBraking=0;setup187(&p,n,0);assert(!routeN);
 aiBraking=1;setup187(&p,0,0);assert(!routeN);
}
/* Constant positive drive acceleration on a straight test line.
   This approximates a bot on throttle, not the game's tyre physics. */
static void powered213(float from,float to,float kmh,float accel,float lo,float hi,float dt){
 float v[]={kmh/3.6f,2,0};
 for(float m=from;m<to;m+=v[0]*dt){
  v[0]+=accel*dt;
  float dv=approach212(257,m,v[0],v,dt);
  assert(dv>=0&&dv<=11.5f*dt+.0001f&&v[1]==2&&v[2]==0);
 }
 printf("DESB with throttle %.0fm to %.0fm: %.1f km/h\n",from,to,v[0]*3.6f);
 assert(v[0]*3.6f>=lo&&v[0]*3.6f<=hi);
}
int main(int argc,char **argv){
 setvbuf(stdout,NULL,_IONBF,0);
 if(argc>1){
  int n,i;
  Vec18 line[1024]={0},*p=line;
  while(scanf("%d",&n)==1){
   assert(n==208||n==257||n==326||n==260);
   for(int j=0;j<n;j++)assert(scanf("%f%f",&p[j].x,&p[j].z)==2);
   setup187(&p,n,0);assert(routeN==n);
   float pos[3]={0},v[3]={0},dt;
   while(scanf("%d",&i)==1&&i>=0){
    assert(scanf("%f%f%f%f%f%f",pos,pos+2,v,v+1,v+2,&dt)==6);
    float vy=v[1],dv=brake187(i,pos,v,dt);
    assert(v[1]==vy&&dv>=0&&dv<=11.5f*dt+.0001f);
    printf("%.6f\n",dv);
   }
  }
  return 0;
 }
 for(int j=0;j<3;j++){
  float dt=1.f/(j==0?30:j==1?60:120);
  run(326,357.573730f,-470.221893f,1050,1218,230,144,dt);
  run(260,357.576660f,-470.085022f,1050,1218,234,144,dt);
  run(260,357.576660f,-470.085022f,1460,1625,215,165,dt);
  run(208,1268.451294f,-44.493f,200,415,208,149,dt);
  run(208,1268.451294f,-44.493f,730,981,221,145,dt);
  run(257,450.634888f,-3.270653f,530,641,174,113,dt);
  powered213(548,705,174,1.6f,120,132,dt);
  powered213(2399,2459,135,3.2f,103,114,dt);
  run(257,450.634888f,-3.270653f,1635,1865,192,128,dt);
  run(257,450.634888f,-3.270653f,2140,2342,163,119,dt);
  run(257,450.634888f,-3.270653f,2390,2456,135,100,dt);
 }
 float v[]={60,12,3};
 for(int m=0;m<=4410;m++){
  int shared=m>1070&&m<1220,club=m>1470&&m<1630;
  if(!shared)assert(!approach212(326,m,60,v,.01f));
  if(!shared&&!club)assert(!approach212(260,m,60,v,.01f));
  float below[]={38,12,0};
  assert(!approach212(326,m,38,below,.01f)&&!approach212(260,m,38,below,.01f));
  assert(below[0]==38&&below[1]==12);
 }
 for(int m=642;m<=1655;m++)assert(!approach212(257,m,60,v,.01f));
 for(int m=1869;m<2152;m++)assert(!approach212(257,m,60,v,.01f));
 for(int m=2350;m<=2399;m++)assert(!approach212(257,m,60,v,.01f));
 for(int m=2457;m<2600;m++)assert(!approach212(257,m,60,v,.01f));
 assert(!approach212(208,680,60,v,.01f)&&!approach212(229,405,60,v,.01f));
 assert(v[0]==60&&v[1]==12&&v[2]==3);
 puts("OK reverse bot braking, fades, inactive tracks and ramp exits");
 return 0;
}
