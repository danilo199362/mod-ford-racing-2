// Fit to the current native font, including very wide 120-character messages.
// The latest post is always at the bottom. PgUp/PgDn move by a whole post.
static unsigned wrap92(const WCHAR *text,WCHAR rows[8][96]){
 unsigned used=0;
 font82(1);
 while(*text&&used<8){
  WCHAR *out=rows[used++];unsigned n=0,space=0,hi=(unsigned)wcslen(text);
  if(hi>94)hi=94;
  // Measure whole prefixes in logarithmic time rather than once per glyph.
  while(n<hi){
   unsigned mid=(n+hi+1)/2;
   memcpy(out,text,mid*sizeof(WCHAR));out[mid]=0;
   if(extent82(out)<=349.f)n=mid;else hi=mid-1;
  }
  if(!n)n=1;
  memcpy(out,text,n*sizeof(WCHAR));
  for(unsigned j=1;j<n;j++)if(text[j]==' ')space=j;
  if(text[n]&&space>n*2/3&&space>=15)n=space;
  out[n]=0;text+=n;
  while(*text==' ')text++;
 }
 return used;
}
static void drawChat92(const Board81 *s,unsigned n){
 const ChatView92 *p=&s->chat;
 char b[96];
 rect89(28,134,211,214,0x50000000);
 rect89(241,134,371,214,0x67081422);
 rect89(239,134,2,214,0x88d8eaf2);
 label82(37,232,146,-1,1,ICE82,TXT(left81));
 label82(251,383,146,-1,1,ICE82,"CHAT");
 if(p->offset)snprintf(b,sizeof b,"PG UP / DN   -%u",p->offset);
 else snprintf(b,sizeof b,"%s",p->count?"PG UP / DN":"");
 label82(385,602,146,1,1,ICE82,b);
 for(unsigned j=0;j<n;j++){
  int y=168+j*20,focus=j&&s->mark==j;
  if(focus)rect89(28,y-10,211,20,0xaa000000);
  int who=!j||j==s->seat;
  label82(37,who?174:231,y,-1,1,focus||!j?YELLOW82:WHITE82,s->name[j]);
  if(who)label82(177,232,y,1,1,j?ICE82:YELLOW82,j?TXT(you81):TXT(host));
 }
 int y=305;
 for(unsigned i=0;i<p->count&&y>=179;i++){
  const Line92 *l=p->lines+i;
  WCHAR rows[8][96];
  unsigned count=wrap92(l->text,rows);
  if(y-(int)count*18<159&&i)break;
  int top=y-(int)count*18;
  if(top<159)top=159;
  snprintf(b,sizeof b,"%s%s",l->host?"HOST  -  ":"",l->name);
  label82(251,602,top,-1,1,l->host?YELLOW82:ICE82,b);
  for(unsigned k=0;k<count&&top+18<=307;k++){
   top+=18;field82(251,602,top,-1,1,WHITE82,rows[k]);
  }
  y-=(count+1)*18+3;
 }
 rect89(244,318,365,28,0x99000000);
 if(!p->typing){
  snprintf(b,sizeof b,"T    %s",TXT(write92));
  label82(252,602,332,-1,1,YELLOW82,b);
 }else{
  int len=(int)wcslen(p->draft),first=len>90?len-90:0;
  WCHAR tail[96];font82(1);
  int hi=len;
  while(first<hi){
   int mid=(first+hi)/2;
   wcscpy(tail,p->draft+mid);wcscat(tail,L"_");
   if(extent82(tail)>253.f)first=mid+1;else hi=mid;
  }
  wcscpy(tail,p->draft+first);wcscat(tail,L"_");
  field82(252,507,332,-1,1,WHITE82,tail);
  snprintf(b,sizeof b,"%d/120",len);
  label82(510,602,332,1,1,YELLOW82,b);
 }
}
