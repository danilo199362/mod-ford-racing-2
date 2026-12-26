#ifdef LAB
#define LOCAL 1
#else
#define LOCAL 0
#endif
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <mmsystem.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <ws2tcpip.h>
static DWORD raceBase;
__declspec(dllexport) void __cdecl Bind21(DWORD base){raceBase=base;}
static int netlog,allowLAN,voices,limit21,aiBraking;
static int balancedBots98=1;
static int readChoice261(void);
static void settings21(void){
 static int loaded;
 if(loaded)return;
 loaded=1;
 #define SETTING(name,d) GetPrivateProfileIntW(L"Patch",L##name,d,L".\\FR2Mod\\Config.ini")
 allowLAN=SETTING("LAN",1);
 voices=SETTING("MenuVoices",1);
 netlog=SETTING("NetworkLog",0);
 balancedBots98=readChoice261();
 aiBraking=SETTING("ReverseAIBraking",1);
 limit21=SETTING("MaxLANPlayers",8);
 if(limit21<2||limit21>8)limit21=8;
}
static int port=27602,bots=6,counter=6,players=2,roleChoice;
static char ip[16]="192.168.1.10",pilot[16]="PILOTA",portstr[6]="27602";
typedef struct {float pos[3],rot[9],vel[3],spin[3];} Pose;
static DWORD corrections,poseTime[8],updated[8];

#include "shared97.h"
static Catalog97 *catalog97;
// Keep a stock room and an expanded one separate even on the same host port.
static int driftCap95;
#define MAGIC (catalog97&&driftCap95?0x454c5695u:catalog97?0x454c5681u:0x424c5681u)
typedef struct {DWORD laps,bots,field,diff;} Options;
typedef struct {DWORD stage,key,mode,cars[8],track,paint[8],showMap,reverse,expert,turbo,course97,seed97;} Plan;
// Round and grid seed also tag the last results while the host returns to the lobby.
typedef struct {DWORD round,seed; BYTE rank[8],count,arrived,done;} Stand87;
// One-based indices of the four original Stock Car records (group 5).
static int stockId91(DWORD model){return model>=32&&model<=35;}
__attribute__((used)) static const char compatible87[]="FR2EXP|251|26.02|Public";
typedef struct {Plan plan; DWORD retry,loaded,go,delay,round,stop,humans,seat,count,magic,id,echo,seq,role,ready,mask; BYTE cmd[8][7]; float axis[8][3]; DWORD bots,poses; char name[16]; Pose pose[8];DWORD sample[8]; Options settings;BYTE boost[8];Ghost97 ghosts[8];BYTE capacity,departed,busy,bye;DWORD token;char names[7][16];BYTE picked,excluded;Stand87 board;} Frame;
static int selectedBoost;
_Static_assert(sizeof(Frame)<=1400,"LAN frame size");
static Frame tx,rx;
typedef struct {Frame frame;struct sockaddr_in addr;DWORD last;int admitted;DWORD chatInit,chatAck,chatIn,chatSent;} Guest;
static Guest guest[8];
static int committing100,returnCars100;
static int extras(void){return tx.humans+tx.bots>2?tx.humans+tx.bots-2:0;}
static int owner(int j){if(tx.role==1)return j==0||j>=tx.humans;return j==tx.seat;}

static SOCKET sock=INVALID_SOCKET;
static struct sockaddr_in peer;
static DWORD last,sendTime,seen[8],lastLog;
static DWORD gateAt,releaseAt;
static DWORD lastRound,startedAt,joinedAt;static int ended,waitMode,localAligned;
static int hostBack,racing,unwind,confirmed;
static int page,active,linked,started;
static LONG applied;static DWORD logged;
static CRITICAL_SECTION lock;
static HANDLE worker,wakeNet;
static WSAEVENT readable;
static DWORD mapChoice=1,selectedPaint;
static LARGE_INTEGER clockRate,previousSend;
static LONG pendingPose;
static DWORD packets,receivedPackets,sendErrors,statStart;

