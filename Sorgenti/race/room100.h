/* Called under the network lock. guest[] holds transport identities. Only
   confirmed guests occupy the compact prefix used by the game. From grid
   publication to results that prefix is immutable, even across a reconnect. */
static int frozen100(void){return racing||tx.plan.stage>=3||committing100;}
static int retired100(unsigned j){return j<8&&(tx.departed&(1u<<j));}
// The connected count includes waiting spectators. Only the host and a
// confirmed guest on this grid can satisfy the minimum. Called under lock.
static int enoughDrivers225(void){
 if(tx.role==1&&tx.humans==1&&tx.bots>=1&&tx.capacity>=2&&tx.capacity+tx.bots<=8)return 1;
 if(tx.humans<2||tx.humans>tx.capacity||tx.capacity>8)return 0;
 if(tx.role==2)return tx.seat>0&&tx.seat<tx.humans;
 if(tx.role!=1)return 0;
 for(unsigned j=1;j<tx.humans;j++)
  if(guest[j].admitted&&!retired100(j)&&guest[j].frame.id&&guest[j].frame.echo==tx.id)return 1;
 return 0;
}
static int canAdvance225(void){return linked&&rx.ready&&enoughDrivers225();}
static int sameGrid100(void){
 if(!enoughDrivers225())return 0;
 if(tx.departed||tx.count!=tx.humans)return 0;
 for(unsigned j=1;j<tx.humans;j++)if(!guest[j].admitted)return 0;
 return 1;
}
static void compact100(void){
 if(frozen100())return;
 unsigned n=1;
 for(unsigned j=1;j<tx.capacity;j++){
  if(!guest[j].frame.id||guest[j].frame.echo!=tx.id)continue;
  if(closed81()&&!guest[j].admitted)continue;
  if(j!=n){Guest tmp=guest[n];guest[n]=guest[j];guest[j]=tmp;}
  if(!guest[n].chatInit){guest[n].chatInit=1;guest[n].chatAck=chat92.last;guest[n].chatSent=GetTickCount()-500;}
  guest[n++].admitted=1;
 }
 tx.humans=n;
}
static void leave100(unsigned j){
 if(guest[j].admitted){
  if(frozen100()){
   tx.departed|=1u<<j;
   rx.mask&=~(1u<<j);rx.boost[j]=0;poseTime[j]=seen[j]=0;
   memset(&rx.ghosts[j],0,sizeof rx.ghosts[j]);
   logmsg("driver-retired");
  }else if(j==1&&tx.plan.stage==2){
   // FR2 caches the first remote car separately before opening the track menu.
   returnCars100=1;
  }
 }
 memset(&guest[j],0,sizeof guest[j]);
}
static void hostFrame100(Frame *v,struct sockaddr_in a,DWORD now){
 if(v->echo&&v->echo!=tx.id)return;
 unsigned slot=0,freeSeat=0;
 for(unsigned j=1;j<tx.capacity;j++){
  Guest *g=guest+j;
  if(!g->frame.id&&!freeSeat&&(!closed81()||j>=tx.humans))freeSeat=j;
  if(g->frame.id==v->id&&g->addr.sin_addr.s_addr==a.sin_addr.s_addr&&g->addr.sin_port==a.sin_port)slot=j;
 }
 if(!slot){
  unsigned seconds=cooldown81(a.sin_addr.s_addr,v->token,now);
  if(seconds){reject81(v,&a,seconds);return;}
  if(!freeSeat||v->echo||v->mask||v->poses||v->bye)return;
  slot=freeSeat;
 }
 Guest *g=guest+slot;
 if(g->frame.id&&(LONG)(v->seq-g->frame.seq)<=0)return;
 if(g->frame.echo&&!v->echo)return;
 if(v->bye){if(v->echo==tx.id)leave100(slot);return;}
 // A previous race can still be draining when the host reorders seats.
 if(v->round!=tx.round){v->mask=v->poses=0;}
 if((v->mask||v->poses)&&(!g->admitted||v->seat!=slot||((v->mask|v->poses)&~(1u<<slot))))return;
 receivedPackets++;g->frame=*v;g->addr=a;g->last=now;
}
static void hostTick100(DWORD now){
 tx.count=1;rx.ready=1;rx.mask=0;last=now;
 for(unsigned j=1;j<tx.capacity;j++){
  Guest *g=guest+j;
  if(!g->frame.id)continue;
  if(now-g->last>(active?5000u:1500u)){leave100(j);continue;}
  if(g->frame.echo==tx.id)tx.count++;
 }
 compact100();
 for(unsigned j=1;j<tx.humans;j++){
  Guest *g=guest+j;Frame *v=&g->frame;
  if(!g->admitted||retired100(j))continue;
  if(!v->ready||v->seat!=j)rx.ready=0;
  if(v->round==tx.round&&v->seat==j&&!v->stop&&now-g->last<180&&(v->mask&(1u<<j))){
   rx.boost[j]=v->boost[j]&1;rx.ghosts[j]=v->ghosts[j];memcpy(rx.cmd[j],v->cmd[j],7);memcpy(rx.axis[j],v->axis[j],12);rx.mask|=1<<j;
  }
 }
 // Losing the last guest never destroys the host's room.
 linked=active||tx.humans>=2||tx.bots>0;rx.ready&=linked;
}
static void clientFrame100(Frame *v,struct sockaddr_in a,DWORD now){
 if(v->bye&&v->excluded&&v->excluded<=30&&v->echo==tx.id&&v->token==tx.token&&
    peer.sin_addr.s_addr==a.sin_addr.s_addr&&peer.sin_port==a.sin_port&&(!rx.id||v->id==rx.id)){
   if(!denied81){denied81=1;blocked81=now+1000u*v->excluded;logmsg("removed-by-host");}
   linked=0;tx.ready=0;return;
 }
 if(denied81)return;
 if(v->echo!=tx.id||peer.sin_addr.s_addr!=a.sin_addr.s_addr||peer.sin_port!=a.sin_port||
    v->capacity<2||v->capacity>8||v->capacity+v->bots>8||!v->humans||v->humans>v->capacity||
    v->seat>=v->humans||v->count>v->capacity||v->departed>=1u<<v->humans||(v->departed&1)||
    (v->departed&(1u<<v->seat))||v->plan.stage>4||v->bye)return;
 if(rx.id&&(v->id!=rx.id||(LONG)(v->seq-rx.seq)<=0))return;
 if(active&&(!v->seat||v->bots!=tx.bots||v->capacity!=tx.capacity))return;
 if(active&&racing&&v->round==tx.round&&(v->humans!=tx.humans||v->seat!=tx.seat))return;
 receivedPackets++;rx=*v;tx.echo=v->id;last=now;tx.count=v->count;tx.capacity=v->capacity;
 linked=1;
 // Do not change the local-to-network mapping while finishing a previous race.
 if(!racing||v->round==tx.round){
  if(!racing&&tx.seat&&tx.seat!=v->seat&&tx.plan.stage==1){
   tx.plan.cars[v->seat]=tx.plan.cars[tx.seat];tx.plan.paint[v->seat]=tx.plan.paint[tx.seat];
   tx.plan.cars[tx.seat]=tx.plan.paint[tx.seat]=0;
  }
  tx.seat=v->seat;tx.humans=v->humans;tx.bots=v->bots;tx.departed=v->departed;
 }
}
static int canChoose100(void){
 return linked&&tx.seat&&rx.ready&&!rx.stop&&(rx.plan.stage==1||rx.plan.stage==2);
}
static void sendRoom100(void){
 for(unsigned j=1;j<tx.capacity;j++)if(guest[j].frame.id){
  Frame out=tx;if(!racing||ended)roster81(&out);out.echo=guest[j].frame.id;out.ready=tx.ready&&rx.ready;
  if(!guest[j].admitted){
   // No controls, poses, choices or valid grid seat for waiting peers.
   out=(Frame){.magic=MAGIC,.id=tx.id,.echo=out.echo,.seq=tx.seq,.role=1,
    .round=tx.round,.count=tx.count,.capacity=tx.capacity,.humans=tx.humans,
    .bots=tx.bots,.busy=guest[j].frame.echo==tx.id&&closed81()};
  }else{
   out.seat=j;
   for(unsigned k=1;k<tx.humans;k++)if(k!=j&&(rx.mask&(1<<k))){
    out.boost[k]=rx.boost[k];if(tx.plan.turbo!=4)out.ghosts[k]=rx.ghosts[k];memcpy(out.cmd[k],rx.cmd[k],7);memcpy(out.axis[k],rx.axis[k],12);out.mask|=1<<k;
   }
  }
  if(transmit93(&out,&guest[j].addr,guest+j)==SOCKET_ERROR)sendErrors++;
 }
}
