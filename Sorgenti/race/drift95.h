// Race 25.95. Logical seat numbers, never scene pointers, cross the LAN.
// Drift and Relay are mutually exclusive. Reuse the 20 bytes per seat so
// that the datagram size and the legacy modes' ABI stay unchanged.
typedef struct { DWORD seed,points,millis,laps,state; } Mark95;
_Static_assert(sizeof(Mark95)==sizeof(Ghost97),"Drift wire size");
typedef struct {DWORD slot,props,points,millis,laps,complete;} Update95;
typedef struct {
 unsigned on,count,laps,seat,humans,network,finished,show;
 DWORD seed,round,humansDone,stamp;
 Mark95 marks[8]; BYTE *props[8]; Stand87 board;
 char tags[8][24];
} Drift95;
static Drift95 drift95;
#ifndef LAB
// Stable access for the localized results list regardless of compiler layout.
__declspec(dllexport) void *__cdecl DriftBoard2597(unsigned bytes){
 return bytes==sizeof drift95?&drift95:NULL;
}
#endif
static int usable95(Mark95 m,unsigned laps,DWORD seed){
 return m.seed==seed&&m.points<=99999999&&m.laps<=laps&&m.state<=1&&
   (m.state==1)==(m.laps==laps)&&m.millis<=86400000;
}
static void accept95(unsigned k,Mark95 m){
 Drift95 *d=&drift95;
 if(k>=d->count||!usable95(m,d->laps,d->seed))return;
 Mark95 *prev=d->marks+k;
 if(prev->state||prev->laps>m.laps||prev->millis>m.millis)return;
 *prev=m;
}
static int ahead95(unsigned a,unsigned b){
 Mark95 x=drift95.marks[a],y=drift95.marks[b];
 if((x.state==2)!=(y.state==2))return y.state==2;
 if(x.points!=y.points)return x.points>y.points;
 if(x.state!=y.state)return x.state==1;
 if(x.millis!=y.millis&&x.state==1)return x.millis<y.millis;
 return a<b;
}
static void order95(DWORD now,unsigned departed){
 Drift95 *d=&drift95;
 if(!d->on||d->board.done)return;
 Stand87 next={.seed=d->seed,.round=d->round,.count=d->count};
 unsigned left=0,drivers=0;
 for(unsigned i=0;i<d->count;i++){
  if(departed&(1u<<i))d->marks[i].state=2;
  if(!d->marks[i].state&&i>=d->humans&&d->humansDone&&now-d->humansDone>=30000)
   d->marks[i].state=2;
  if(!d->marks[i].state){left++;if(i<d->humans)drivers++;}
  else if(d->marks[i].state==1)next.arrived|=1u<<i;
 }
 if(!drivers&&!d->humansDone)d->humansDone=now;
 for(unsigned i=0;i<d->count;i++){
  next.rank[i]=1;
  for(unsigned j=0;j<d->count;j++)if(ahead95(j,i))next.rank[i]++;
 }
 next.done=!left;d->board=next;
}
static void begin95(DWORD *opt){
 Drift95 *d=&drift95;*d=(Drift95){0};
 if(!opt||!driftCap95||opt[0]<1||opt[0]>99||opt[1]>6)return;
 if(active&&(!racing||tx.plan.turbo!=4||!tx.plan.seed97||tx.settings.laps!=opt[0]))return;
 d->network=!!active;d->laps=opt[0];d->seat=active?tx.seat:0;
 d->humans=active?tx.humans:2;
 d->count=active?tx.humans+tx.bots:2+opt[1];
 if(d->count<2||d->count>8||d->seat>=d->humans||d->humans>d->count)return;
 d->seed=active?tx.plan.seed97:1;d->round=active?tx.round:0;
 for(unsigned j=0;j<d->count;j++){
  char *tag=d->tags[j];
  if(j>=d->humans)snprintf(tag,24,"BOT %u",j-d->humans+1);
  else if(!active)snprintf(tag,24,"P%u",j+1);
  else{
   const char *name=j==tx.seat?tx.name:!j?rx.name:tx.role==1?guest[j].frame.name:rx.names[j-1];
   if(name[0])snprintf(tag,24,"P%u %.15s",j+1,name);
   else snprintf(tag,24,"P%u",j+1);
  }
 }
 d->on=1;
}
static void apply95(void){
 Drift95 *d=&drift95;
 if(!d->on||!d->board.count)return;
 for(unsigned i=0;i<d->count;i++)if(d->props[i])
  d->props[i][0x12d]=d->board.rank[seat97(i,d->seat)];
}
static int update95(Update95 *u,DWORD now){
 Drift95 *d=&drift95;
 if(!u||!d->on||u->slot>=d->count||d->finished)return 0;
 unsigned k=seat97(u->slot,d->seat);
 d->props[u->slot]=(BYTE*)u->props;
 if(!d->network||owner(k)){
  Mark95 m={d->seed,u->points,u->millis,u->laps,u->complete};
  accept95(k,m);
  if(d->network)memcpy(&tx.ghosts[k],&d->marks[k],sizeof m);
 }
 if(u->slot)return 0;
 if(d->network&&tx.role==2){
  if(rx.round==d->round&&valid87(&rx.board)){
   for(unsigned j=0;j<d->count;j++){
    Mark95 m;memcpy(&m,rx.ghosts+j,sizeof m);
    if(j!=k)accept95(j,m);
   }
   d->board=rx.board;
  }
 }else{
  if(d->network)for(unsigned j=1;j<d->humans;j++){
   Frame *f=&guest[j].frame;
   if(!guest[j].admitted||f->round!=d->round||f->seat!=j||f->plan.seed97!=d->seed)continue;
   Mark95 m;memcpy(&m,f->ghosts+j,sizeof m);
   accept95(j,m);
   memcpy(tx.ghosts+j,&d->marks[j],sizeof m);
  }
  order95(now,d->network?tx.departed:0);
  if(d->network)tx.board=d->board;
 }
 apply95();
 if(!d->board.done)return 0;
 if(!d->stamp)d->stamp=now;
 if(d->network&&tx.role==1&&now-d->stamp<550)return 0;
 d->finished=1;return 1;
}
static void settle95(void){
 Drift95 *d=&drift95;
 if(!d->on||!d->board.done)return;
 apply95();
 DWORD ctx=U(0x52c5d0),n=U(0x785288);
 if(!ctx||!n||n>2)return;
 U(0x78528c)=0;
 for(unsigned i=0;i<n;i++){
  unsigned k=seat97(i,d->seat);
  BYTE ok=(d->board.arrived>>k)&1;
  ((BYTE*)ctx)[0xd66+i]=ok;U(ctx+0xd9c+4*i)=d->board.rank[k];
  if(d->props[i])d->props[i][0x12c]=ok?1:2;
  if(ok&&d->board.rank[k]==1)U(0x78528c)=U(0x785290+i*4);
 }
}
