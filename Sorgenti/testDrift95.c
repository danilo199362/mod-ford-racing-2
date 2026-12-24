#define main unused95
#include "testNet97.c"
#undef main
int main(void){
 setup();active=racing=0;
 CHECK97(Event(220,(void*)0x31695)==0);
 CHECK97(Event(220,(void*)0x31796)==0x31796);
 Plan plan96={.turbo=4};publish97(&plan96);
 CHECK97(U(raceBase+0x9e04)==2&&U(raceBase+0x5fa0)==0);
 plan96.turbo=0;publish97(&plan96);CHECK97(!U(raceBase+0x9e04));
 DWORD opt[]={3,6};
 begin95(opt);CHECK97(drift95.on&&drift95.count==8);
 for(unsigned k=0;k<8;k++)accept95(k,(Mark95){1,1500+k,50000+k,3,1});
 order95(1,0);CHECK97(drift95.board.done&&drift95.board.rank[7]==1);
 begin95(opt);
 accept95(0,(Mark95){1,2350,150000,3,1});
 accept95(1,(Mark95){1,2350,148000,3,1});
 order95(1,0);CHECK97(!drift95.board.done);
 order95(30001,0);CHECK97(drift95.board.done&&drift95.board.rank[1]==1&&drift95.board.arrived==3);
 for(unsigned h=1;h<=8;h++)for(unsigned n=h<2?2:h;n<=8&&n-h<=6;n++){
  tx=(Frame){0};tx.humans=h;tx.bots=n-h;tx.round=14;
  tx.role=1;tx.plan.key=5;tx.plan.turbo=4;tx.plan.seed97=443;
  tx.settings.laps=3;active=racing=1;begin95(opt);
  CHECK97(drift95.on&&drift95.count==n);
  for(unsigned j=1;j<h;j++){
   Guest *g=guest+j;g->admitted=1;g->frame=tx;g->frame.seat=j;
   Mark95 m={443,10000+j,120000+j,3,1};
   memcpy(g->frame.ghosts+j,&m,sizeof m);
  }
  for(unsigned i=h;i<n;i++){
   Update95 u={i,0,10000+i,120000+i,3,1};
   CHECK97(!update95(&u,100));
  }
  Update95 me={0,0,10000,119000,3,1};
  CHECK97(!update95(&me,100));
  CHECK97(update95(&me,680)&&tx.board.done&&tx.board.rank[n-1]==1);
  Frame host=tx;
  for(unsigned i=1;i<h;i++){
   tx=host;tx.seat=i;tx.role=2;rx=host;
   begin95(opt);me.points=10000+i;me.millis=120000+i;
   CHECK97(update95(&me,990));
   for(unsigned j=0;j<n;j++){
    CHECK97(drift95.board.rank[j]==n-j&&drift95.marks[j].points==10000+j);
   }
  }
 }
 puts("OK Drift split, bots, ties, grace period, host and guest scores for all LAN grids");
 return 0;
}
