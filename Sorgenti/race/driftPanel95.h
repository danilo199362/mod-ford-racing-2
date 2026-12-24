// Screen positions are measured in the active player's viewport.
typedef struct {float box[4];DWORD view,points,combo,remaining,lap,late,notice,done;} Hud95;
static void display95(const Hud95 *h){
 if(!h||!drift95.on||h->view>1||!U(0x528f24))return;
 int k=drift95.network?drift95.seat:h->view;
 float l=h->box[0],t=h->box[1],r=h->box[2],b=h->box[3];
 if(!(l>=0&&t>=0&&r<=1&&b<=1&&r-l>.24f&&b-t>.24f))return;
 DWORD font=U(0x528f30),data=U(0x528f28),color=U(0x54c150),style=U(0x54c14c);
 int x=(int)((l+r)*320),y=(int)(480*t)+26;
 char first[64],second[64];
 snprintf(first,sizeof first,"DRIFT  %lu  X%lu",h->points,h->combo);
 if(h->done)snprintf(second,sizeof second,"%s   %u/%u",TXT(finish97),drift95.board.rank[k],drift95.count);
 else if(h->late)snprintf(second,sizeof second,"%lu/%u    +0 PT",h->lap,drift95.laps);
 else snprintf(second,sizeof second,"%lu/%u    %lu:%02lu",h->lap,drift95.laps,h->remaining/60,h->remaining%60);
 label82(x-93,x+93,y,0,1,YELLOW82,first);
 label82(x-93,x+93,y+18,0,1,h->late?0xffff8855:WHITE82,second);
 if(h->notice>0&&h->notice<=3&&!h->late&&!h->done){
  const char *msg[]={TXT(nice97),TXT(great97),TXT(wow97)};
  label82(x-110,x+110,y+38,0,1,ICE82,msg[h->notice-1]);
 }
 U(0x528f30)=font;U(0x528f28)=data;U(0x54c150)=color;U(0x54c14c)=style;
}
static void results95(void){
 Drift95 *d=&drift95;
 if(!d->show||!d->board.done||!U(0x528f24))return;
 DWORD font=U(0x528f30),data=U(0x528f28),color=U(0x54c150),style=U(0x54c14c);
 int y=165;
 rect89(50,102,540,274,0xf0142335);
 label82(80,560,130,0,2,YELLOW82,"DRIFT");
 for(unsigned rank=1;rank<=d->count;rank++)for(unsigned i=0;i<d->count;i++)if(d->board.rank[i]==rank){
  char name[64],value[40];
  DWORD c=rank==1?YELLOW82:i==d->seat?ICE82:WHITE82;
  snprintf(name,sizeof name,"%u.   %s",rank,d->tags[i]);
  if(!(d->board.arrived&(1u<<i)))strcpy(value,"DNF");
  else snprintf(value,sizeof value,"%lu PT",d->marks[i].points);
  label82(88,395,y,-1,2,c,name);label82(398,552,y,1,2,c,value);y+=26;
 }
 U(0x528f30)=font;U(0x528f28)=data;U(0x54c150)=color;U(0x54c14c)=style;
}
