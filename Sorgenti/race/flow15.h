/* Only list indices cross the network. Every pointer is resolved locally. */
#ifndef U
#define U(a) (*(DWORD*)(uintptr_t)(a))
#endif
#define CAR 0x52f8b8
#define MODE 0x52fa24
#define TRACK 0x52feb8
static DWORD dataOf(DWORD node){return (node+31)&~15u;}
static DWORD lookup(DWORD list,DWORD index,DWORD node){
 if(list==CAR&&catalog97){
  if(!node&&index>=100&&index<124)return catalog97->node[index-100];
  if(node)for(int k=0;k<24;k++)if(catalog97->node[k]==node)return 100+k;
 }
 DWORD root=U(list);if(!root)return 0;
 DWORD p=U(root+8);
 for(DWORD i=1;p&&i<=512;i++,p=U(p+12)){
  if(node&&node==p)return i;
  if(!node&&i==index)return p;
 }return 0;
}
static int validLaps(DWORD mode,DWORD laps){
 DWORD node=lookup(MODE,mode,0);if(!node||!laps)return 0;
 DWORD rule=dataOf(node);
 if(U(rule+0x7c)!=3||U(rule+0x80)!=6)return 1;
 return tx.humans+tx.bots>=3&&laps<=4;
}
static DWORD group(DWORD index){
 if(index>=100&&index<124&&catalog97)return catalog97->category[index-100];
 DWORD p=lookup(CAR,index,0);return p?U(dataOf(p)+0x140):0;
}
static void putChoice(DWORD table,int i,DWORD key,DWORD value){
 DWORD p=table+8+80*i;U(p)=key;U(p+4)=2;U(p+76)=value;U(table+4)=i+1;
}
static int mapMemory(void){
 DWORD tag;SIZE_T n;
 return ReadProcessMemory(GetCurrentProcess(),(void*)(raceBase+0x13cc),&tag,4,&n)&&n==4&&tag==0x314d4150;
}
static DWORD palette(DWORD model,DWORD wanted,DWORD random){
 DWORD node=lookup(CAR,model,0);if(!node)return 0;
 DWORD car=dataOf(node),n=*(BYTE*)(car+0x22);
 if(!n||n>13)return 0;
 if(!random)for(DWORD i=0;i<n;i++)if(U(car+0x4c+20*i)==wanted)return wanted;
 return U(car+0x4c+20*(random%n));
}
static void publish97(Plan *p){
 U(raceBase+0x9008)=p->course97&&p->course97<=26?raceBase+0x8900+64*(p->course97-1):0;
 U(raceBase+0x9034)=p->turbo;
}
static DWORD selected97(DWORD model){
 if(model>=100&&model<124&&catalog97)return catalog97->paint[model-100];
 return palette(model,selectedPaint,0);
}
static void applyPaint(Plan *p){
 // The first user sets the base texture. Keep all distinct choices in
 // Plan for the per-driver visual loader (201), including bot slots.
 DWORD seen97=0;
 if(catalog97)memset(catalog97->paint,0,24); // same default on unselected relay reserves
 for(unsigned j=0;catalog97&&j<tx.humans+tx.bots;j++){
  unsigned k=p->cars[j]-100;
  if(k>=24||(seen97&(1u<<k)))continue;
  seen97|=1u<<k;
  catalog97->paint[k]=p->paint[j]<catalog97->colors[k]?p->paint[j]:0;
 }
 DWORD ctx=U(0x52c5d0);if(!ctx)return;
 DWORD a=tx.role==1?0:tx.seat,b=tx.role==1?1:0;
 U(ctx+0xc08)=palette(p->cars[a],p->paint[a],0);
 U(ctx+0xc0c)=palette(p->cars[b],p->paint[b],0);
}
static int roster(Plan *p){
 DWORD pool[536],n=0,g=group(p->cars[0]),seed=tx.id;
 if(!g||g>6)return 0;
 for(DWORD i=1;i<=512&&lookup(CAR,i,0);i++)if(group(i)==g)pool[n++]=i;
 for(DWORD i=100;catalog97&&i<124;i++)if(lookup(CAR,i,0)&&group(i)==g)pool[n++]=i;
 if(!n)return 0;
 DWORD left=n;
 p->turbo=p->key==5?selectedBoost:0;p->seed97=(tx.id^(tx.round*2654435761u))|1;p->expert=tx.settings.diff==3&&(U((raceBase+0x1f24))==1);p->showMap=mapChoice; p->reverse=U((raceBase+0x1f08))&1;
 for(int k=0;k<tx.humans;k++)if(p->cars[k]<100)p->paint[k]=palette(p->cars[k],p->paint[k],0);
 DWORD colorSeed=tx.id^(tx.round*2654435761u);
 for(int i=0;i<tx.bots;i++){
  DWORD model=p->cars[i%tx.humans];
  if(tx.settings.field==1&&g!=5){
   if(!left)left=n;
   seed=1664525u*seed+1013904223u;
   DWORD k=seed%left;model=pool[k];pool[k]=pool[--left];pool[left]=model;
  }
  p->cars[tx.humans+i]=model;
  colorSeed=colorSeed*1664525u+1013904223u;
  p->paint[tx.humans+i]=model>=100?0:palette(model,0,(colorSeed>>8)|0x1000000);
 }
 return 1;
}
static int complete(Plan *p){
 if(!lookup(TRACK,p->track,0)||!p->cars[0]||p->course97>26||!p->seed97||
    (p->turbo&&p->key!=5)||(p->turbo!=0&&p->turbo!=1&&p->turbo!=3))return 0;
 for(DWORD i=0;i<tx.humans+tx.bots;i++)if(!lookup(CAR,p->cars[i],0))return 0;
 DWORD g=group(p->cars[0]);if(!g||g>6)return 0;
 for(int i=1;i<tx.humans+tx.bots;i++)if(group(p->cars[i])!=g)return 0;
 return 1;
}
// The network grid always uses the two native seats. Refresh the
// cached guest car after any changes during vehicle selection.
static int nativeGrid221(Plan *p){
 if(!enoughDrivers225())return 0;
 DWORD ctx=U(0x52c5d0);
 if(tx.role!=1||!ctx||!U(ctx+0x70))return 1;
 if(U(ctx+0x58)==2){
  // The first guest may have arrived after the host selected the car.
  for(DWORD node=U(U(ctx+0x70)+8),i=0;node&&i<8;node=U(node+12),i++){
   DWORD e=dataOf(node);
   if(U(e+16)==1&&U(e+4)==4){
    U(e)=dataOf(lookup(CAR,p->cars[1],0));
    U(e+0x24)=palette(p->cars[1],p->paint[1],0);break;
   }
  }
 }
 return 1;
}
static void grid(DWORD context,Plan *p){
 DWORD list=U(context+0x70);if(!list||!complete(p))return;
 DWORD node=U(list+8);
 for(int i=0;node&&i<8;i++,node=U(node+12)){
  DWORD entry=dataOf(node),j=U(entry+16);
  if(j<2||j>=tx.humans+tx.bots||U(entry+4)!=1)continue;
  if(tx.role==2&&j==tx.seat)j=1;
  U(entry)=dataOf(lookup(CAR,p->cars[j],0));U(entry+0x24)=palette(p->cars[j],p->paint[j],0);
 }
 logmsg("grid-applied");
}
// Read again at Start: a guest can join while the host selects track or laps.
static int selections100(Plan *p){
 DWORD chosen=p->cars[0];
 if(!enoughDrivers225()||returnCars100||!chosen||!group(chosen))return 0;
 for(unsigned j=1;j<tx.humans;j++){
  Frame *f=&guest[j].frame;Plan *q=&f->plan;
  if(!guest[j].admitted||f->seat!=j||f->round!=tx.round||q->stage!=1||q->cars[0]!=chosen||
     !q->cars[j]||group(q->cars[j])!=group(chosen))return 0;
  p->cars[j]=q->cars[j];p->paint[j]=p->cars[j]>=100?q->paint[j]:palette(p->cars[j],q->paint[j],0);
 }
 for(unsigned i=tx.humans;i<8;i++)p->cars[i]=p->paint[i]=0;
 return 1;
}
static int step(int module,int status,DWORD table){
 Plan *p=tx.role==1?&tx.plan:&rx.plan;
 int host=tx.role==1;
 if(!table||U(table)!=module||status==3)return status;
 if(module!=1&&module!=21&&module!=43&&module!=37)return status;
 static int prev=-1;
 if(prev!=module*10+status){prev=module*10+status;char s[90];sprintf(s,"screen=%d state=%d stage=%lu",module,status,p->stage);logmsg(s);}
 if(status==1)return 1;
 if(status!=4&&status!=2)return status;
 if(!linked||(host&&!enoughDrivers225()))return 4;
 if(tx.retry==2){
  if(p->stage<3||!complete(p))return 4;
  if(module==21){
   DWORD choice=lookup(MODE,p->mode,0);
   if(!choice||(p->key!=5&&p->key!=34))return 4;
   putChoice(table,0,p->key,choice);return 2;
  }
  if(module==1){
   applyPaint(p);putChoice(table,0,1,lookup(CAR,p->cars[host?0:tx.seat],0));
   putChoice(table,1,2,lookup(CAR,p->cars[host&&tx.humans>1?1:0],0));return 2;
  }
  if(module==43){publish97(p);putChoice(table,0,53,lookup(TRACK,p->track,0));return 2;}
  if(module==37&&host){
   Options o=tx.settings;
   if((p->turbo==3&&o.laps!=3)||!validLaps(p->mode,o.laps)||!U(0x52cb7c)||o.laps>U(U(0x52cb7c)+0x84)||o.diff>U(0x77f8f0)||o.bots!=extras())return 4;
   putChoice(table,0,39,o.laps);putChoice(table,1,40,o.bots);putChoice(table,2,41,o.field);putChoice(table,3,26,o.diff);
   status=2;
  }
 }
 if(module==21){
  if(host){
   if(status==2&&U(table+4)==1){
    DWORD key=U(table+8),index=lookup(MODE,0,U(table+84));
    if((key!=5&&key!=34)||!index){logmsg("mode-unmapped");return 4;}
    DWORD rule=dataOf(U(table+84));
    if(tx.humans+tx.bots<3&&U(rule+0x7c)==3&&U(rule+0x80)==6){
     logmsg("elimination-min-three");say("invalid",NULL);return 4;
    }
    p->mode=index;p->key=key;
   }return status;
  }
  DWORD choice=lookup(MODE,p->mode,0);
  if(!choice||(p->key!=5&&p->key!=34))return 4;
  putChoice(table,0,p->key,choice);return 2;
 }
 if(module==1){
  if(status!=2||!confirmed||!U(table+4))return 4;
  DWORD chosen=lookup(CAR,0,U(table+84));
  if(!chosen)return 4;
  if(!tx.plan.stage){char buf[96];sprintf(buf,"confirmed model=%lu group=%lu",chosen,group(chosen));logmsg(buf);}
  if(host){
   if(!p->stage){p->cars[0]=chosen;p->paint[0]=selected97(chosen);p->stage=1;logmsg("host-car");}
   if(!selections100(p))return 4;
   p->stage=2;
  }else{
   if(group(chosen)!=group(p->cars[0]))return 4;
   if(!tx.plan.stage){tx.plan.stage=1;tx.plan.cars[0]=p->cars[0];tx.plan.cars[tx.seat]=chosen;tx.plan.paint[tx.seat]=selected97(chosen);logmsg("client-car");}
   if(p->stage<3||p->cars[tx.seat]!=chosen||!complete(p))return 4;
  }
  applyPaint(p);putChoice(table,0,1,lookup(CAR,p->cars[host?0:tx.seat],0));
  putChoice(table,1,2,lookup(CAR,p->cars[host&&tx.humans>1?1:0],0));return 2;
 }
 if(module==43){
  if(host){
   if(status==2){DWORD ptr=U(raceBase+0x9008),delta=ptr-(raceBase+0x8900);
   p->course97=catalog97&&delta<26*64&&!(delta&63)?1+delta/64:0;
   p->track=lookup(TRACK,0,U(table+84));if(!p->track)return 4;}
   return status;
  }
  if(p->stage<3||!complete(p))return 4;
  publish97(p);putChoice(table,0,53,lookup(TRACK,p->track,0));return 2;
 }
 if(host){
  if(status!=2)return status;
  if(p->stage==2){
   if(!committing100||!tx.settings.laps||!roster(p)||!complete(p)){committing100=0;return 4;}
   p->stage=3;logmsg("waiting-grid-ack");
  }
  for(int j=1;j<tx.humans;j++){
   if(retired100(j))continue;
   Frame *v=&guest[j].frame;
   if(v->round!=tx.round||v->plan.stage!=4||memcmp(v->plan.cars,p->cars,sizeof p->cars)||memcmp(v->plan.paint,p->paint,sizeof p->paint)||v->plan.turbo!=p->turbo||v->plan.expert!=p->expert||v->plan.reverse!=p->reverse||v->plan.showMap!=p->showMap||v->plan.course97!=p->course97||v->plan.seed97!=p->seed97||v->plan.track!=p->track||memcmp(&v->settings,&tx.settings,sizeof tx.settings))return 4;
  }
  p->stage=4;logmsg("start-host");return 2;
 }
 Options o=rx.settings;
 if(p->stage<3||!complete(p)||!o.laps||o.laps>99||o.bots!=extras()||o.field<1||o.field>2||!o.diff||o.diff>3)return 4;
 if((p->turbo==3&&o.laps!=3)||!validLaps(p->mode,o.laps)||!U(0x52cb7c)||o.laps>U(U(0x52cb7c)+0x84)||o.diff>U(0x77f8f0))return 4;
 tx.plan=*p;tx.plan.stage=4;tx.settings=o;
 if(p->stage!=4)return 4;
 putChoice(table,0,39,o.laps);putChoice(table,1,40,o.bots);putChoice(table,2,41,o.field);putChoice(table,3,26,o.diff);
 logmsg("start-client");say("start",NULL);return 2;
}


