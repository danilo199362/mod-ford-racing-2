// FR2 2004: local slot 0, remote human slots [1,players), bots after them.
// Never use lobby capacity to classify cars in the live grid.
typedef struct { DWORD seed,seat,players,total; } Room97;
typedef struct { DWORD pad[2]; float m[16],camera[4]; } Display25;
typedef struct {
 DWORD actor,car,body;
 float error[3];
 Display25 display;
} View25;
static View25 views25[8];
static Room97 room;
static int remote25(unsigned j){
 return j>0 && j<room.players && room.players<=room.total && room.total<=8 && room.seat<room.players;
}
static void smooth25(float *error,const float *before,const float *after,float dt){
 float d[3],dist=0;
 for(int k=0;k<3;k++){
  d[k]=after[k]-before[k];
  dist+=d[k]*d[k];
 }
 // Discard history after stalls, respawns and large realignments.
 if(!(dt>0&&dt<=.10f&&dist<9.f)){
  memset(error,0,12);return;
 }
 // Shorter horizontal settling keeps the visible car close to its
 // collision volume. The vertical component has its own smaller bound.
 float h=expf(-dt/.045f),v=expf(-dt/.075f);
 for(int k=0;k<3;k++)error[k]=(error[k]-d[k])*(k==1?v:h);
 float r=error[0]*error[0]+error[2]*error[2];
 if(r>.36f){
  float scale=.6f/sqrtf(r);
  error[0]*=scale;error[2]*=scale;
 }
 error[1]=fmaxf(-.38f,fminf(.38f,error[1]));
}

static int (__cdecl *baseEvent)(int,void *);
static DWORD *departed;
static int __cdecl event25(int action,void *entity){
 if(action==30||action==31||action==0||action==7){
  memset(views25,0,sizeof views25);
  room=(Room97){0};
 }
 if(action==30){
  int result=baseEvent(action,entity);
  if(entity&&baseEvent(57,NULL))baseEvent(196,&room);
  return result;
 }
 if(action!=9||!room.players||!entity)return baseEvent(action,entity);
 BYTE *props=((BYTE**)entity)[1];
 BYTE *w=props?*(BYTE**)(props+0xc8):NULL;
 BYTE *body=w?*(BYTE**)w:NULL;
 unsigned j=body?*body:8;
 if(!remote25(j)||U(0x78e7c0+j*0x14c)!=(DWORD)body)return baseEvent(action,entity);
 float xyz[3];
 memcpy(xyz,body+0x5e8,sizeof xyz);
 int result=baseEvent(action,entity);
 View25 *v=&views25[j];
 DWORD actor=U(props+0xcc),car=U(props+0x134);
 if(!actor||!car||(*departed&(1u<<j))||U(0x78e7c0+j*0x14c)!=(DWORD)body){
  *v=(View25){0};return result;
 }
 if(v->actor!=actor||v->body!=(DWORD)body||v->car!=car)
  *v=(View25){.actor=actor,.car=car,.body=(DWORD)body};
 smooth25(v->error,xyz,(float*)(body+0x5e8),DT25);
 return result;
}
// Scratch pose only. No changes to the game matrix, physics, or transmitted state.
static DWORD __cdecl draw25(DWORD actor,DWORD level,DWORD count){
 if(!actor||count!=5||level>=4||!remote25(1))return 0;
 for(unsigned j=1;j<room.players;j++){
  View25 *v=&views25[j];
  if(v->actor!=actor||(*departed&(1u<<j))||U(0x78e7c0+j*0x14c)!=v->body)continue;
  float *e=v->error;
  if(fabsf(e[0])+fabsf(e[1])+fabsf(e[2])<.0005f)return 0;
  Display25 *out=&v->display;
  memcpy(out->m,(void*)(actor+8),64);
  for(unsigned k=0;k<3;k++)out->m[12+k]+=e[k];
  return (DWORD)out;
 }
 return 0;
}
