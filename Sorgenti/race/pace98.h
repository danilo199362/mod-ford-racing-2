/* Bot pace for FR2 PC 2004. All speeds below are horizontal m/s.
   Samples contain values, never borrowed car or scene pointers. */
typedef struct {
 float x,z,vx,vz,speed,pos,accel,clean,run,top;
 DWORD stamp,model;
 int valid;
 float best[128];
 float rolling,rough,air,steady;
 int dirt;
 float trail,effort;
} Driver98;
static Driver98 drivers98[8];
typedef struct {float gap; DWORD stamp; int valid;} Pair99;
static Pair99 pairs99[8][8];
typedef struct {float start,elapsed,pressure,age; DWORD stamp; int valid;} Catch260;
static Catch260 catch260[8][8];
typedef struct {
 DWORD stamp,model,driver;
 float start,last,elapsed,gain,weight,stalled;
 int valid,sampled;
} Follow262;
static Follow262 follow262[8][8];
static void resetPace98(void){
 memset(follow262,0,sizeof follow262);
 memset(drivers98,0,sizeof drivers98);
 memset(catch260,0,sizeof catch260);
 memset(pairs99,0,sizeof pairs99);
}
static float clip98(float x,float low,float high){return fminf(high,fmaxf(low,x));}
static float wrap98(float x){return x>.5f?x-1:x<-.5f?x+1:x;}
// In field races, a gap growing past half a lap must not change sign.
// A new Duel or Drafting rival has an independent, short initial lead.
static float gap99(unsigned bot,unsigned human,int mode,float delta,float length,DWORD now){
 float g=wrap98(delta)*length;
 if(mode!=3&&mode!=5)return g;
 Pair99 *pair=&pairs99[bot][human];
 if(pair->valid&&now-pair->stamp<500){
  float unwrapped=g+roundf((pair->gap-g)/length)*length;
  if(fabsf(unwrapped-pair->gap)<120)g=unwrapped;
 }
 *pair=(Pair99){g,now,1};
 return g;
}
static float fraction98(int level,int mode,float gap,float pos,float length,float seconds){
 // Continuous transition through a pass. At five metres behind, no handicap.
 static const float gapM[]={-5,0,5,20,50,100,150};
 static const float target[2][7]={{1,.96f,.95f,.94f,.92f,.90f,.88f},
                                 {1,.99f,.98f,.97f,.95f,.94f,.93f}};
 if(gap<=-5)return 1;
 const float *row=target[level-2];
 int i=1;
 while(i<6&&gap>gapM[i])i++;
 float t=clip98((gap-gapM[i-1])/(gapM[i]-gapM[i-1]),0,1);
 float f=row[i-1]+t*(row[i]-row[i-1]);
 float leadWeight=clip98(gap/50,0,1);
 if(mode==3)f-=.012f*leadWeight;
 if(mode==8&&gap>0){
  // Leave room to complete the pass before the next finish line.
  float remaining=fmaxf(300,(1-pos)*length);
  f=fminf(f,1-clip98(1.20f*gap/remaining,0,level==3?.10f:.15f));
 }
 if(mode==1){
  float urgent=seconds>0?clip98((25-seconds)/20,0,1):0;
  f-=(.02f+.02f*urgent)*leadWeight;
 }
 return f;
}
static void observe98(Driver98 *h,DWORD model,float top,float pos,float x,float z,
                      float vx,float vz,float gas,float dt,DWORD now,float length){
 float speed=sqrtf(vx*vx+vz*vz);
 if(!h->valid||h->model!=model||now-h->stamp>500||
    fabsf(wrap98(pos-h->pos))*length>40+speed*dt){
  memset(h,0,sizeof *h);
  h->speed=speed;
 }
 float a=(speed-h->speed)/dt;
 int forward=h->valid&&wrap98(pos-h->pos)>=-.00002f&&
             vx*h->vx+vz*h->vz>.85f*speed*h->speed;
 // Retain a realistic cruising reference over crests and short throttle
 // lifts. Ignore changes of heading during a spin and standing starts.
 if(!forward||speed<9){
  h->effort=0;h->trail=0;
 }else if(gas>=.70f&&a> -12){
  h->effort=fminf(1,h->effort+dt*1.6f);
  if(!h->trail)h->trail=speed;
  else h->trail+=clip98(dt*.65f,0,1)*clip98(speed-h->trail,-8,12);
 }else{
  h->effort=fmaxf(0,h->effort-dt*1.35f);
  if(!h->effort)h->trail=0;
 }
 float along=wrap98(pos-h->pos)*length;
 if(h->valid&&gas>=.90f&&speed>9&&a>-5&&along>=-.05f&&
    vx*h->vx+vz*h->vz>.90f*speed*h->speed){
  h->clean=fminf(1,h->clean+dt);
  h->run+=fmaxf(0,along);
 }else h->clean=0;
 h->accel+=clip98(dt*4,0,1)*(clip98(a,-6,9)-h->accel);
 h->x=x;h->z=z;h->vx=vx;h->vz=vz;h->speed=speed;h->pos=pos;
 h->model=model;h->stamp=now;h->top=top;h->valid=1;
 // Ignore standing starts, coasting and the recovery from a spin.
 if(h->clean>.35f&&h->run>180&&speed>.52f*top){
  int bin=(int)(pos*128)&127;
  h->best[bin]=fmaxf(h->best[bin],speed);
 }
}
// A bounded running estimate survives the brief loss of gas or contact
// at a crest. Never learn a spin or a slow restart as the player's pace.
static void terrain99(Driver98 *h,int dirt,int airborne,float gas,float dt){
 h->dirt=dirt;
 h->air=airborne?h->air+dt:0;
 h->rough=h->air>.10f?1:fmaxf(0,h->rough-dt/7);
 if(h->clean>.25f&&!airborne&&h->speed>.4f*h->top){
  if(h->rolling==0)h->rolling=h->speed;
  else h->rolling+=clip98(dt*.5f,0,1)*(h->speed-h->rolling);
 }
 if(gas<.60f||h->speed<9||h->accel< -4)h->steady=0;
 else if(h->clean>.20f)h->steady=1;
 else h->steady=fmaxf(0,h->steady-dt*3);
}
static float far99(const Driver98 *h,int mode,float gap){
 float onset=mode==3?150.f-50.f*(h->dirt?1.f:h->rough):150.f;
 float t=clip98((gap-onset)/(350.f-onset),0,1);
 return t*(2-t);
}
// Desired closing speed, not an instantaneous velocity overwrite.
static float approach99(float distance){
 float d=fmaxf(distance,0);
 return (.20f*fminf(d,5)+.10f*clip98(d-5,0,45)+.05f*clip98(d-50,0,50))/3.6f;
}
typedef struct {float power,scale;} Adjustment98;
static Adjustment98 limit98(const Driver98 *h,int level,int mode,int turbo,
 float gap,float length,float left,float pos,float top,float x,float z,
 float vx,float vz,float dt,float native){
 float speed=sqrtf(vx*vx+vz*vz);
 float f=fraction98(level,mode,gap,h->pos,length,left);
 float farWeight=far99(h,mode,gap);
 float rough=fmaxf(h->rough,h->dirt?.75f:0);
 f-=farWeight*(.040f+.045f*rough+(mode==3?.025f:0));
 f=fmaxf(f,.75f);
 // Only reduce native output. The engine rebuilds the multiplier every step.
 // Power is not speed. Blend the aerodynamic estimate in at cruising speed.
 float cruising=clip98(speed/top,0,1);
 float weight=1+1.6f*cruising;
 float ceiling=fmaxf(.42f,1-weight*(1-f));
 float power=fminf(native,ceiling);
 float scale=1;
 float close=clip98((32-fabsf(gap))/24,0,1);
 float confidence=clip98((h->clean-.10f)*3,0,1);
 float target=h->top;
 if(!turbo&&speed>8&&h->speed>9){
  float known=h->best[(int)(pos*128)&127];
  // Far ahead, use a previously driven section or a bounded acceleration
  // forecast. Do not copy the player's braking into an unrelated bend.
  float forecast=h->speed+clip98(h->accel,0,7)*clip98(gap/h->speed,0,2.5f);
  float ref=fmaxf(known,forecast);
  if(gap<0&&close<1)ref=fmaxf(ref,h->speed);
  ref+=close*(h->speed-ref);
  float trust=confidence*(close+(1-close)*clip98(h->speed/h->top*2-.55f,0,1));
  if(gap<0)trust*=.55f+.45f*close;
  target+=trust*(ref-target);
  target=fmaxf(target,h->speed*confidence);
  if(farWeight>0&&h->rolling>0){
   float base=fmaxf(.62f*h->top,h->rolling*1.04f);
   float anchor=fmaxf(base,fmaxf(known,h->speed));
   target-=farWeight*(.40f+.50f*rough)*fmaxf(0,target-anchor);
  }
  // Only react to an actual closing car behind, in the same lane.
  float dx=h->x-x,dz=h->z-z;
  float longitudinal=(dx*h->vx+dz*h->vz)/h->speed;
  float side=fabsf(dx*h->vz-dz*h->vx)/h->speed;
  int tail=gap<0&&gap> -15&&longitudinal>0&&longitudinal<15&&side<2.2f&&
           vx*h->vx+vz*h->vz>.93f*speed*h->speed;
  float cap=target*f;
  float controlling=0;
  if(gap<12&&gap> -150&&h->steady>0){
   // Fade in before contact, including an opponent in a parallel lane.
   // Preserve the five metre power rule below the closing speed ceiling.
   controlling=h->steady*clip98((150+gap)/50,0,1)*clip98((12-gap)/6,0,1);
   float approach=h->speed+approach99(-gap);
   if(tail)approach=h->speed-.65f*clip98((13-longitudinal)/8,0,1);
   cap-=controlling*fmaxf(0,cap-approach);
  }
  if(tail&&confidence>.75f&&speed>h->speed)
   cap=fminf(cap,h->speed-.45f*clip98((10-longitudinal)/5,0,1));
  float excess=speed-cap;
  if(excess>0){
   // Bounded coast-down, no change of heading or vertical momentum.
   // Preserve the driver's ability to pass when the human makes an error.
   float urgency=tail?4.5f:2.4f+1.4f*controlling;
   scale=1-fminf(excess,dt*fminf(urgency,excess*(tail?3:1.6f)))/speed;
   power=fminf(power,fmaxf(.42f,ceiling-excess*.095f));
  }
 }
 return (Adjustment98){power,scale};
}
// Measure closure along the racing line, not straight-line distance.
// More help when the lead is holding or growing despite sustained driving.
// Track gaps while airborne, but only apply drag to grounded AI cars.
static float pressure260(Catch260 *c,float gap,float dt,DWORD now,float effort){
 if(gap<=0||effort<=0){*c=(Catch260){0};return 0;}
 if(!c->valid||now-c->stamp>500||fabsf(gap-c->start)>65)
  *c=(Catch260){gap,0,0,0,now,1};
 c->stamp=now;
 c->age=fminf(1,c->age+dt);
 c->elapsed+=dt;
 if(c->elapsed>=.50f){
  float gain=(c->start-gap)/c->elapsed;
  float goal=1.5f+clip98(gap*.045f,0,5);
  float demand=clip98(1-gain/goal,0,1);
  c->pressure+=.4f*(demand-c->pressure);
  c->start=gap;c->elapsed=0;
 }
 return c->pressure;
}
static Adjustment98 trail260(Adjustment98 out,const Driver98 *h,unsigned level,
 unsigned mode,float gap,float pressure,float age,float speed,float dt){
 if(gap<=0||h->effort<=0||h->trail<=0||speed<=8)return out;
 // Don't release the leader a car length before the pass. Ease in when
 // the order changes, then keep the margin until the cars draw level.
 float weight=fmaxf(age,clip98(gap/12,0,1))*h->effort;
 float lead=clip98(gap/100,0,1);
 float extra=.04f*pressure+.035f*h->rough+(mode==3?.035f:0)+(level==2?.025f:0);
 float margin=weight*(.055f+.105f*lead+extra);
 // A crest may cost speed without a throttle lift. Don't match instantaneous
 // braking, or use stale low speeds as the player accelerates away.
 float ref=fmaxf(h->speed,h->trail);
 float cap=ref*(1-margin);
 float excess=speed-cap;
 if(excess>0){
  float drag=fminf(excess*2.6f,4.4f+pressure+lead)*weight;
  out.scale=fminf(out.scale,1-fminf(excess,dt*drag)/speed);
  float cut=weight*clip98(.14f+.19f*lead+.11f*excess+.12f*pressure,0,.72f);
  out.power=fminf(out.power,1-cut);
 }
 return out;
}
// Adaptive follows the racing line for each opponent and each driver.
// weight 0 = game output, 1 = the complete 26.01 Dynamic correction.
// Measure in simulation seconds, using wall time only to discard stale pairs.
static float desired262(const Driver98 *h,int level,int mode,float gap,float length,float seconds){
 float distance=fmaxf(gap,0);
 float speed=clip98(h->speed,12,95);
 float remaining=length*(1-h->pos);
 float rough=fmaxf(h->rough,h->dirt?.65f:0);
 float goal=.55f+fminf(distance/27,3.8f)+rough*(1.6f+fminf(distance/45,2));
 // Leave time to complete the pass, rather than merely draw level.
 if(mode==8||mode==3){
  float available=fmaxf(3,remaining/speed-2);
  goal=fmaxf(goal,(distance+5)/available);
  if(mode==8)goal+=.45f;
 }
 if(mode==1){
  if(seconds>0&&seconds<600)goal=fmaxf(goal,(distance+6)/fmaxf(3,seconds-2));
  goal+=.55f;
 }
 if(h->dirt&&mode==3)goal+=.9f;
 if(level==2)goal*=1.22f;
 return fminf(goal,10);
}
static float update262(Follow262 *a,const Driver98 *h,DWORD model,int level,int mode,
                       float gap,float length,float left,float dt,DWORD now){
 // Retire old measurements on a new rival, respawn or driver change.
 int reset=!a->valid||a->model!=model||a->driver!=h->model||now-a->stamp>500||
           fabsf(gap-a->last)>10+dt*155;
 if(reset){
  *a=(Follow262){.valid=1,.model=model,.driver=h->model,.start=gap,
    .weight=gap>0?clip98(gap/160,0,.65f):0};
 }
 a->stamp=now;
 if(gap<=0){
  // Let a trailing bot run at native pace beyond 30 m. Retain the
  // close-contact protection inside 5 m, fading between those distances.
  a->start=a->last=gap;a->elapsed=a->gain=a->stalled=0;a->sampled=0;
  a->weight=clip98((gap+30)/25,0,1);
  return a->weight;
 }
 if(a->last<=0&&!reset){
  a->start=gap;a->elapsed=a->gain=a->stalled=0;a->sampled=0;
  a->weight=.35f;
 }
 a->last=gap;
 // Don't treat stopping, reversing or a spin as a skill measurement.
 if(h->speed<9||(!h->effort&&!h->steady)){
  a->start=gap;a->elapsed=a->gain=a->stalled=0;a->sampled=0;
  a->weight=fmaxf(0,a->weight-dt*.8f);
  return a->weight;
 }
 a->elapsed+=dt;
 if(a->elapsed>=.40f){
  float gain=clip98((a->start-gap)/a->elapsed,-16,16);
  a->gain=a->sampled?.55f*a->gain+.45f*gain:gain;
  a->sampled=1;a->start=gap;a->elapsed=0;
 }
 if(!a->sampled)return a->weight;
 float goal=desired262(h,level,mode,gap,length,left);
 // Hold a little reserve for a faster pass. Once the driver is gaining
 // enough unaided, remove the correction entirely. No permanent skill rank.
 float shortfall=clip98((goal*1.25f-a->gain)/goal,0,1);
 float range=clip98((gap-4)/65,0,1);
 float need=.26f+.74f*range;
 if(mode==8||mode==1)need=fmaxf(need,.65f);
 if(mode==3)need=fmaxf(need,.45f);
 need=fmaxf(need,clip98((goal-1)/4,0,1));
 if(h->dirt||h->rough>.3f)need=fmaxf(need,.75f);
 if(level==2)need=fminf(1,need+.12f);
 // A small but steadily growing gap should not be ignored either.
 need=fmaxf(need,clip98(-a->gain/4,0,1));
 // Escalate a sustained stalemate, rather than a single slow corner.
 a->stalled=clip98(a->stalled+(a->gain<.35f*goal?dt:-2*dt),0,4);
 need=fmaxf(need,clip98((a->stalled-1)/3,0,1));
 float target=shortfall*need;
 a->weight+=clip98(target-a->weight,-dt*.55f,dt*.90f);
 return a->weight;
}
static Adjustment98 adaptive262(Adjustment98 dyn,float native,float weight){
 if(weight<=0)return (Adjustment98){native,1};
 if(weight>=1)return dyn;
 return (Adjustment98){native-weight*(native-dyn.power),1-weight*(1-dyn.scale)};
}
static int eligible98(unsigned mode,unsigned extra,unsigned level,int hard,int drift){
 return !hard&&!drift&&(level==2||level==3)&&
        (mode==1||mode==3||mode==8||(mode==5&&(extra==0||extra==1||extra==3)));
}
#ifndef PACE98_UNIT
static float value98(DWORD at){DWORD u=U(at);float f;memcpy(&f,&u,4);return f;}
static int dirt99(DWORD model){
 if(U(model+0x140)==3)return 1;
 if(!catalog97)return 0;
 DWORD name=U(raceBase+0x900c);
 if(name<raceBase+0x8900||name>=raceBase+0x8f80||((name-raceBase-0x8900)&63))return 0;
 return !memcmp((void*)name,"ALAS",4)||!memcmp((void*)name,"PAC",3);
}
static int airborne99(DWORD body,float vertical){
 if(fabsf(vertical)>5)return 1;
 BYTE *w=(BYTE*)U(body+0x6d8);
 return w&&!w[0x74]&&!w[0x104+0x74]&&!w[2*0x104+0x74]&&!w[3*0x104+0x74];
}
static void pace98(void *entity){
 if(!entity||!raceBase||(active&&(tx.role!=1||!racing||ended)))return;
 DWORD ctx=U(0x52c5d0),engine=U(0x52cf9c),scene=engine?U(engine+4):0;
 if(!ctx||!scene)return;
 DWORD mode=U(ctx),level=U(scene+0x6c);
 DWORD extra=mode==5?(active?tx.plan.turbo:catalog97?U(raceBase+0x9038):0):0;
 if(!eligible98(mode,extra,level,active?tx.plan.expert:U(raceBase+0x1f28)==mode,
                drift95.on||(catalog97&&U(raceBase+0x9e00))))return;
 DWORD track=U(0x7997a0);
 if(!track)return;
 float length=value98(track+0x48),dt=value98(0x52e810);
 if(!(length>200&&length<100000&&dt>.00001f&&dt<=.10f))return;
 DWORD props=U((DWORD)entity+4),drive=props?U(props+0xc8):0,body=drive?U(drive):0;
 if(!body)return;
 unsigned j=*(BYTE*)body;
 if(j>=8||U(0x78e7c0+j*0x14c)!=body)return;
 unsigned humans=active?tx.humans:U(ctx+0xb80)==3?2:U(ctx+0x58);
 if(!humans&&!active)humans=1;
 if(!humans||humans>7)return;
 DWORD role=U(props+0x114),model=U(props+0x134);
 if(!model)return;
 float top=value98(model+0x14c)*.44704f;
 float pos=value98(props+0x68),x=value98(body+0x5e8),z=value98(body+0x5f0);
 float *v=(float*)(body+0x638);
 if(!(pos>=0&&pos<=1&&top>12&&top<155&&fabsf(x)<100000&&fabsf(z)<100000&&
      fabsf(v[0])<170&&fabsf(v[2])<170&&fabsf(v[1])<80))return;
 DWORD now=GetTickCount();
 if(j<humans){
  if((role==4||((active||j==1)&&role!=1&&role!=2))&&(mode==1||mode==8||*(BYTE*)(props+0x12c)!=1))
  {
   observe98(drivers98+j,model,top,pos,x,z,v[0],v[2],value98(drive+0x30),dt,now,length);
   terrain99(drivers98+j,dirt99(model),airborne99(body,v[1]),value98(drive+0x30),dt);
  }else drivers98[j].valid=0;
  return;
 }
 if(role!=1||((mode==3||mode==5)&&*(BYTE*)(props+0x12c)==1))return;
 int flying=airborne99(body,v[1]);
 if(mode==8&&U(0x7853f0)!=(DWORD)entity)return;
 if(mode==1&&U(0x7851f4)!=(DWORD)entity)return;
 float *power=(float*)(drive+0xf4);
 if(!(*power>.05f&&*power<2))return;
 Driver98 *h=NULL;float gap=0,pressure=0,weight=1;
 float left=mode==1?value98(0x7851dc):0;
 int adaptive=balancedBots98==2;
 for(unsigned i=0;i<humans;i++){
  Driver98 *p=drivers98+i;
  if(!p->valid||now-p->stamp>180)continue;
  if(flying&&!adaptive&&(!p->dirt||extra==1))continue;
  float g=gap99(j,i,mode,pos-p->pos,length,now);
  float push=0;
  if(p->dirt&&extra!=1)push=pressure260(&catch260[j][i],g,dt,now,p->effort);
  float mix=adaptive?update262(&follow262[j][i],p,model,level,mode,g,length,left,dt,now):1;
  if(!h||fabsf(g)<fabsf(gap)){h=p;gap=g;pressure=push;weight=mix;}
 }
 if(!h||flying)return;
 Adjustment98 out=limit98(h,level,mode,extra==1,gap,length,left,
                         pos,top,x,z,v[0],v[2],dt,*power);
 if(h->dirt&&extra!=1&&gap>0)
  out=trail260(out,h,level,mode,gap,pressure,catch260[j][h-drivers98].age,
               sqrtf(v[0]*v[0]+v[2]*v[2]),dt);
 if(adaptive)out=adaptive262(out,*power,weight);
 *power=out.power;
 if(out.scale<1){v[0]*=out.scale;v[2]*=out.scale;}
}
#endif
