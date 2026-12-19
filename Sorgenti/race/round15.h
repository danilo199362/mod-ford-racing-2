/* Each grid is usable once. Never accept cars, commands or acknowledgements from an earlier race. */
static void clearRace(void){
 committing100=returnCars100=0;tx.departed=0;
 memset(tx.boost,0,sizeof tx.boost);memset(rx.boost,0,sizeof rx.boost);
 racing=confirmed=logged=ended=localAligned=0;
 memset(tx.ghosts,0,sizeof tx.ghosts);memset(rx.ghosts,0,sizeof rx.ghosts);memset(&tx.plan,0,sizeof tx.plan);memset(&tx.settings,0,sizeof tx.settings);
 memset(updated,0,sizeof updated);memset(seen,0,sizeof seen);memset(poseTime,0,sizeof poseTime);
 tx.loaded=tx.go=tx.delay=gateAt=releaseAt=0;tx.mask=tx.poses=0;
}
static void finishRound(void){
 if(!racing||ended)return;
 mirror222(0);
 ended=1;tx.stop=1;tx.loaded=tx.go=tx.delay=gateAt=releaseAt=0;tx.mask=tx.poses=0;
 memset(seen,0,sizeof seen);memset(poseTime,0,sizeof poseTime);
 logmsg("end-round");
}
/* Only the host can request a new round from the previous confirmed grid.
   retry=1 closes the old round. retry=2 publishes the new grid. */
static void requestReplay(void){
 if(tx.role==1&&linked&&sameGrid100()&&tx.plan.stage==4&&tx.settings.laps&&complete(&tx.plan)){
  tx.retry=1;logmsg("host-retry-request");
 }
}
static int lifecycle(DWORD mod,DWORD state,DWORD table){
 if(racing && (mod==33||mod==34||mod==36||mod==38)){
  if(mod==36||mod==38)finishRound();
  if(state==2&&table&&U(table)==mod&&U(table+4)==1){
   DWORD choice=U(table+84);
   char line[96];sprintf(line,"result mod=%lu key=%lu choice=%lu",mod,U(table+8),choice);logmsg(line);
   if((mod==33||mod==34)&&U(table+8)==36){
    if(choice==2)requestReplay();
    if(choice==2||choice==5){U(table+84)=5;finishRound();}
   }
   if(mod==36&&U(table+8)==38&&choice==2){requestReplay();U(table+84)=3;}
  }
  int replay=tx.role==1?tx.retry==1:((rx.retry==1&&rx.round==tx.round)||(rx.retry==2&&rx.round!=tx.round));
  if(replay&&linked&&state==4&&table&&U(table)==mod){
   if(mod==38)return 2;
   if(mod==36){putChoice(table,0,38,3);return 2;}
   if(mod==33||mod==34){putChoice(table,0,36,5);finishRound();return 2;}
  }
 }
 if(racing&&mod==21){
  Plan saved=tx.plan;Options settings=tx.settings;
  int replay=tx.role==1&&tx.retry==1&&linked&&sameGrid100();
  finishRound();lastRound=tx.round;clearRace();tx.retry=0;
  U(raceBase+0x9008)=0; // the results backdrop must never reuse the previous course
  if(tx.role==1){
   tx.round++;tx.stop=0;compact100();
   if(replay){
    tx.retry=2;tx.plan=saved;tx.plan.stage=3;tx.settings=settings;
    logmsg("host-replay-grid");
   }
  }else {
   waitMode=1;
   if(rx.id){tx.seat=rx.seat;tx.humans=rx.humans;tx.bots=rx.bots;}
  }
  logmsg("new-room");
 }
 if(mod==21&&tx.role==2&&!racing&&state!=3&&state!=1&&!unwind&&linked){
  int replay=rx.retry==2&&rx.plan.stage==3;
  if(rx.stop||rx.round==lastRound||(!replay&&rx.plan.stage!=1&&rx.plan.stage!=2)){
   if(waitMode!=2){waitMode=2;logmsg("client-wait-host");return 24;}
   return 4;
  }
  waitMode=0;tx.round=rx.round;tx.stop=0;tx.retry=replay?2:0;
  if(replay)logmsg("client-replay-grid");
 }
 return -1;
}
