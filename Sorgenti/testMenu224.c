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
 for(int lang=0;lang<6;lang++){
  addon[0x1ff0]=lang;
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
 }
 puts("OK two choices, 6 languages, split, host, client, port, 100.x address, return");
 return 0;
}

