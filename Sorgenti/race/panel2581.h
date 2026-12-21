// LAN navigation and snapshot, shared with the native menu renderer.
static int panelInstalled81;
// 409D7A sets the down flag before the hook. Swallowing the event alone
// still promotes it to held at 409EB7 and feeds the menu repeat timer.
// Only clear a fresh press that this dialog has actually consumed.
static volatile DWORD *keys90;
static void consume90(unsigned scan){
 if(keys90&&scan<256&&keys90[scan]==1)keys90[scan]=0;
}
#include "input92.h"
static void panel81(int mode){view81=mode;}
// Shared by the initial room and the in-session room. Called under lock.
 // 0 passes the key on, 1 consumes it, 2 requests the normal room teardown.
static int exitKey89(int scan){
 if(scan==1||scan==14){
  exit89=exit89?EXIT_NONE89:EXIT_CANCEL89;
  armed81=skip81=0;
  return 1;
 }
 if(!exit89)return 0;
 if(scan==0xcb||scan==0xc8)exit89=EXIT_OK89;
 else if(scan==0xcd||scan==0xd0)exit89=EXIT_CANCEL89;
 else if(scan==28||scan==156){
  int yes=exit89==EXIT_OK89;
  exit89=EXIT_NONE89;
  return yes?2:1;
 }
 return 1;
}
static int panelKey81(int scan){
 if(!active||racing||!worker)return 0;
 int used=0;
 EnterCriticalSection(&lock);
 if(view81==1&&chatKey92(scan))used=1;
 else if(lobby81&&tx.role==1){
  int decision=exitKey89(scan);
  if(decision)consume90(scan);
  if(decision==2)hostBack=1;
  else if(decision||hostBack)used=1;
  else if(scan==28||scan==156){if(canAdvance225())skip81=1;}
  else nav81(scan);
  used=1;
 }else if(scan==0x42&&tx.role==2&&!waitMode&&rx.plan.stage==1&&!confirmed){
  preview81=!preview81;used=1; // F8: optional read-only preview while still choosing
 }else if(preview81&&tx.role==2&&rx.plan.stage==1&&!confirmed&&scan!=1&&scan!=14)used=1;
 LeaveCriticalSection(&lock);
 return used;
}
typedef struct {
 DWORD lang,mode,cap,count,humans,seat,picked,mark,confirm,block;
 int host,can,bots,busy,waiting,online,exitChoice;
 char name[8][16];
 DWORD model[8];
 ChatView92 chat;
} Board81;
// Under the room lock. The stock client menu already has both labels.
static int nativeCheck85(void){
 return page==8&&tx.role==2&&!active&&!linked&&!denied81;
}
static int snapshot81(Board81 *s){
 if(!view81||!worker)return 0;
 EnterCriticalSection(&lock);
 if(nativeCheck85()){LeaveCriticalSection(&lock);return 0;}
 memset(s,0,sizeof *s);
 s->lang=menuLang;s->mode=view81;s->host=tx.role==1;
 s->exitChoice=s->host&&s->mode==1?exit89:0;
 s->seat=tx.seat;s->humans=tx.humans;s->cap=tx.capacity;
 s->count=tx.count;s->can=s->host&&canAdvance225();s->online=linked;
 s->bots=tx.bots;s->busy=!s->host&&rx.busy;
 s->waiting=!s->host&&(rx.stop||rx.round==lastRound||rx.plan.stage>=2);
 Frame f=s->host?tx:rx;
 DWORD now=GetTickCount();
 if(s->host)roster81(&f);
 if(denied81){
  LONG ms=(LONG)(blocked81-now);s->block=ms>0?(ms+999)/1000:0;s->mode=3;
 }else if(s->busy||(!s->host&&!linked))s->mode=4;
 if(s->mode==1)snapshotChat92(&s->chat);
 s->picked=f.picked;
 if(s->mode==2&&!s->host&&tx.plan.stage&&tx.seat<8)s->picked|=1u<<tx.seat;
 for(unsigned j=0;j<s->humans&&j<8;j++){
  if(s->mode==2&&s->host&&(s->picked&(1u<<j)))
   s->model[j]=j?guest[j].frame.plan.cars[j]:tx.plan.cars[0];
  const char *name=j?f.names[j-1]:f.name;
  if(j==tx.seat)name=tx.name;
  for(unsigned i=0;i<15&&name[i];i++){
   char c=name[i];s->name[j][i]=((c>='0'&&c<='9')||(c>='A'&&c<='Z')||c=='-'||c=='_')?c:'-';
  }
  if(j&&s->mode==1&&s->host&&selected81&&guest[j].frame.id==selected81){
   s->mark=j;s->confirm=armed81==selected81&&now-armTime81<4500;
  }
 }
 LeaveCriticalSection(&lock);return 1;
}
