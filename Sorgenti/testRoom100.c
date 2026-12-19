// Process harness. Real UDP sockets, worker and menu states, simulated game tables.
#define main previous97
#include "testNet97.c"
#undef main
static int event100(int mod,int state){
 table[0]=mod;table[1]=1;table[2]=5;
 table[21]=mod==1&&catalog97?cat.node[15+tx.seat]:(DWORD)stock;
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
 if(argc==1){setup();config221();return 0;}
 CHECK97(argc==6);
 setup();if(!atoi(argv[5]))catalog97=NULL;port=atoi(argv[1]);players=atoi(argv[2]);bots=atoi(argv[3]);
 int host=atoi(argv[4])==1;
 roleChoice=host?1:2;page=8;addon[0x1ff0]=3;settings21();voices=netlog=0;
 CHECK97(begin(roleChoice,1));puts("lan");fflush(stdout);
 U((DWORD)ctx+0x58)=2;U((DWORD)ctx+0x70)=(DWORD)db;
 char cmd[64];
 while(fgets(cmd,sizeof cmd,stdin)){
  if(!strncmp(cmd,"quit",4))break;
  int ok=0;
  EnterCriticalSection(&lock);
  if(!strncmp(cmd,"status",6)){
   printf("%lu %lu %lu %d %u %u %lu %lu %lu %lu %d %lu %lu %u\n",tx.count,tx.humans,tx.seat,linked,
    tx.departed,rx.busy,tx.round,tx.plan.stage,rx.plan.stage,tx.bots,racing,rx.ready,tx.settings.bots,tx.capacity);
   LeaveCriticalSection(&lock);fflush(stdout);continue;
  }
  if(!strncmp(cmd,"waiting",7)){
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
   if(page==8){WCHAR w[3][64];Event(host?1:8,w);}
   ok=page==10;
  }else if(!strncmp(cmd,"busy",4)){
   display();
   ok=page==8&&!active&&!canChoose100()&&!wcscmp(labels[0],L"GARA GI\u00c0 IN CORSO")&&!rx.mask&&!rx.poses&&!rx.plan.stage;
  }else if(!strncmp(cmd,"mode",4))ok=event100(21,host?2:4)==2;
  else if(!strncmp(cmd,"car",3)){confirmed=1;ok=event100(1,2)==2;}
  else if(!strncmp(cmd,"track",5))ok=event100(43,host?2:4)==2;
  else if(!strncmp(cmd,"start",5)){
   struct { Options settings;DWORD limit[2]; } o={{3,0,1,2},{10,3}};
   ok=Event(14,&o);
  }else if(!strncmp(cmd,"grid",4))ok=event100(37,host?2:4)==2;
  else if(!strncmp(cmd,"gate",4))ok=gate()==2;
  else if(!strncmp(cmd,"finish",6)){finishRound();requestReplay();ok=tx.retry==0;}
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
