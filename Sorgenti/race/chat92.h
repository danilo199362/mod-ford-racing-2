// Lobby-only datagrams use the existing peer socket. No change to Frame,
// the expansion ABI, or the race packet cadence. All state under room lock.
enum { CHAT_LEN92=120, CHAT_KEEP92=32, CHAT_QUEUE92=8 };
typedef struct { DWORD seq; BYTE host; char name[16]; WCHAR text[CHAT_LEN92+1]; } Line92;
typedef struct {
 DWORD magic,tag,room,client,epoch,ack,base;
 Line92 line;
} Packet92;
enum { CHAT_UP92=0x32395543, CHAT_DOWN92=0x32394443 };
_Static_assert(sizeof(Packet92)<sizeof(Frame),"chat datagram distinct");
typedef struct {
 Line92 log[CHAT_KEEP92],pending[CHAT_QUEUE92];
 DWORD last,owner,epoch,seen,sent,issued;
 unsigned count,head,queued,scroll;
 int open,typing,guarded,submitting;
 DWORD enterAt;
 WCHAR draft[CHAT_LEN92+1];
} Chat92;
static Chat92 chat92;
typedef struct {
 int visible,typing;
 unsigned count,offset;
 WCHAR draft[CHAT_LEN92+1];
 Line92 lines[9];
} ChatView92;
static int hostRoom92(void){
 return tx.role==1&&!racing&&!hostBack&&!unwind&&!closed81()&&
   (active?lobby81:page==8);
}
static int clientRoom92(void){
 return tx.role==2&&linked&&tx.seat&&!rx.busy&&!denied81&&!racing&&!unwind&&
   !rx.plan.stage&&!rx.stop&&(!active?page==8:view81==1);
}
static int available92(void){
 return hostRoom92()||(clientRoom92()&&chat92.owner==rx.id&&chat92.open&&
    GetTickCount()-chat92.seen<1400);
}
static void cancel92(void){
 chat92.typing=0;chat92.draft[0]=0;chat92.scroll=0;
}
static void snapshotChat92(ChatView92 *p){
 if(!available92())return;
 p->visible=1;p->typing=chat92.typing;
 memcpy(p->draft,chat92.draft,sizeof p->draft);
 p->offset=chat92.scroll;
 for(unsigned i=chat92.scroll;i<chat92.count&&p->count<9;i++)
  p->lines[p->count++]=chat92.log[(chat92.last-i)%CHAT_KEEP92];
}
static int printable92(unsigned c){
 return (c>=32&&c<=126)||(c>=0xc0&&c<=0xff&&c!=0xd7&&c!=0xf7)||c==0xbf||c==0xa1;
}
static int validText92(const WCHAR *w){
 int nonblank=0;
 for(unsigned i=0;i<=CHAT_LEN92;i++){
  if(!w[i])return nonblank;
  if(!printable92(w[i]))return 0;
  if(w[i]!=' ')nonblank=1;
 }
 return 0;
}
static void append92(const char *name,int host,const WCHAR *text){
 Line92 *l=&chat92.log[++chat92.last%CHAT_KEEP92];
 memset(l,0,sizeof *l);l->seq=chat92.last;l->host=host;
 for(int i=0;i<15&&name[i];i++){
  unsigned c=(BYTE)name[i];
  l->name[i]=(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'?c:'-';
 }
 if(!l->name[0])strcpy(l->name,"-");
 wcscpy(l->text,text);
 if(chat92.count<CHAT_KEEP92)chat92.count++;
 if(chat92.scroll&&chat92.scroll+1<chat92.count)chat92.scroll++;
}
static int submit92(const WCHAR *text){
 if(!available92()||!validText92(text))return 0;
 if(tx.role==1){
  append92(tx.name,1,text);
  DWORD now=GetTickCount();
  for(unsigned j=1;j<tx.humans&&j<8;j++)guest[j].chatSent=now-500;
 }
 else{
  if(chat92.queued==CHAT_QUEUE92)return 0;
  Line92 *l=&chat92.pending[(chat92.head+chat92.queued++)%CHAT_QUEUE92];
  *l=(Line92){.seq=++chat92.issued};wcscpy(l->text,text);
  chat92.sent=GetTickCount()-500;
 }
 if(wakeNet)SetEvent(wakeNet);
 return 1;
}
static void send92(Packet92 *p,const struct sockaddr_in *dest){
 p->magic=MAGIC;
 if(sendto(sock,(const char*)p,sizeof *p,0,(const struct sockaddr*)dest,sizeof *dest)==SOCKET_ERROR)sendErrors++;
}
static int sameAddr92(const struct sockaddr_in *a,const struct sockaddr_in *b){
 return a->sin_addr.s_addr==b->sin_addr.s_addr&&a->sin_port==b->sin_port;
}
static void receive92(const Packet92 *p,const struct sockaddr_in *a,DWORD now){
 if(p->magic!=MAGIC||!p->epoch)return;
 const Line92 *l=&p->line;
 if(tx.role==1){
  if(p->tag!=CHAT_UP92||p->room!=tx.id||!hostRoom92()||
     !chat92.open||p->epoch!=chat92.epoch)return;
  for(unsigned j=1;j<tx.humans&&j<8;j++){
   Guest *g=&guest[j];
   if(!g->admitted||g->frame.id!=p->client||g->frame.echo!=tx.id||
      !sameAddr92(a,&g->addr)||!g->chatInit)continue;
   if(p->ack==g->chatAck+1&&p->ack<=chat92.last){
    g->chatAck=p->ack;
    if(g->chatAck<chat92.last)g->chatSent=now-500;
   }
   // Sender name and role always come from the admitted room slot.
   if(l->seq&&l->seq==g->chatIn)g->chatSent=now-500;
   if(l->seq&&l->seq>g->chatIn&&validText92(l->text)){
    append92(g->frame.name,0,l->text);g->chatIn=l->seq;
    g->chatSent=now-500;
   }
   return;
  }
  return;
 }
 if(p->tag!=CHAT_DOWN92||p->room!=rx.id||p->client!=tx.id||
    !sameAddr92(a,&peer)||!clientRoom92()||!rx.id)return;
 if(chat92.owner!=rx.id){memset(&chat92,0,sizeof chat92);chat92.owner=rx.id;}
 if((LONG)(p->epoch-chat92.epoch)<0)return;
 // If the close packet was lost, never replay a draft from a prior lobby.
 if(chat92.epoch&&chat92.epoch!=p->epoch){chat92.queued=0;cancel92();}
 chat92.epoch=p->epoch;chat92.seen=now;
 chat92.open=(p->epoch&1)!=0;
 if(!chat92.open){cancel92();chat92.queued=0;return;}
 if(chat92.queued&&p->ack==chat92.pending[chat92.head].seq){
  chat92.head=(chat92.head+1)%CHAT_QUEUE92;chat92.queued--;chat92.sent=now-500;
 }
 // Skip pre-join messages and messages no longer in the bounded ring.
 if(p->base>chat92.last){chat92.last=p->base;chat92.count=chat92.scroll=0;}
 if(l->seq&&l->seq==chat92.last+1&&l->host<=1&&validText92(l->text)){
  append92(l->name,l->host,l->text);chat92.sent=now-500;
 }
}
// Lobby only. Mirror the same numbered packet inside the unused pose
// space of the roster frame. No change to Frame length or race traffic.
// Both paths go through receive92 and share one acknowledgement cursor.
_Static_assert(sizeof(Packet92)<=sizeof(((Frame*)0)->pose),"lobby payload");
static Packet92 down93(Guest *g){
 Packet92 p={.tag=CHAT_DOWN92,.room=tx.id,.client=g->frame.id,.epoch=chat92.epoch,
             .ack=g->chatIn,.base=g->chatAck};
 if(chat92.open&&g->chatAck<chat92.last)
  p.line=chat92.log[(g->chatAck+1)%CHAT_KEEP92];
 return p;
}
static Packet92 up93(void){
 Packet92 p={.tag=CHAT_UP92,.room=rx.id,.client=tx.id,.epoch=chat92.epoch,.ack=chat92.last};
 if(chat92.queued)p.line=chat92.pending[chat92.head];
 return p;
}
static int lobbyFrame93(const Frame *f){
 return !f->poses&&!f->mask&&!f->busy&&!f->bye&&!f->plan.stage&&f->seat&&f->seat<8;
}
static int transmit93(const Frame *f,const struct sockaddr_in *dest,Guest *g){
 if(!racing&&lobbyFrame93(f)){
  int send=g?(hostRoom92()&&chat92.open&&g->admitted&&g->chatInit&&
              g->frame.echo==tx.id&&g->frame.id==f->echo):
             (clientRoom92()&&chat92.open&&chat92.owner==rx.id);
  if(send){
   Frame copy=*f;
   Packet92 p=g?down93(g):up93();
   p.magic=MAGIC;
   memcpy(copy.pose,&p,sizeof p);
   return transmit(&copy,dest);
  }
 }
 return transmit(f,dest);
}
static void rosterChat93(Frame *f,const struct sockaddr_in *a,DWORD now){
 if(racing||!lobbyFrame93(f))return;
 Packet92 p;memcpy(&p,f->pose,sizeof p);
 if(p.magic!=MAGIC)return;
 if(tx.role==2){
  if(p.tag!=CHAT_DOWN92||rx.id!=f->id||rx.seq!=f->seq||f->echo!=tx.id)return;
 }else{
  Guest *g=guest+f->seat;
  if(p.tag!=CHAT_UP92||f->echo!=tx.id||g->frame.id!=f->id||g->frame.seq!=f->seq||
     p.client!=f->id||!sameAddr92(&g->addr,a))return;
 }
 receive92(&p,a,now);
}

static void tickChat92(DWORD now){
 if(tx.role==1){
  int room=hostRoom92(),change=room!=chat92.open;
  if(change){chat92.open=room;chat92.epoch++;if(!room)cancel92();}
  if(!room&&!change)return;
  for(unsigned j=1;j<tx.humans&&j<8;j++){
   Guest *g=&guest[j];
   if(!g->admitted||g->frame.echo!=tx.id||!g->frame.id)continue;
   if(!g->chatInit){g->chatAck=chat92.last;g->chatInit=1;g->chatSent=now-500;}
   if(chat92.last-g->chatAck>chat92.count)g->chatAck=chat92.last-chat92.count;
   int sendLine=room&&g->chatAck<chat92.last;
   if(!change&&now-g->chatSent<(sendLine?65u:350u))continue;
   Packet92 p=down93(g);
   send92(&p,&g->addr);g->chatSent=now;
  }
 }else{
  if(!clientRoom92()||!chat92.open||chat92.owner!=rx.id){
   cancel92();chat92.queued=0;return;
  }
  // Missing chat heartbeats alone must not flush pending messages.
  // The actual session, seat and epoch still have to match.
  if(now-chat92.sent<(chat92.queued?130u:350u))return;
  Packet92 p=up93();
  send92(&p,&peer);chat92.sent=now;
 }
}
