#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include <math.h>
static DWORD registry[8],retired;
#define U(a) (*((DWORD*)((DWORD)(a)>=0x78e7c0 && (DWORD)(a)<=0x78e7c0+7*0x14c ? (DWORD)(registry+(((DWORD)(a)-0x78e7c0)/0x14c)) : (DWORD)(a))))
#define DT25 .01f
#include "smooth25.h"
static Room97 live;
static BYTE body[0x800],props[0x180],actor[0x100];
static float *xyz=(float*)(body+0x5e8);
static int network=1;
static int __cdecl native(int action,void *entity){
 if(action==57)return network;
 if(action==196){*(Room97*)entity=live;return 1;}
 if(action==9){xyz[1]+=.3f;xyz[0]-=.45f;}
 return 123;
}
int main(void){
 departed=&retired;baseEvent=native;
 BYTE *wrap=body,*entity[]={NULL,props};
 *(BYTE***)(props+0xc8)=&wrap;
 *(DWORD*)(props+0xcc)=(DWORD)actor;*(DWORD*)(props+0x134)=42;
 float *m=(float*)(actor+8);
 for(unsigned n=2;n<=8;n++)for(unsigned seat=0;seat<n;seat++)
 for(unsigned total=n;total<=8;total++)for(unsigned j=0;j<total;j++){
  live=(Room97){1,seat,n,total};
  registry[j]=(DWORD)body;*body=j;
  assert(event25(30,entity)==123);
  xyz[1]=xyz[0]=0;
  assert(event25(9,entity)==123);
  m[13]=xyz[1];m[12]=xyz[0];
  for(unsigned level=0;level<5;level++){
   Display25 *d=(void*)draw25((DWORD)actor,level,5);
   if(j&&j<n&&level<4){
    assert(d&&d->m[13]>0&&d->m[13]<.05f&&d->m[12]<0&&d->m[12]>-.11f);
   }else assert(!d);
   assert(m[13]==.3f&&xyz[1]==.3f&&m[12]==-.45f&&xyz[0]==-.45f);
  }
  assert(!draw25((DWORD)actor,0,1));
  assert(!draw25((DWORD)props,0,5));
  retired=1<<j;event25(9,entity);retired=0;
  assert(!draw25((DWORD)actor,0,5));
  event25(31,NULL);assert(!draw25((DWORD)actor,0,5));
 }
 network=0;*body=1;
 event25(30,entity);event25(9,entity);assert(!draw25((DWORD)actor,0,5));
 float error[3]={.1f,.2f,0},a[3]={0},b[3]={0,5,0};
 smooth25(error,a,b,.01f);assert(!error[0]&&!error[1]);
 error[1]=.2f;smooth25(error,a,a,.25f);assert(!error[1]);
 puts("OK LAN host/client, local, AI, disconnect, 2-8 humans, non-LAN, resets");

 // Reconcile at 15 Hz. Feed the filter only the correction, not the
 // integrated position change between packets. Same data at three rates.
 for(int hz=30;hz<=120;hz*=2){
  float dt=1.f/hz,raw=0,display=0,maxRaw=0,maxDraw=0,sum=0,total=0,e[3]={0};
  float x=0,xprev=0;
  for(int n=0;n<4*hz;n++){
   float t=n*dt,v=48-8*t;
   x+=v*dt;
   float before[]={x,raw,0},after[]={x,raw,0};
   if(n%(hz/15)==0){
    int packet=n/(hz/15);
    if(packet%10==3){after[1]+=.3f;after[0]-=.45f;}
    if(packet%10==4){after[1]-=.3f;after[0]+=.45f;}
   }
   smooth25(e,before,after,dt);
   float y=after[1]+e[1];
   maxRaw=fmaxf(maxRaw,fabsf(after[1]-raw));
   maxDraw=fmaxf(maxDraw,fabsf(y-display));
   sum+=(y-display)*(y-display);total+=(after[1]-raw)*(after[1]-raw);
   x=after[0];assert(x+e[0]>xprev);xprev=x+e[0];raw=after[1];display=y;
  }
  printf("%d Hz peak %.4f -> %.4f m, RMS ratio %.3f\n",hz,maxRaw,maxDraw,sqrtf(sum/total));
  assert(maxDraw<.12f&&sum<.35f*total);
  // A real jump changes the physics position, without a network correction.
  float zero[3]={0};
  for(int n=0;n<=hz;n++){
   float t=n*dt,b[]={0,4.9f*t*(1-t),0};
   smooth25(zero,b,b,dt);
   assert(zero[0]==0&&zero[1]==0&&zero[2]==0);
  }
 }
}

