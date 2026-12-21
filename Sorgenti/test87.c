// Isolate the LAN scoring functions from the 2004 game, using the same
// compact grid and temporary ranking list as the frame callback.
#define main menuMain
#include "testNet97.c"
#undef main
int main(void){
 static BYTE drivers[8][0x180],*p[8];
 setup();
 active=racing=linked=1;
 unsigned runs=0;
 for(unsigned humans=2;humans<=8;humans++)for(unsigned total=humans;total<=8;total++){
  tx.humans=humans;tx.bots=total-humans;
  for(unsigned j=0;j<total;j++)p[j]=drivers[j];
  for(unsigned seat=1;seat<humans;seat++)for(int variant=0;variant<3;variant++){
   tx.plan.key=5;tx.plan.turbo=variant==2?3:variant;tx.plan.seed97=131+seat;
   tx.round=32+variant;tx.board=(Stand87){0};
   for(unsigned step=0;step<18;step++){
    tx.role=1;tx.seat=0;
    for(unsigned j=0;j<total;j++){
     p[j][0x12d]=1+(j+step)%total;
     p[j][0x12c]=0;p[j][0x12e]=1+step/2;
     U(p[j]+0x134)=100+step+j;
    }
    ranks87(p,total,1);CHECK97(valid87(&tx.board));rx.board=tx.board;
    tx.seat=seat;tx.role=2;
    for(unsigned i=0;i<total;i++)p[i][0x12d]=1;
    last=0xfffffff0u;
    ranks87(p,total,1);
    for(unsigned i=0;i<total;i++){
     unsigned wire=i==0?seat:i==1?0:i==seat?1:i;
     CHECK97(p[i][0x12d]==1+(wire+step)%total&&p[i][0x12e]==1+step/2);
    }
    p[0][0x12d]=99;
    ranks87(p,total,501);CHECK97(p[0][0x12d]==99);
    rx.board.rank[1]=rx.board.rank[0];CHECK97(!valid87(&rx.board));
    rx.board=tx.board;rx.board.round--;CHECK97(!valid87(&rx.board));
    rx.board=tx.board;rx.board.seed++;CHECK97(!valid87(&rx.board));
    rx.board=tx.board;rx.board.count=9;CHECK97(!valid87(&rx.board));
    runs++;
   }
   for(int winner=0;winner<2;winner++)for(int dnf=0;dnf<=1;dnf++){
    tx.role=1;tx.seat=0;tx.board=(Stand87){0};
    for(unsigned j=0;j<total;j++){p[j][0x12d]=1+j;p[j][0x12c]=1;}
    p[0][0x12d]=1+winner;p[seat][0x12d]=2-winner;
    if(seat!=1)p[1][0x12d]=1+seat;
    p[0][0x12c]=0;ranks87(p,total,0);
    p[0][0x12c]=!dnf;finish87(p[0],p[1]);rx.board=tx.board;
    tx.role=2;tx.seat=seat;
    p[0][0x12d]=1;p[1][0x12d]=2;ctx[0xd67]=dnf;
    result87(&rx.board,ctx,p[0],p[1]);
    CHECK97(ctx[0xd66]==1&&ctx[0xd67]==!dnf);
    CHECK97(U(ctx+0xd9c)==2-winner&&U(ctx+0xda0)==1+winner);
    CHECK97(p[0][0x12d]==2-winner&&p[1][0x12d]==1+winner);
   }
  }
 }
 active=0;CHECK97(!valid87(&rx.board));
 printf("OK 25.94 %u live grids, 9 laps, all seats, host/guest winners, genuine DNF, stale data and round changes, frame=%u\n",runs,(unsigned)sizeof(Frame));
 return 0;
}

