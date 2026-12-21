#include <stddef.h>
// Process harness. Real UDP sockets, worker and menu states, simulated game tables.
// Local UDP harness only. Leave roster heartbeats flowing during chat loss.
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <string.h>
static int fault93,frameSize93,offset93,packetSize93;
static int testSend93(SOCKET s,const char *buf,int size,int flags,const struct sockaddr *addr,int len){
 char copy[1500];
 if(fault93==1||fault93==3){
  if(size==packetSize93)return size;
  if(fault93==3&&size==frameSize93&&size<=(int)sizeof copy){
   memcpy(copy,buf,size);memset(copy+offset93,0,packetSize93);buf=copy;
  }
 }
 if(fault93==2){
  sendto(s,buf,size,flags,addr,len);
  sendto(s,buf,size,flags,addr,len);
 }
 return sendto(s,buf,size,flags,addr,len);
}
#define sendto testSend93
#define main previous97
#include "testNet97.c"
#undef main
static DWORD pick91,db91[4];
static BYTE stockCars91[35][512] __attribute__((aligned(16)));
static void database91(void){
 db91[2]=(DWORD)stockCars91;db91[1]=35;U(CAR)=(DWORD)db91;
 for(unsigned i=0;i<35;i++){
  DWORD n=(DWORD)stockCars91[i],d=dataOf(n);
  U(n)=i;U(n+12)=i==34?0:n+512;
  *(BYTE*)d=i;U(d+0x140)=i>=31?5:1;
  *(BYTE*)(d+0x22)=8;
  for(unsigned j=0;j<8;j++)U(d+0x4c+j*20)=j+1;
 }
}

