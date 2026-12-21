// Protected by the room lock. Admission closes on the host's first car,
// independently from the later point at which the grid becomes immutable.
static int closed81(void){return frozen100()||tx.plan.stage>=1;}
static int lobby81,view81,preview81;
enum { EXIT_NONE89,EXIT_CANCEL89,EXIT_OK89 };
static int exit89;
static DWORD selected81,armed81,armTime81,blocked81;
static int denied81,skip81;
static void panel81(int mode);
static int panelKey81(int scan);
typedef struct {DWORD ip,at,token;} Block81;
static Block81 blockedList81[64];
static unsigned write81;
static DWORD token81;
static void clear81(void){
 exit89=EXIT_NONE89;
 lobby81=view81=preview81=denied81=skip81=0;
 selected81=armed81=armTime81=blocked81=write81=0;
 memset(blockedList81,0,sizeof blockedList81);
}
static unsigned cooldown81(DWORD ip,DWORD token,DWORD now){
 unsigned remaining=0;
 for(unsigned i=0;i<64;i++){
  Block81 b=blockedList81[i];DWORD age=now-b.at;
  if(!b.ip)continue;
  if(age>=30000){blockedList81[i].ip=0;continue;}
  // Local test peers often share an address. Never remove an existing peer.
  if((b.token&&b.token==token)||(ip==b.ip&&ntohl(ip)!=INADDR_LOOPBACK)){
   unsigned sec=(30999-age)/1000;if(sec>remaining)remaining=sec;
  }
 }
 return remaining;
}
static void reject81(const Frame *f,const struct sockaddr_in *dest,unsigned seconds){
 Frame out={0};out.magic=MAGIC;out.role=1;out.id=tx.id;out.echo=f->id;
 out.token=f->token;out.excluded=(BYTE)seconds;out.bye=1;
 transmit(&out,dest);
}
static void roster81(Frame *out){
 out->picked=tx.plan.stage?1:0;
 memset(out->names,0,sizeof out->names);
 for(unsigned j=1;j<tx.humans&&j<8;j++){
  Frame *f=&guest[j].frame;
  if(!guest[j].admitted||retired100(j))continue;
  memcpy(out->names[j-1],f->name,15);
  if(tx.plan.stage&&f->round==tx.round&&f->seat==j&&
     f->plan.stage&&f->plan.cars[0]==tx.plan.cars[0]&&f->plan.cars[j]&&
     (!stockId91(tx.plan.cars[0])||f->plan.cars[j]==tx.plan.cars[0]))
   out->picked|=1u<<j;
 }
}
static int kick81(DWORD id,DWORD now){
 if(tx.role!=1||!id||closed81()||(!lobby81&&(page!=8||active)))return 0;
 for(unsigned i=1;i<tx.humans;i++){
  Guest *g=guest+i;
  if(!g->admitted||g->frame.id!=id)continue;
  blockedList81[write81++%64]=(Block81){g->addr.sin_addr.s_addr,now,g->frame.token};
  for(int n=0;n<3;n++)reject81(&g->frame,&g->addr,30);
  leave100(i);selected81=armed81=0;logmsg("lobby-kick");return 1;
 }
 return 0;
}
static int nav81(int scan){
 if(tx.role!=1||closed81()||(!lobby81&&(page!=8||active)))return 0;
 DWORD now=GetTickCount();
 int j=0,n=(int)tx.humans-1;
 if(scan!=0xcb&&scan!=0xcd&&scan!=0xc8&&scan!=0xd0&&scan!=0xd3)return 0;
 if(n<=0)return 1;
 for(int k=1;k<=n;k++)if(guest[k].frame.id==selected81)j=k;
 if(scan==0xd3){
  if(!j)return 1;
  if(armed81==selected81&&now-armTime81>=250&&now-armTime81<4500){
   if(kick81(selected81,now))hostTick100(now);
  }else if(armed81!=selected81||now-armTime81>=4500){
   armed81=selected81;armTime81=now;
  }
 }else{
  int back=scan==0xcb||scan==0xc8;
  j=back?(j<=1?n:j-1):(j>=n?1:j+1);
  selected81=guest[j].frame.id;armed81=0;
 }
 return 1;
}

