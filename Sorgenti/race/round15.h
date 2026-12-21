// Finish the race once. The existing room/socket stays alive across races.
static void clearRace(void){
 committing100=returnCars100=0;tx.departed=0;
 memset(tx.boost,0,sizeof tx.boost);memset(rx.boost,0,sizeof rx.boost);
 racing=confirmed=logged=ended=localAligned=0;
 memset(tx.ghosts,0,sizeof tx.ghosts);memset(rx.ghosts,0,sizeof rx.ghosts);memset(&tx.plan,0,sizeof tx.plan);memset(&tx.settings,0,sizeof tx.settings);
 memset(updated,0,sizeof updated);memset(seen,0,sizeof seen);memset(poseTime,0,sizeof poseTime);
 tx.loaded=tx.go=tx.delay=gateAt=releaseAt=0;tx.mask=tx.poses=0;
 preview81=skip81=0;
}
static void finishRound(void){
 if(!racing||ended)return;
 if(grid87()){
  if(tx.role==1&&valid87(&tx.board))tx.board.done=1;
  const Stand87 *s=tx.role==1?&tx.board:&rx.board;
  if(netlog&&valid87(s)){
   char line[128];snprintf(line,sizeof line,"order round=%lu seat=%lu place=%u host=%u finish=%02x final=%u",
     s->round,tx.seat,s->rank[tx.seat],s->rank[0],s->arrived,s->done);logmsg(line);
  }
 }
 mirror222(0);
 ended=1;tx.stop=1;tx.loaded=tx.go=tx.delay=gateAt=releaseAt=0;tx.mask=tx.poses=0;
 memset(seen,0,sizeof seen);memset(poseTime,0,sizeof poseTime);
 logmsg("end-round");
}
static int lifecycle(DWORD mod,DWORD state,DWORD table){
 if(racing){
  // The results page (38) keeps its normal confirmation and score handling.
  // High scores (15/16) are not part of the LAN flow. Exit via the same
  // option as the stock End page, never feed retry or playback to a peer.
  if(mod==38||mod==36){
   if(tx.role==2&&tx.plan.key==5)result87(&rx.board,(BYTE*)U(0x52c5d0),NULL,NULL);
   finishRound();
  }
  if((mod==33||mod==34)&&state==2&&table&&U(table)==mod&&U(table+4)==1&&U(table+8)==36){
   DWORD choice=U(table+84);
   if(choice==2||choice==5){U(table+84)=5;finishRound();}
  }
  if((mod==15||mod==16)&&state==4&&table&&U(table)==mod){U(table+4)=0;return 2;}
  if(mod==36&&(state==4||state==2)&&table&&U(table)==36){
   putChoice(table,0,38,4);return 2;
  }
 }
 if(racing&&mod==21){
  restoreSeat81();finishRound();lastRound=tx.round;clearRace();tx.retry=0;
  U(raceBase+0x9008)=0;
  selected81=armed81=0;
  if(tx.role==1){
   tx.round++;tx.stop=0;compact100();lobby81=1;waitMode=0;
  }else{
   waitMode=1;
   if(rx.id){tx.seat=rx.seat;tx.humans=rx.humans;tx.bots=rx.bots;}
  }
  logmsg("new-room");
 }
 // Both host screens share module 21. Consume Back before the native
 // menu unwinds. Keep the existing transport, seats and current round.
 if(mod==21&&!racing&&!unwind&&tx.role==1&&state!=3&&!hostBack){
  if(state==1){
   if(!lobby81){
    lobby81=1;waitMode=confirmed=preview81=skip81=0;
    selected81=armed81=0;exit89=EXIT_NONE89;
    logmsg("mode-back-to-room");
   }else exitKey89(1);
   U(0x52c838)=4;
   return 4;
  }
  if(lobby81&&exit89&&state==2){
   U(0x52c838)=4;
   if(exitKey89(28)==2)hostBack=1;
   return 4;
  }
 }
 if(mod==21&&!racing&&!unwind&&state!=3&&state!=1){
  if(tx.role==1&&lobby81&&!hostBack){
   if(skip81){skip81=lobby81=0;view81=0;selected81=armed81=0;logmsg("lobby-continue");}
   if(state==2)U(0x52c838)=4;
   return 4;
  }
  if(tx.role==2&&linked&&!denied81){
   if(rx.stop||rx.round==lastRound||(rx.plan.stage!=1&&rx.plan.stage!=2)){
    if(waitMode!=2){waitMode=2;logmsg("client-wait-host");return 24;}
    return 4;
   }
   waitMode=0;tx.round=rx.round;tx.stop=0;tx.retry=0;
  }
 }
 return -1;
}