static int event100(int mod,int state){
 table[0]=mod;table[1]=1;table[2]=5;
 table[21]=mod==1&&catalog97?cat.node[15+tx.seat]:(DWORD)stock;
 if(mod==1&&pick91)table[21]=lookup(CAR,pick91,0);
 DWORD arg[]={mod,state,(DWORD)table};
 return Event(17,arg);
}
static void config221(void){
 WCHAR w[3][64];
 for(int lang=0;lang<6;lang++){
  addon[0x1ff0]=lang;
  CHECK97(Event(0,w)==1&&Event(2,w)==2&&Event(1,w)==3&&Event(1,w)==5&&Event(1,w)==11);
  players=2;counter=bots=6;
  wchar_t caption[64];
  CHECK97(caption226(caption,L"GARA",2,4)&&!wcscmp(caption,L"LAN 2/4   GARA"));
  CHECK97(!caption226(caption,L"GARA",5,4)&&!caption226(caption,L"",1,2));
  for(int cap=2;cap<=8;cap++){
   CHECK97(!wcscmp(w[0],L" ")&&w[1][0]=='<'&&w[1][wcslen(w[1])-1]=='>');
   CHECK97(players==cap&&Event(1,w)==6&&counter==8-cap&&bots<=8-cap);
   int top=8-cap;
   CHECK97(!wcscmp(w[0],L" "));
   CHECK97((w[1][0]=='<')==(top>1)&&(w[1][wcslen(w[1])-1]=='>')==(top>1));
   for(int dir=0;dir<2;dir++)for(int pass=0;pass<2;pass++){
    unsigned seen=0;
    for(int k=0;k<(top?top:1);k++){
     int before=counter;
     CHECK97(Event(256+(dir?0xcb:0xcd),w)==6);
     CHECK97(counter>=0&&counter<=top);
     if(!top)CHECK97(!counter&&bots==0);
     else CHECK97(counter&&counter==(dir?(before==1?top:before-1):(before==top?1:before+1)));
     seen|=1u<<counter;
    }
    CHECK97(seen==(top?((2u<<top)-2):1));
   }
   CHECK97(Event(1,w)==12&&!wcscmp(w[0],L" ")&&bots==top&&Event(3,w)==6);
   if(top)CHECK97(Event(2,w)==12&&!bots&&Event(3,w)==6);
   else CHECK97(Event(2,w)==11&&Event(1,w)==6);
   CHECK97(Event(3,w)==11&&Event(256+0xcd,w)==11);
  }
  CHECK97(players==2&&Event(1,w)==6&&counter==1);
  CHECK97(Event(256+0xcb,w)==6&&counter==6);
  page=8;linked=1;
  for(int cap=2;cap<=8;cap++)for(int n=1;n<=cap;n++){
   tx.role=1;tx.capacity=cap;tx.count=n;tx.bots=8-cap;
   display();
   CHECK97(labels[0][0]=='0'+n&&labels[0][2]=='/'&&labels[0][4]=='0'+cap);
   tx.role=2;
   for(int ready=0;ready<2;ready++)for(int busy=0;busy<2;busy++){
    tx.ready=ready;rx.busy=busy;display();
    for(int j=0;j<3;j++)CHECK97(!wcschr(labels[j],'/'));
   }
  }
  linked=0;memset(&tx,0,sizeof tx);memset(&rx,0,sizeof rx);
 }
 puts("OK LAN, 6 languages, 2..8 humans, both directions, wrap, back, max and zero bots");
}
int main(int argc,char **argv){
 if(argc==1){
  setup();config221();
  DWORD addr=htonl(0x0a000002);blockedList81[0]=(Block81){addr,0xffffff00,770};
  CHECK97(cooldown81(addr,55,0xffffff00)==30&&cooldown81(addr,55,0xffffff00u+29999)==1);
  CHECK97(!cooldown81(addr,55,0xffffff00u+30000));
  tx.role=1;tx.capacity=2;tx.humans=1;tx.bots=1;
  static DWORD entry[128] __attribute__((aligned(16)));
  U((DWORD)ctx+0x58)=2;U((DWORD)ctx+0x70)=(DWORD)db;
  db[2]=(DWORD)entry;
  DWORD e=dataOf(db[2]);U(e+16)=1;U(e+4)=4;U(e+12)=1;U(e+8)=12;U(e+32)=17;active=racing=1;
  tx.plan.cars[1]=100;
  CHECK97(nativeGrid221(&tx.plan)&&U(e+4)==4&&U(e+12)==1);
  assignBot83(0);CHECK97(U(e+4)==4&&U((DWORD)ctx+0x58)==2);
  assignBot83((DWORD)ctx);
  CHECK97(U(e+4)==1&&U(e+12)==0xffffffff&&U(e+28)==1&&U(e)==dataOf(cat.node[0]));
  CHECK97(U((DWORD)ctx+0x58)==1&&tx.capacity==2&&tx.humans==1&&tx.bots==1);
  restoreSeat81();CHECK97(U((DWORD)ctx+0x58)==2&&U(e+4)==4&&U(e+12)==1&&U(e+8)==12&&U(e+32)==17);
  puts("OK AI seat, restoration, 30 s cooldown including tick wrap");
  return 0;
 }
 CHECK97(argc==6);
 setup();if(!atoi(argv[5]))catalog97=NULL;port=atoi(argv[1]);players=atoi(argv[2]);bots=atoi(argv[3]);
 int host=atoi(argv[4])==1;
 roleChoice=host?1:2;page=8;addon[0x1ff0]=3;settings21();voices=netlog=0;
 CHECK97(begin(roleChoice,1));puts("lan");fflush(stdout);
 U((DWORD)ctx+0x58)=2;U((DWORD)ctx+0x70)=(DWORD)db;
 char cmd[200];
 while(fgets(cmd,sizeof cmd,stdin)){
  if(!strncmp(cmd,"quit",4))break;
  int ok=0;
  // Closing a room joins the worker, so these events must run outside the test lock.
  if(!strncmp(cmd,"prompt",6)||!strncmp(cmd,"close",5)){
   panelInstalled81=1;
   int initial=!active,quit=!strncmp(cmd,"close",5);
   DWORD id=tx.id,round=tx.round;
   SOCKET old=sock;
   Board81 b;
   if(initial){panel81(1);CHECK97(Event(257,labels)==-2);}
   else CHECK97(Event(22,(void*)1)&&event100(21,4)==4);
   CHECK97(snapshot81(&b)&&b.exitChoice==EXIT_CANCEL89);
   if(initial){
    CHECK97(Event(256+0xd3,labels)==-2&&!armed81);
    CHECK97(Event(256+0xcb,labels)==-2&&exit89==EXIT_OK89);
    if(quit)CHECK97(Event(256+28,labels)==0&&!page);
    else{
     CHECK97(Event(257,labels)==-2&&!exit89);
     CHECK97(Event(3,labels)==8&&Event(1,labels)==8&&!exit89);
    }
   }else{
    CHECK97(Event(22,(void*)0xd3)&&!armed81);
    CHECK97(Event(22,(void*)0xcb)&&exit89==EXIT_OK89);
    if(quit){
     CHECK97(Event(22,(void*)28)&&hostBack&&event100(21,4)==1);
    }else{
     CHECK97(Event(22,(void*)1)&&!exit89&&!hostBack);
     CHECK97(event100(21,4)==4&&lobby81);
     CHECK97(Event(22,(void*)1)&&Event(22,(void*)28)&&!exit89&&!hostBack&&!skip81);
     CHECK97(event100(21,4)==4&&lobby81);
    }
   }
   if(quit)CHECK97(!worker&&sock==INVALID_SOCKET&&!active&&!exit89);
   else CHECK97(tx.id==id&&tx.round==round&&sock==old&&worker&&!exit89);
   puts("1");fflush(stdout);continue;
  }
  EnterCriticalSection(&lock);
  if(!strncmp(cmd,"status",6)){
   printf("%lu %lu %lu %d %u %u %lu %lu %lu %lu %d %lu %lu %u\n",tx.count,tx.humans,tx.seat,linked,
    tx.departed,rx.busy,tx.round,tx.plan.stage,rx.plan.stage,tx.bots,racing,rx.ready,tx.settings.bots,tx.capacity);
   LeaveCriticalSection(&lock);fflush(stdout);continue;
  }
  if(!strncmp(cmd,"fault93 ",8)){
   frameSize93=sizeof(Frame);offset93=offsetof(Frame,pose);packetSize93=sizeof(Packet92);
   fault93=atoi(cmd+8);ok=1;
  }else if(!strncmp(cmd,"drained93",9)){
   ok=host?(guest[1].chatAck==chat92.last):!chat92.queued;
  }else if(!strncmp(cmd,"guard93",7)){
   ok=active?(panelKey81(28)&&!skip81):(Event(1,labels)==8&&!active);
  }else if(!strncmp(cmd,"view93 ",7)){
   Board81 b;ok=snapshot81(&b)&&b.chat.visible&&b.chat.count==atoi(cmd+7);
   for(unsigned i=0;ok&&i<b.chat.count;i++)ok=b.chat.lines[i].seq==chat92.last-i;
  }
  else if(!strncmp(cmd,"chatready",9)){
   panelInstalled81=1;if(page==8)panel81(1);
   Board81 b;ok=snapshot81(&b)&&b.chat.visible;
  }else if(!strncmp(cmd,"chatkey",7)){
   int scan=atoi(cmd+7);
   ok=active?Event(22,(void*)scan)==1:Event(256+scan,labels)==-2;
  }else if(!strncmp(cmd,"typing",6)){
   ok=chat92.typing&&!exit89&&!skip81&&!armed81&&!unwind&&!hostBack;
  }else if(!strncmp(cmd,"idle92",6)){
   ok=!chat92.typing&&!exit89&&!skip81&&!armed81&&!unwind&&!hostBack;
  }else if(!strncmp(cmd,"chatpost ",9)){
   cmd[strcspn(cmd,"\r\n")]=0;
   WCHAR w[140]={0};
   for(unsigned i=0;i<139&&cmd[9+i];i++)w[i]=(BYTE)cmd[9+i];
   ok=submit92(w);
  }else if(!strncmp(cmd,"chatnum",7)){
   ok=chat92.count==atoi(cmd+7);
  }else if(!strncmp(cmd,"chatorder",9)){
   DWORD hash=1;
   for(unsigned i=0;i<chat92.count;i++){
    Line92 *l=&chat92.log[(chat92.last-i)%CHAT_KEEP92];
    hash=hash*31+l->host;
    for(int j=0;l->text[j];j++)hash=hash*31+l->text[j];
   }
   ok=hash&0x7fffffff;
  }else if(!strncmp(cmd,"chatlast ",9)){
   Line92 *l=&chat92.log[chat92.last%CHAT_KEEP92];
   cmd[strcspn(cmd,"\r\n")]=0;
   ok=chat92.count&&l->host==cmd[9]-'0'&&wcslen(l->text)==strlen(cmd+11);
   for(unsigned i=0;ok&&cmd[11+i];i++)if(l->text[i]!=(BYTE)cmd[11+i])ok=0;
  }else if(!strncmp(cmd,"chatfault",9)){
   Packet92 p={.magic=MAGIC,.tag=CHAT_UP92,.room=tx.id,.client=guest[1].frame.id,.epoch=chat92.epoch};
   DWORD prev=chat92.last;
   struct sockaddr_in wrong=guest[1].addr;wrong.sin_port++;
   p.line.seq=guest[1].chatIn+1;wcscpy(p.line.text,L"BAD");
   receive92(&p,&wrong,GetTickCount());
   p.line.seq=guest[1].chatIn;receive92(&p,&guest[1].addr,GetTickCount());
   p.line.seq++;p.epoch-=2;receive92(&p,&guest[1].addr,GetTickCount());
   p.epoch+=2;for(int i=0;i<=120;i++)p.line.text[i]='W';receive92(&p,&guest[1].addr,GetTickCount());
   ok=prev==chat92.last;
  }
  else if(!strncmp(cmd,"stock",5)){
   if(!pick91)database91();
   pick91=atoi(cmd+5);CHECK97(stockId91(pick91));
   selectedPaint=tx.seat+1;
   if(catalog97&&host)Event(56,(void*)3);
   ok=1;
  }else if(!strncmp(cmd,"check91",7)){
   int pick=atoi(cmd+7);
   ok=host?!focusStock91():focusStock91()==lookup(CAR,pick,0);
  }else if(!strncmp(cmd,"grid91",6)){
   int pick=atoi(cmd+6);ok=complete(&tx.plan)&&tx.plan.turbo==(catalog97?3:0);
   for(unsigned j=0;j<tx.humans+tx.bots;j++){
    if(tx.plan.cars[j]!=pick||(j<tx.humans&&tx.plan.paint[j]!=j+1))ok=0;
   }
  }else if(!strncmp(cmd,"escmode",7)){
   DWORD id=tx.id,round=tx.round,count=tx.humans;SOCKET old=sock;
   CHECK97(active&&!lobby81&&!racing&&!exit89);
   U(0x52c838)=1;
   CHECK97(event100(21,1)==4&&U(0x52c838)==4&&lobby81&&view81==1);
   Board81 b;CHECK97(snapshot81(&b)&&b.host&&!b.exitChoice&&b.humans==count);
   CHECK97(!hostBack&&!unwind&&tx.id==id&&old==sock&&tx.round==round);
   ok=event100(21,4)==4;
  }else if(!strncmp(cmd,"nav",3)){
   ok=nav81(atoi(cmd+3));
  }else if(!strncmp(cmd,"flag",4))ok=denied81;
  else if(!strncmp(cmd,"list",4)){
   Board81 board;panel81(1);ok=snapshot81(&board)&&board.humans==tx.humans;
   for(unsigned j=0;j<board.humans;j++)if(!board.name[j][0])ok=0;
  }else if(!strncmp(cmd,"picked",6)){
   Board81 board;panel81(2);snapshot81(&board);ok=board.picked;
  }else if(!strncmp(cmd,"results",7)){
   table[0]=38;table[1]=0;DWORD args[]={38,4,(DWORD)table};
   ok=Event(17,args)==4&&ended;args[1]=2;ok&=Event(17,args)==2;
   args[0]=table[0]=36;args[1]=4;
   ok&=Event(17,args)==2&&table[2]==38&&table[21]==4;
  }else if(!strncmp(cmd,"lobby",5))ok=lobby81||waitMode;
  else if(!strncmp(cmd,"waiting",7)){
   display();ok=page==8&&!active&&!wcscmp(labels[1],L"ATTESA PILOTI");
  }else if(!strncmp(cmd,"count",5)){
   wchar_t target[16];
   int n=atoi(cmd+5);
   display();
   swprintf(target,16,L"%d / %d",n,players);
   ok=page==8&&tx.count==n&&tx.capacity==players;
   if(host)ok=ok&&wcsstr(labels[0],target)&&!wcscmp(labels[2],L"AGGIORNA");
   else{
    ok=ok&&!wcscmp(labels[0],rx.busy?L"GARA GI\u00c0 IN CORSO":L"RETE LAN");
    if(rx.busy)ok=ok&&!wcscmp(labels[1],L"ATTENDI");
    for(int k=0;k<3;k++)if(wcschr(labels[k],'/'))ok=0;
   }
  }else if(!strncmp(cmd,"native",6))ok=U((DWORD)ctx+0x58);
  else if(!strncmp(cmd,"enter",5)){
   if(lobby81){panelKey81(28);event100(21,4);ok=!lobby81;}else if(page==8){WCHAR w[3][64];Event(host?1:8,w);}
   ok=page==10&&!lobby81;
  }else if(!strncmp(cmd,"busy",4)){
   display();
   ok=page==8&&!active&&!canChoose100()&&!wcscmp(labels[0],L"GARA GI\u00c0 IN CORSO")&&!rx.mask&&!rx.poses&&!rx.plan.stage;
  }else if(!strncmp(cmd,"mode",4)){if(lobby81){panelKey81(28);event100(21,4);}ok=event100(21,host?2:4)==2;}
  else if(!strncmp(cmd,"car",3)){confirmed=1;ok=event100(1,2)==2;}
  else if(!strncmp(cmd,"track",5))ok=event100(43,host?2:4)==2;
  else if(!strncmp(cmd,"start",5)){
   struct { Options settings;DWORD limit[2]; } o={{3,0,1,2},{10,3}};
   ok=Event(14,&o);
  }else if(!strncmp(cmd,"grid",4))ok=event100(37,host?2:4)==2;
  else if(!strncmp(cmd,"gate",4))ok=gate()==2;
  else if(!strncmp(cmd,"finish",6)){finishRound();ok=tx.retry==0;}
  else if(!strncmp(cmd,"back",4)){event100(21,4);ok=!racing&&!tx.departed&&!tx.retry;}
  else if(!strncmp(cmd,"drive",5)){
   BYTE c[7]={1};float a[3]={1};
   exchange(tx.seat,c,a);ok=linked;
  }
  LeaveCriticalSection(&lock);
  printf("%d\n",ok);fflush(stdout);
 }
 reset();return 0;
}