static int transmit(const Frame *frame,const struct sockaddr_in *dest){
 return sendto(sock,(const char*)frame,sizeof *frame,0,(const struct sockaddr*)dest,sizeof *dest);
}
static volatile LONG halt;
static void pump(void);
static DWORD WINAPI run(void *x){
 while(!InterlockedCompareExchange(&halt,0,0)){
  HANDLE events[]={wakeNet,readable};
  DWORD r=WaitForMultipleObjects(2,events,FALSE,12);
  if(r==WAIT_OBJECT_0+1){WSANETWORKEVENTS ev;WSAEnumNetworkEvents(sock,readable,&ev);}
  if(halt)break;
  EnterCriticalSection(&lock);pump();LeaveCriticalSection(&lock);
 }
 return 0;
}
static void logmsg(const char *msg){
 if(!netlog)return; FILE *f=fopen("FR2Mod\\LAN.log","a");
 if(f){fprintf(f,"%lu %s role=%lu link=%d ready=%lu/%lu mask=%lx/%lx applied=%ld bots=%lu corrections=%lu\n",GetTickCount(),msg,tx.role,linked,tx.ready,rx.ready,tx.mask,rx.mask,applied,tx.bots,corrections);fclose(f);}
}
static int retired100(unsigned);
static int frozen100(void);
static void leave100(unsigned);
static void hostTick100(DWORD);
#include "lobby2581.h"
#include "chat92.h"
#include "room100.h"
#include "mirror222.h"
static void close90(void);
static void reset(void){
 close90();
 mirror222(0);
 if(worker){InterlockedExchange(&halt,1);SetEvent(wakeNet);WaitForSingleObject(worker,INFINITE);CloseHandle(worker);worker=NULL;DeleteCriticalSection(&lock);}
 if(sock!=INVALID_SOCKET&&tx.role==2&&tx.echo){
  tx.bye=1;tx.mask=tx.poses=0;
  for(int n=0;n<3;n++){tx.seq++;transmit(&tx,&peer);}
 }
 committing100=returnCars100=0;
 if(sock!=INVALID_SOCKET)closesocket(sock);
 if(readable){WSACloseEvent(readable);readable=NULL;}
 if(wakeNet){CloseHandle(wakeNet);wakeNet=NULL;}
 pendingPose=0;previousSend.QuadPart=0;packets=receivedPackets=sendErrors=0;
 if(started)WSACleanup();
 gateAt=releaseAt=lastRound=startedAt=joinedAt=ended=waitMode=localAligned=confirmed=racing=hostBack=unwind=0;sock=INVALID_SOCKET;logged=started=active=linked=applied=0;
 memset(poseTime,0,sizeof poseTime);memset(updated,0,sizeof updated);corrections=0;
 clear81();memset(&chat92,0,sizeof chat92);memset(guest,0,sizeof guest);memset(&tx,0,sizeof tx);memset(&rx,0,sizeof rx);memset(seen,0,sizeof seen);memset(&peer,0,sizeof peer);
}
static int begin(int role,int local){
 WSADATA w;struct sockaddr_in a={0};BOOL yes=TRUE;u_long one=1;
 reset();if(role==1&&(players<2||players>8||bots<0||bots>8-players))return 0;
 if(WSAStartup(MAKEWORD(2,2),&w))return 0;started=1;
 sock=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
 a.sin_family=AF_INET;a.sin_port=role==1?htons(port):0;
 a.sin_addr.s_addr=local?htonl(INADDR_LOOPBACK):INADDR_ANY;
 if(sock==INVALID_SOCKET||bind(sock,(void*)&a,sizeof a)||ioctlsocket(sock,FIONBIO,&one)||(setsockopt(sock,SOL_SOCKET,SO_BROADCAST,(char*)&yes,sizeof yes))){reset();return 0;}
 peer.sin_family=AF_INET;peer.sin_port=htons(port);peer.sin_addr.s_addr=local?htonl(INADDR_LOOPBACK):inet_addr(ip);
 tx.round=1;tx.capacity=role==1?players:0;tx.humans=1;tx.count=1;tx.bots=role==1?bots:0;strcpy(tx.name,pilot);tx.magic=MAGIC;tx.role=role;LARGE_INTEGER stamp;QueryPerformanceCounter(&stamp);tx.id=(stamp.LowPart^GetCurrentProcessId()*2654435761u)|1;sendTime=GetTickCount()-500;
 if(!token81)token81=tx.id;tx.token=token81;
 readable=WSACreateEvent();wakeNet=CreateEventW(NULL,FALSE,FALSE,NULL);
 if(!readable||!wakeNet||WSAEventSelect(sock,readable,FD_READ)||!QueryPerformanceFrequency(&clockRate)){reset();return 0;}
 statStart=GetTickCount();logmsg("lan-open patch=26.02");
 InitializeCriticalSection(&lock);halt=0;worker=CreateThread(NULL,0,run,NULL,0,NULL);
 if(!worker){DeleteCriticalSection(&lock);reset();return 0;}
 return 1;
}
static void pump(void){
 if(sock==INVALID_SOCKET)return;
 DWORD now=GetTickCount();
 for(int i=0;i<12;i++){
  Frame v;struct sockaddr_in a;int n=sizeof a;
  int r=recvfrom(sock,(char*)&v,sizeof v,0,(struct sockaddr*)&a,&n);
  if(r<0)break;
  if(r==sizeof(Packet92)){
   Packet92 p;memcpy(&p,&v,sizeof p);receive92(&p,&a,now);continue;
  }
  if(r!=sizeof v||v.magic!=MAGIC||(!catalog97&&(v.plan.course97||v.plan.turbo))||v.role!=3-tx.role||!v.id||v.ready>1||v.mask>255||v.poses>255||v.plan.showMap>1||(v.plan.turbo!=0&&v.plan.turbo!=1&&v.plan.turbo!=3&&(!driftCap95||v.plan.turbo!=4))||v.plan.course97>26||v.plan.expert>1||v.plan.reverse>1||v.bots>6||v.name[15])continue;
  if(tx.role==2)clientFrame100(&v,a,now);
  else hostFrame100(&v,a,now);
  rosterChat93(&v,&a,now);
 }
 if(tx.role==1){
  hostTick100(now);
 }else if(rx.id&&now-last>(active?5000u:1500u)){
  linked=0;rx.ready=0;rx.mask=0;if(!active){tx.ready=0;tx.echo=tx.seat=tx.departed=0;tx.count=1;memset(&rx,0,sizeof rx);}
 }
 tickChat92(now);
 if(!active)tx.ready=linked;
 if(tx.role==1){tx.go=releaseAt!=0;tx.delay=releaseAt&&(LONG)(releaseAt-now)>0?releaseAt-now:0;}
 LARGE_INTEGER tick;QueryPerformanceCounter(&tick);
 int due=pendingPose&&racing&&!ended&&(tick.QuadPart-previousSend.QuadPart)*250>=clockRate.QuadPart;
 if(due||now-sendTime>=(active?32:100)){
  previousSend=tick;pendingPose=0;packets++;
  sendTime=now;tx.seq++;tx.mask=tx.poses=0;
  for(int j=0;j<8;j++){
   if(poseTime[j]&&now-poseTime[j]<120)tx.poses|=1u<<j;
   if(seen[j]&&now-seen[j]<150)tx.mask|=1u<<j;
  }
  if(tx.role==2){
   if(denied81)return;
   if(transmit93(&tx,&peer,NULL)==SOCKET_ERROR)sendErrors++;
  }else{
   sendRoom100();
  }
 }
}
static void exchange(int slot,BYTE *cmd,float *axis){
 if(!active||slot<0||slot>=tx.humans+tx.bots)return;
 DWORD now=GetTickCount();
 if(owner(slot)){
  memcpy(tx.cmd[slot],cmd,7);memcpy(tx.axis[slot],axis,12);seen[slot]=now;
 }else if(linked&&rx.ready&&now-last<180&&(rx.mask&(1u<<slot))){
  for(int i=0;i<3;i++)if(!isfinite(rx.axis[slot][i])||fabsf(rx.axis[slot][i])>2)return;
  memcpy(cmd,rx.cmd[slot],7);memcpy(axis,rx.axis[slot],12);applied++;
 }
 if(slot==tx.seat&&now-lastLog>2000){char note[128];sprintf(note,"drive seat=%lu round=%lu cmd=%u/%u/%u axis=%.2f/%.2f/%.2f",tx.seat,tx.round,cmd[0],cmd[1],cmd[2],axis[0],axis[1],axis[2]);logmsg(note);lastLog=now;
  char stats[128];sprintf(stats,"net ms=%lu sent=%lu received=%lu errors=%lu",now-statStart,packets,receivedPackets,sendErrors);logmsg(stats);
  statStart=now;packets=receivedPackets=sendErrors=0;}
}

