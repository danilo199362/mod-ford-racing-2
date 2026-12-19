/* Native state 6 before the 3.75s threshold. All clocks local. */
static int gate(void){
 if(!active||!racing||ended)return 0;
 EnterCriticalSection(&lock);
 DWORD now=GetTickCount();int result=1;
 if(!tx.loaded){
  tx.loaded=1;gateAt=now;logmsg("intro-loaded");result=0;
 }else if(tx.loaded==2)result=0;
 else{
  if(tx.role==1){
   int all=linked;
   for(int j=1;j<tx.humans;j++){
    if(retired100(j))continue;
    Frame *f=&guest[j].frame;
    if(f->round!=tx.round||!f->loaded||f->stop)all=0;
   }
   if(all&&!releaseAt){releaseAt=now+400;logmsg("grid-all-loaded");}
  }else if(rx.round==tx.round&&rx.go&&rx.delay<=400&&!releaseAt){
   releaseAt=now+rx.delay;
  }
  if(releaseAt&&(LONG)(now-releaseAt)>=0){
   tx.loaded=2;result=2;logmsg("intro-skip");
  }else if(now-gateAt>45000||rx.stop){
   tx.loaded=2;result=2;logmsg("intro-timeout");
  }
 }
 LeaveCriticalSection(&lock);return result;
}
