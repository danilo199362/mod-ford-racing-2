// Simulate the loader's menu callbacks without launching FR2.
#include "race/race17.c"
static BYTE addon[0xa000];
static WCHAR ui[3][64];
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d: %s\n",__LINE__,#x);return 1;}}while(0)
static int menu224(int a){return Event(a,ui);}
static int label(int i,const char *s){
 WCHAR w[64];
 return MultiByteToWideChar(CP_UTF8,0,s,-1,w,64)>0&&!wcscmp(ui[i],w);
}
int main(void){
 Bind21((DWORD)addon);
 for(int lang=0;lang<9;lang++){
  addon[0x1ff0]=lang<6?lang:0;addon[0x1ff4]=lang<6?0:lang;
  CHECK(menu224(0)==1&&menu224(35)==0&&menu224(6)==1);
  CHECK(label(0," ")&&label(1,TXT(split))&&label(2,TXT(network)));
  CHECK(menu224(1)==10&&menu224(7)==0);
  CHECK(menu224(0)==1&&menu224(2)==2&&menu224(35)==0&&label(1,TXT(host))&&label(2,TXT(client)));
  CHECK(menu224(1)==3&&menu224(1)==5&&label(1,"27602")&&menu224(1)==11);
  CHECK(menu224(1)==6&&menu224(2)==12&&menu224(1)==7&&label(1,TXT(create)));
  CHECK(menu224(3)==12&&menu224(3)==6&&menu224(3)==11&&menu224(3)==5&&menu224(3)==3&&menu224(3)==2);
  CHECK(menu224(2)==3&&menu224(1)==4&&label(0,TXT(ip)));
  for(const char *s="100.85.12.45";*s;s++)input(*s);
  CHECK(menu224(1)==5&&!strcmp(ip,"100.85.12.45")&&label(1,"27602"));
  CHECK(menu224(1)==7&&label(1,TXT(connect))&&menu224(3)==5&&menu224(3)==4&&menu224(3)==3&&menu224(3)==2);
  CHECK(menu224(3)==1&&menu224(35)==0&&label(1,TXT(split))&&label(2,TXT(network)));
  CHECK(menu224(7)==0);
  // Mock the pre-connection tick, both buttons and subsequent room states.
  InitializeCriticalSection(&lock);worker=(HANDLE)1;panelInstalled81=1;voices=0;
  page=8;tx.role=2;tx.humans=1;panel81(1);Board81 board;
  for(int action=1;action<=2;action++){
   CHECK(menu224(action)==8&&!snapshot81(&board)&&!active);
   CHECK(label(0,TXT(network))&&label(1,TXT(check))&&label(2,TXT(refresh)));
   if(lang==3)CHECK(label(1,"VERIFICA")&&label(2,"AGGIORNA"));
  }
  linked=1;CHECK(snapshot81(&board)&&board.mode==1);
  rx.busy=1;CHECK(snapshot81(&board)&&board.mode==4&&board.busy);
  rx.busy=linked=0;denied81=1;CHECK(snapshot81(&board)&&board.mode==3);
  denied81=0;tx.role=1;CHECK(snapshot81(&board)&&board.mode==1&&board.host);
  worker=NULL;DeleteCriticalSection(&lock);panelInstalled81=0;reset();
 }
 puts("OK 25.85 native client Check / Refresh, lobby, busy, removal and host in 9 languages");
 puts("OK two choices, 9 languages, split, host, client, port, 100.x address, return");
 return 0;
}