static int valid(const Pose *v){
 for(int i=0;i<3;i++){
  if(!isfinite(v->vel[i])||fabsf(v->vel[i])>300||!isfinite(v->spin[i])||fabsf(v->spin[i])>100)return 0;
  if(!isfinite(v->pos[i])||fabsf(v->pos[i])>100000)return 0;
  for(int j=0;j<=i;j++){
   float d=0;for(int k=0;k<3;k++)d+=v->rot[i*3+k]*v->rot[j*3+k];
   if(!isfinite(d)||fabsf(d-(i==j))>.025f)return 0;
  }
 }
 const float *r=v->rot;
 return r[0]*(r[4]*r[8]-r[5]*r[7])+r[1]*(r[5]*r[6]-r[3]*r[8])+r[2]*(r[3]*r[7]-r[4]*r[6])>.96f;
}
static float blend(const Pose *v,const Pose *target,int human){
 float d=0;for(int k=0;k<3;k++){float x=target->pos[k]-v->pos[k];d+=x*x;}
 if(d>100.f)return 1.f;
 if(d>4.f)return .65f;
 if(d>1.f)return .36f;
 return human?.18f:.14f;
}
static void pose(int j,BYTE *body){
 Pose v;DWORD now=GetTickCount();
 memcpy(v.pos,body+0x5e8,12);memcpy(v.vel,body+0x638,12);memcpy(v.spin,body+0x588,12);
 for(int i=0;i<3;i++)memcpy(v.rot+i*3,body+0x24+i*16,12);
 if(!valid(&v))return;
 if(tx.role==1){
  if(j>0&&j<tx.humans&&!retired100(j)){
   Guest *g=guest+j;Frame *f=&g->frame;
   if(f->round==tx.round&&!f->stop&&now-g->last<150&&(f->poses&(1u<<j))&&valid(&f->pose[j])){
    if(updated[j]!=f->sample[j]){
     updated[j]=f->sample[j];Pose *z=&f->pose[j];
     float alpha=blend(&v,z,1);
     for(int k=0;k<3;k++)v.pos[k]+=alpha*(z->pos[k]-v.pos[k]);
     memcpy(body+0x5e8,v.pos,12);
     for(int k=0;k<3;k++)memcpy(body+0x24+k*16,z->rot+k*3,12);
     memcpy(body+0x638,z->vel,12);memcpy(body+0x588,z->spin,12);
     v=*z;corrections++;
    }else return;
   }
  }
  tx.pose[j]=v;tx.sample[j]++;poseTime[j]=now;return;
 }
 if(rx.round!=tx.round||rx.stop)return;
 if(j==tx.seat&&localAligned){tx.pose[j]=v;tx.sample[j]++;poseTime[j]=now;return;}
 if(!linked||!rx.ready||now-last>150||!(rx.poses&(1<<j))||updated[j]==rx.sample[j])return;
 Pose *target=&rx.pose[j];if(!valid(target))return;
 float d=0;for(int i=0;i<3;i++){float x=target->pos[i]-v.pos[i];d+=x*x;}
 if(d>3600){if(rx.plan.stage!=4||tx.plan.stage!=4)return;memcpy(v.pos,target->pos,12);}
 updated[j]=rx.sample[j];
 if(j==tx.seat){memcpy(v.pos,target->pos,12);memcpy(body+0x5e8,v.pos,12);localAligned=1;logmsg("local-grid-aligned");}
 if(d>.000001f){float alpha=blend(&v,target,j<tx.humans);for(int i=0;i<3;i++)v.pos[i]+=(target->pos[i]-v.pos[i])*alpha;
  memcpy(body+0x5e8,v.pos,12);}
 for(int i=0;i<3;i++)memcpy(body+0x24+i*16,target->rot+i*3,12);
 memcpy(body+0x638,target->vel,12);memcpy(body+0x588,target->spin,12);
 corrections++;
}
static wchar_t labels[3][64];
static char *field(void){return page==3?pilot:page==4?ip:page==5?portstr:NULL;}
static int validField(void){
 if(page==3)return *pilot!=0;
 if(page==5)return atoi(portstr)>0&&atoi(portstr)<=65535;
 if(page==4){
  int dots=0,n=0,num=0;
  for(char *s=ip;*s;s++){
   if(*s=='.'){if(!n)return 0;dots++;n=num=0;continue;}
   if(*s<'0'||*s>'9'||(n&&num==0)||++n>3)return 0;
   num=num*10+*s-'0';if(num>255||(!dots&&num>223))return 0;
  }
  return dots==3&&n&&ip[0]!='0';
 }
 return 1;
}
static int fresh,err,returnPage;
static void input(int c){
 char *f=field();if(!f)return;
 int n=strlen(f);
 if(c==8){if(n)f[n-1]=0;fresh=err=0;return;}
 if(c>='a'&&c<='z')c-=32;
 if(!((c>='0'&&c<='9')||(page==4&&c=='.')||(page==3&&((c>='A'&&c<='Z')||c=='-'||c=='_'))))return;
 if(fresh)n=0;
 if(n<(page==5?5:15)){f[n]=c;f[n+1]=0;}fresh=err=0;
}
// DirectInput make codes, scoped to the LAN screen. No background polling.
static int character(int scan){
 if(scan>=2&&scan<=11)return "1234567890"[scan-2];
 if(scan>=16&&scan<=25)return "QWERTYUIOP"[scan-16];
 if(scan>=30&&scan<=38)return "ASDFGHJKL"[scan-30];
 if(scan>=44&&scan<=50)return "ZXCVBNM"[scan-44];
 if(scan>=71&&scan<=83)return "789-456+1230."[scan-71];
 if(scan==0x34||scan==0x33||scan==0xb3)return '.';
 if(scan==0x35||scan==0x0c)return '-';
 return 0;
}
#include "menus.h"
#include "panel2581.h"
static void line(int i,const char *s){MultiByteToWideChar(CP_UTF8,0,s,-1,labels[i],64);}
static int botLimit221(void){return players>=2&&players<=8?8-players:0;}
static void clamp221(void){
 int n=botLimit221();
 if(counter>n)counter=n;
 if(counter<1&&n)counter=1;
 if(bots>n)bots=n;
}
static void display(void){
 char b[64];
 switch(page){
 case 1:line(0," ");line(1,TXT(split));line(2,allowLAN?TXT(network):"LAN (OFF)");break;
 case 2:line(0,TXT(network));line(1,TXT(host));line(2,TXT(client));break;
 case 3:case 4:case 5:
 line(0,err?TXT(invalid):page==3?TXT(name):page==4?TXT(ip):TXT(port));
 sprintf(b,"%s",*field()?field():"_");line(1,b);line(2,TXT(clear));break;
 case 11:line(0," ");snprintf(b,sizeof b,limit21>2?"<  %d %s  >":"%d %s",players,TXT(players));line(1,b);line(2,TXT(confirm));break;
 case 6:
  clamp221();
  line(0," ");
  if(!botLimit221()){line(1,TXT(none));line(2,TXT(back221));break;}
  snprintf(b,sizeof b,botLimit221()>1?"<  %d %s  >":"%d %s",counter,counter==1?TXT(bot):TXT(bots));line(1,b);line(2,TXT(none));break;
 case 12:line(0," ");line(1,TXT(show));line(2,TXT(hide));break;
 case 7:line(0,!catalog97&&roleChoice==1&&players+bots<3?TXT(standard):TXT(network));line(1,roleChoice==1?TXT(create):TXT(connect));line(2,TXT(edit));break;
 case 8:
 if(tx.role==1){
  snprintf(b,sizeof b,"%lu / %u %s",tx.count,tx.capacity,TXT(players));
  line(0,b);line(1,canAdvance225()?TXT(next):TXT(waiting));line(2,TXT(refresh));break;
 }
 if(linked&&rx.busy){
  line(0,TXT(inProgress));line(1,TXT(wait));line(2,TXT(nextRace));break;
 }
 line(0,TXT(network));
 if(linked&&tx.ready){
  line(1,rx.plan.stage?TXT(select):TXT(wait));
  line(2,rx.plan.stage?TXT(next):TXT(setup));break;
 }
 line(1,linked?TXT(ready):TXT(check));
 if(linked&&tx.humans==2){
  const char *name=rx.name;
  int i=0;for(;i<15&&name[i];i++){char c=name[i];b[i]=((c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_')?c:'-';}
  b[i]=0;line(2,b);
 }else line(2,TXT(refresh));
 break;
 case 9:line(0,TXT(error));line(1,TXT(retry));line(2,TXT(edit));break;
 }
}
static void choose(int a){
 err=0;fresh=1;
 if(a==3){
  if(page==3&&returnPage){page=returnPage;returnPage=0;}
  else if(page==8){reset();page=7;}
  else if(page==9)page=7;
  else if(page==7)page=roleChoice==1?12:5;
  else if(page==12)page=6;
  else if(page==6)page=11;
  else if(page==11)page=5;
  else if(page==5&&roleChoice==1)page=3;
  else page--;
 }else switch(page){
 case 1:
  if(a==2&&!allowLAN){err=1;break;}
  strcpy(portstr,"27602");page=a==1?10:2;break;
 case 2:roleChoice=a;page=3;break;
 case 3:case 4:case 5:
  if(a==2){field()[0]=0;break;}
  if(!validField()){err=1;break;}
  if(page==5){port=atoi(portstr);if(roleChoice==2)returnPage=0;page=roleChoice==1?11:7;}
  else if(page==3&&roleChoice==1)page=5;else page++;break;
 case 11:clamp221();page=6;break;
 case 6:clamp221();if(!botLimit221()&&a==2){page=11;break;}bots=a==2?0:counter;returnPage=0;page=12;break;
 case 12:mapChoice=a==1;page=7;
  break;
 case 7:case 9:if(a==2){returnPage=page;page=3;}else page=begin(roleChoice,LOCAL)?8:9;break;
 case 8:
  EnterCriticalSection(&lock);
  if((tx.role==1&&a==1&&canAdvance225())||(tx.role==2&&canChoose100())){tx.ready=1;active=1;page=10;}
  LeaveCriticalSection(&lock);break;
 }

}

// Only fixed cue IDs. Never pass player input to the audio path.
static float gain=1.f;
static void silence(void){}
static void say(const char *a,const char *b){}
static void announce(int old,int a,int ready){}
static DWORD drawn;
#include "flow15.h"
#include "stock91.h"
#include "paint214.h"
#include "standings87.h"
#include "round15.h"
#include "counter226.h"
#include "menu2582.h"
#include "gate15.h"
#include "reverse.h"
#include "book.h"
#include "tune.h"
#include "pace98.h"
#include "botMenu261.h"
__declspec(dllexport) int __cdecl Event(int action,void *entity){
 static int named;settings21();installChoice261();
 if(action==0){restoreSeat81();installPanel81();installStock91();installSeat83();install87();}
 if(action==0&&!named){strcpy(pilot,TXT(driver));named=1;}
 if(action==0||action==30||action==31){
  resetPace98();
  U(raceBase+0x96e0)=0;
  memset((void*)(raceBase+0x9780),0,8*sizeof(DWORD));
 }
 if(action==220){
    if((DWORD)entity==0x31796&&!active&&!worker)driftCap95=1;
    return driftCap95?0x31796:0;
   }
   if(action==30||action==0)drift95=(Drift95){0};
   if(action==221||action==222){
    if(!driftCap95)return 0;
    if(active)EnterCriticalSection(&lock);
    int result=0;
    if(action==221){begin95(entity);result=drift95.on;}
    else result=update95(entity,GetTickCount());
    if(active)LeaveCriticalSection(&lock);
    return result;
   }
   if(action==223){display95(entity);return 0;}
   if(action==224)return active&&tx.plan.turbo==4?(int)(tx.plan.expert?4:tx.settings.diff):0;
   if(action==17&&entity){
    DWORD mod=U(entity);
    drift95.show=mod==38&&drift95.board.done;
    if(mod==21||mod==3||mod==14)drift95.on=0;
   }
   if(action==31){drift95.on=0;memset(drift95.props,0,sizeof drift95.props);}
   if(action==195){catalog97=entity;return 1;}
 if(action==214){
  if(!active)return 0;
  EnterCriticalSection(&lock);
  DWORD laps=tx.settings.laps;
  LeaveCriticalSection(&lock);
  return laps<=99?(int)laps:0;
 }
 if(action==196){
  if(!active||!entity)return 0;
  EnterCriticalSection(&lock);
  Room97 *r=entity;
  *r=(Room97){tx.plan.seed97,tx.seat,tx.humans,tx.humans+tx.bots};
  LeaveCriticalSection(&lock);return 1;
 }
 if(action==197){
  if(!active||!entity||!racing||ended||!worker)return 0;
  Update97 *u=entity;int result=0;
  EnterCriticalSection(&lock);
  unsigned j=seat97(u->slot,tx.seat);
  if(j<tx.humans+tx.bots&&tx.plan.turbo==3){
   if(owner(j))tx.ghosts[j]=u->state;
   else if(linked&&(rx.mask&(1u<<j))&&(tx.role==1||(!rx.stop&&rx.round==tx.round&&GetTickCount()-last<250))){
    u->state=rx.ghosts[j];result=1;
   }
  }
  LeaveCriticalSection(&lock);return result;
 }
 if(action==201){
  if(!active||!entity)return 0;
  EnterCriticalSection(&lock);
  unsigned n=tx.humans+tx.bots;
  int ok=tx.plan.stage==4&&n>=1&&n<=8&&tx.seat<tx.humans;
  if(ok)for(unsigned j=0;j<n;j++){
   unsigned k=seat97(j,tx.seat);
   ((Paint98*)entity)[j]=(Paint98){tx.plan.cars[k],tx.plan.paint[k]};
  }
  LeaveCriticalSection(&lock);return ok;
 }
 if(action==198){
  if(!active||tx.role!=2)return 0;
  EnterCriticalSection(&lock);DWORD g=group(rx.plan.cars[0]);LeaveCriticalSection(&lock);return g;
 }
 if(action==56){selectedBoost=driftCap95&&(DWORD)entity==4?4:(DWORD)entity==3?3:(DWORD)entity==1;return 0;}
 if(action==57)return active?1+tx.plan.turbo:0;
 if(action==58){
  if(!active||!racing||ended||!worker)return 0;
  EnterCriticalSection(&lock);
  unsigned i=(unsigned)entity&255;
  if(tx.role==2){if(i==0)i=tx.seat;else if(i==1)i=0;else if(i==tx.seat)i=1;}
  int result=0;
  if(i<tx.humans){
   if(i==tx.seat)tx.boost[i]=((unsigned)entity>>8)&1;
   result=(owner(i)?tx.boost[i]:(linked&&GetTickCount()-last<180?rx.boost[i]:0))?1:0;
  }else if(i<tx.humans+tx.bots)result=2;
  LeaveCriticalSection(&lock);
  return result;
 }
 // Both the base loader and expansion ask whether to switch away
 // from LAN10.UI. Always keep its two-button layout, including on Back.
 if(action==35)return 0;
 if(action==31){open181();return 0;}
 if(action==32){save181();return 0;}
 if(action==33)return title181(entity);
 if(action==30){
  DWORD ctx=U(0x52c5d0),mode=ctx?U(ctx):0;
  int rev=active?tx.plan.reverse:(U((raceBase+0x1f10))==mode && (mode>=1&&mode<=8));
  int n=rev?reverseLine(entity):0;
  setup187(entity,n,active?tx.plan.expert:((mode==1||mode==3||mode==5||mode==8)&&U((raceBase+0x1f28))==mode));
  if(n)open181(); U((raceBase+0x1e00))=n!=0;
  char m[110];sprintf(m,"track mode=%lu reverse=%d changed=%d lan=%d expert=%d zoneTrack=%d",mode,rev,n,active,expert,routeN);logmsg(m);return n;
 }

 if(action==24)return gate();
 if(action==22){
  if(panelKey81((int)entity))return 1;
  if(!active||racing||(!confirmed&&!waitMode&&tx.retry!=2))return 0;
  if((DWORD)entity==1||(DWORD)entity==14){if(tx.role==1){if(!tx.retry)hostBack=1;return 1;}unwind=1;return 0;}
  return 1;
 }
 if(action==23){
  if(!active||!racing||ended||tx.role!=2||!joinedAt)return 0;
  EnterCriticalSection(&lock);
  int stop=rx.round!=tx.round||rx.stop||(!linked&&GetTickCount()-joinedAt>6000);
  if(stop){
   if(tx.plan.turbo==4&&valid87(&rx.board)&&rx.board.done){
      drift95.board=rx.board;
      for(unsigned i=0;i<drift95.count;i++){Mark95 m;memcpy(&m,rx.ghosts+i,sizeof m);accept95(i,m);}
     }
     if(tx.plan.key==5&&valid87(&rx.board)&&rx.board.done)
      result87(&rx.board,(BYTE*)U(0x52c5d0),NULL,NULL);
   finishRound();
  }
  LeaveCriticalSection(&lock);return stop;
 }
 if(action==202)return paint214((DWORD)entity);
 if(action==21){if(active&&!confirmed){DWORD ctx=U(0x52c5d0);selectedPaint=ctx?U(ctx+0xc08):0;}confirmed=active;return 0;}
 if(action==20){
  char buf[128];sprintf(buf,"null-ui caller=%08lx class=%lu player=%lu",*(DWORD*)entity,U(0x52c984),U(0x52c988));logmsg(buf);return 0;
 }
 if(action>=17&&action<=19){
  if(!active)return action==17?U(0x52c838):0;
  EnterCriticalSection(&lock);
  int result=0;
  if(action==17){
   DWORD *arg=entity;
   DWORD mod=arg[0],state=arg[1];
   // Both the base and expanded menus consult this flag for the
   // four directions. The paint key and Confirm have separate paths.
   U(raceBase+0x96dc)=tx.role==2&&(mod==21||(mod==1&&installed91&&stockNode91()));
   // If the last guest left while locking the grid, cancel that grid.
   // Return through the normal car menu and allow queued guests to join.
   if(tx.role==1&&!racing&&frozen100()&&!enoughDrivers225()){
    tx.retry=0;tx.round++;clearRace();compact100();
    if(mod==37||mod==43)returnCars100=1;
    logmsg("grid-cancel-wait-for-driver");
   }
   int life=lifecycle(mod,state,arg[2]);
   int show=0;
   if(!racing&&!unwind&&mod==21&&(lobby81||tx.role==2))show=1;
   if(!racing&&mod==1&&(confirmed||tx.plan.stage==1||(preview81&&rx.plan.stage==1)))show=(tx.role==2&&rx.plan.stage>=2)?5:2;
   panel81(show);
   if(denied81&&tx.role==2&&!racing&&mod==21&&!unwind&&state!=1&&state!=3){waitMode=2;panel81(3);LeaveCriticalSection(&lock);return 4;}
   if(!racing)roomTitle226(mod,state);
   if(life>=0){LeaveCriticalSection(&lock);return life;}
   if(!racing && (mod==1||mod==21||mod==43||mod==37)){
    if(state==3)confirmed=0;
    if(tx.role==2&&!linked&&!unwind){logmsg("peer-lost-exit");unwind=1;}
    // A changed round invalidates all pending client car choices, even for the same model.
    if(!unwind&&linked&&tx.role==2&&mod!=21&&rx.round!=tx.round&&state!=3){
     if(!waitMode){clearRace();waitMode=1;tx.retry=0;logmsg("client-back-to-wait");}
     LeaveCriticalSection(&lock);return 1;
    }
    if(!unwind&&tx.role==1&&state!=3&&returnCars100&&(mod==37||mod==43))hostBack=1;
    if(!unwind&&tx.role==1&&state!=3&&(state==1||hostBack)){
     hostBack=0;
     if(mod==21)unwind=1;
     else if(tx.retry||tx.plan.stage>=3){LeaveCriticalSection(&lock);return 4;}
     else{
      if(mod==37){
       tx.plan.track=tx.plan.course97=0;memset(&tx.settings,0,sizeof tx.settings);logmsg("back-track");
      }else{
       DWORD mode=tx.plan.mode,key=tx.plan.key;
       if(tx.plan.stage)tx.round++;
       clearRace();
       if(mod==43){tx.plan.mode=mode;tx.plan.key=key;logmsg("back-car");}
       else logmsg("back-mode");
      }
      LeaveCriticalSection(&lock);return 1;
     }
    }
    if(state==1&&tx.role==2)unwind=1;
    if(unwind && state!=3){
     if(mod==21){logmsg("return-to-main");LeaveCriticalSection(&lock);reset();U((raceBase+0x1030))=0;}
     else LeaveCriticalSection(&lock);
     return 1;
    }
   }
   if(tx.role==1&&!racing&&mod==37&&state==4&&tx.plan.stage==2&&enoughDrivers225()&&arg[2]&&U(arg[2])==37){
    // Native options store additional drivers, including extra human seats.
    if(U(0x52cb7c)&&U(0x77f918)<=6){
     U(0x77f8fc)=U(0x77f960)=U(0x77f918)=extras();
    }
   }
   result=step(mod,state,arg[2]);
   if(result==2){confirmed=preview81=0;panel81(0);}
   if(mod==37&&result==2&&!racing){
    if(!nativeGrid221(&tx.plan)){tx.plan.stage=2;committing100=0;logmsg("grid-seat-mismatch");LeaveCriticalSection(&lock);return 4;}
    DWORD viewCtx=U(0x52c5d0);
    // A solo host will have one native viewport after the script merge.
    DWORD locals84=viewCtx?U(viewCtx+0x58):0;
    if(tx.role==1&&tx.humans==1&&tx.bots&&pending83==viewCtx)locals84=1;
    mirror222(useMirror222(active,tx.role,locals84));
    publish97(&tx.plan);memset(tx.ghosts,0,sizeof tx.ghosts);memset(rx.ghosts,0,sizeof rx.ghosts);
    applyPaint(&tx.plan);
    if(mapMemory())U((raceBase+0x13c8))=tx.plan.showMap;
    char colors[180];sprintf(colors,"map=%lu paints=%lu,%lu,%lu,%lu,%lu,%lu,%lu,%lu",tx.plan.showMap,tx.plan.paint[0],tx.plan.paint[1],tx.plan.paint[2],tx.plan.paint[3],tx.plan.paint[4],tx.plan.paint[5],tx.plan.paint[6],tx.plan.paint[7]);logmsg(colors);
    char info[220];sprintf(info,"grid round=%lu retry=%lu track=%lu fr3=%lu laps=%lu cars=%lu,%lu,%lu,%lu,%lu,%lu,%lu,%lu",tx.round,tx.retry,tx.plan.track,tx.plan.course97,tx.settings.laps,tx.plan.cars[0],tx.plan.cars[1],tx.plan.cars[2],tx.plan.cars[3],tx.plan.cars[4],tx.plan.cars[5],tx.plan.cars[6],tx.plan.cars[7]);logmsg(info);
    tx.board=(Stand87){0};
    tx.retry=0;tx.loaded=tx.go=tx.delay=gateAt=releaseAt=0;racing=1;startedAt=GetTickCount();joinedAt=0;tx.stop=0;logmsg("armed");}
  }else if(action==18){result=tx.role==2?group(rx.plan.cars[0]):0;if(result==6)result=1;}
  else grid((DWORD)entity,tx.role==1?&tx.plan:&rx.plan);
  LeaveCriticalSection(&lock);return result;
 }
 if(action==16){union {uintptr_t raw;float level;} u;u.raw=(uintptr_t)entity;
  gain=isfinite(u.level)&&u.level>=0&&u.level<=1?u.level:1;return 0;}
 if(page==8&&!active&&worker&&panelInstalled81&&
    ((action>=256&&action<512)||(action>=1&&action<=3))){
  EnterCriticalSection(&lock);
  int used=action>=256?chatKey92(action-256):(chat92.typing||(action!=3&&enterGuard93()));
  LeaveCriticalSection(&lock);
  if(used)return action>=256?-2:8;
 }
 // The first waiting room uses the native LAN screen, before module 21.
 // Consume modal keys here, including Enter, before they can select Next.
 if(page==8&&!active&&worker&&tx.role==1&&panelInstalled81&&
    ((action>=256&&action<512)||(action>=1&&action<=3))){
  int keyboard=action>=256;
  int scan=keyboard?action-256:action==3?1:28;
  EnterCriticalSection(&lock);
  int result=exitKey89(scan);
  if(keyboard&&result)consume90(scan);
  LeaveCriticalSection(&lock);
  if(result==2){
   silence();reset();page=0;U(raceBase+0x1030)=0;U(0x52c838)=1;
   return 0;
  }
  if(result)return keyboard?-2:8;
 }
 if(action>=256&&action<512){
  int scan=action-256,c=character(scan);
  if(page==8&&worker&&scan!=1&&scan!=14){
   EnterCriticalSection(&lock);
   int nav=nav81(scan);
   LeaveCriticalSection(&lock);
   if(nav)return -1;
  }
  if(scan==1||scan==14)action=3;
  else if(scan==0xcb||scan==0xcd||scan==0xd3){
   if(page==11&&(scan==0xcb||scan==0xcd)){players=2+(players-2+(scan==0xcb?limit21-2:1))%(limit21-1);clamp221();}
   else if(page==6&&(scan==0xcb||scan==0xcd)){int max=botLimit221();if(max>1)counter=1+(counter-1+(scan==0xcb?max-1:1))%max;else counter=max;}
   else if(field()&&scan!=0xcd)input(8);
   else return -2;
  }else if(c){
   if(!field())return -2;
   input(c);
  }else return -1;
 }
 if(action==7||action==0){silence();reset();returnPage=0;page=action?0:1;fresh=1;err=0;if(action)return 0;}
 if(action==14){
  if(!active)return 1;
  Options *local=entity;DWORD *limits=(DWORD*)(local+1);
  EnterCriticalSection(&lock);
  Options opt=tx.role==1?*local:rx.settings;
  // Relay uses the host lap selector, validated like a standard race.
  if(tx.role==1)opt.bots=extras();
  int ok=canAdvance225()&&tx.bots<=8-tx.capacity&&!returnCars100&&opt.laps>=1&&opt.laps<=limits[0]&&validLaps(tx.role==1?tx.plan.mode:rx.plan.mode,opt.laps)&&opt.field>=1&&opt.field<=2&&opt.diff>=1&&opt.diff<=limits[1]&&opt.bots==extras();
  if(tx.role==2||tx.plan.stage>=3)ok=0;
  if(ok)ok=tx.plan.stage==2&&selections100(&tx.plan);
  if(ok){committing100=1;*local=opt;tx.settings=opt;
   if(local==(Options*)(raceBase+0x1280))U(0x77f8fc)=opt.bots;
   say("start",NULL);}
  else if(tx.role==1&&tx.plan.stage==2)say("waiting",NULL);
  logmsg(ok?"race-options-ok":"waiting-host-or-incompatible-options");
  LeaveCriticalSection(&lock);return ok;
 }
 if(action==15)return active?tx.seat:-1;
 if(action==13)return active?roleChoice:0;
 if(action==12){
  if(!active)return -1;
  EnterCriticalSection(&lock);int n=extras();logmsg("options");LeaveCriticalSection(&lock);return n;
 }
 if(action==9){
  tune187(entity);
  if(balancedBots98&&!expert) pace98(entity);
  if(!active||!racing||ended||GetTickCount()-startedAt<1300)return 0;
  if(!joinedAt){joinedAt=GetTickCount();logmsg("driving");}
  BYTE *props=((BYTE**)entity)[1],*wrapper=*(BYTE**)(props+0xc8);
  BYTE *body=*(BYTE**)wrapper;int slot=*body;
  if(slot<8&&*(BYTE**)(0x78e7c0+slot*0x14c)==body){
   BYTE *reg=(BYTE*)(0x78e7c0+slot*0x14c);
   EnterCriticalSection(&lock);
   if(!(logged&(1<<slot))){logged|=1<<slot;
    char linebuf[96];sprintf(linebuf,"slot=%d type=%d wrapper=%d",slot,*(int*)(props+0x114),reg==wrapper);logmsg(linebuf);}
   if(slot<tx.humans+tx.bots){int j=slot;
    if(tx.role==2){if(slot==0)j=tx.seat;else if(slot==1)j=0;else if(slot==tx.seat)j=1;}
    if(retired100(j)){
     memset(reg+0x12c,0,7);memset(wrapper+0xec,0,12);
     memset(body+0x638,0,12);memset(body+0x588,0,12);
     // Keep the native driver alive for scoring, never give it AI control.
     U(raceBase+0x9780+4*slot)=U(props+0xcc);
     U(raceBase+0x96e0)|=1u<<slot;
     LeaveCriticalSection(&lock);return catalog97?100:0;
    }
    exchange(j,reg+0x12c,(float*)(wrapper+0xec));pose(j,body);
    if(slot==0){pendingPose=1;SetEvent(wakeNet);}
   }
   LeaveCriticalSection(&lock);
  }return 0;
 }
 if(action==8){
  if(page!=8)return 0;
  EnterCriticalSection(&lock);
  if(tx.role==2&&tx.ready&&canChoose100()){panel81(0);
   tx.ready=1;active=1;page=10;logmsg("auto-enter");
  }else if(GetTickCount()-drawn<200){LeaveCriticalSection(&lock);return 0;}
  LeaveCriticalSection(&lock);
 }
 int before=page,wasReady=0;if(worker){
  EnterCriticalSection(&lock);wasReady=tx.ready;
  // Keep the native Refresh button distinct while looking for the host.
  if(page==8&&panelInstalled81&&!nativeCheck85()&&(action==1||action==2))action=1;
  LeaveCriticalSection(&lock);
 }
 if(action>=1&&action<=3)choose(action);
 if(page!=8)panel81(0);
 if(worker)EnterCriticalSection(&lock);
 if(action>=1&&action<=3)announce(before,action,wasReady);
 else if(action==256+0xcb||action==256+0xcd){
  if(page==11){char cue[3]={'p','0'+players,0};say(cue,NULL);}
  if(page==6){char cue[3]={'b','0'+counter,0};say(cue,NULL);}
 }
 if(action<8){char b[80];sprintf(b,"menu action=%d page=%d",action,page);logmsg(b);}
 if(page>0&&page!=10){display();if(page==8)panel81(1);drawn=GetTickCount();if(entity)memcpy(entity,labels,sizeof labels);}
 if(worker)LeaveCriticalSection(&lock);return page;
}
