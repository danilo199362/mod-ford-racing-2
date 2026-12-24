// Offline test. No registry, game files or running game are required.
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include <wchar.h>
#define COUNT(a) (sizeof(a)/sizeof((a)[0]))
static DWORD raw97,skip97;
static BYTE mem97[0x120000],ad97[0x8000];
static int queue251(DWORD pos,const void *data,DWORD size){
 assert(pos+size<=sizeof mem97);
 memcpy(mem97+pos,data,size);return 1;
}
static int mock97(const char *p,WIN32_FILE_ATTRIBUTE_DATA *a){
 memset(a,0,sizeof *a);a->nFileSizeLow=1;
 return !skip97||!strstr(p,"fontbase");
}
#undef RegOpenKeyExW
#undef RegQueryValueExW
#undef RegCloseKey
#undef GetFileAttributesExA
#define RegOpenKeyExW(a,b,c,d,e) ERROR_SUCCESS
#define RegQueryValueExW(a,b,c,d,e,f) (*(d)=REG_DWORD,memcpy(e,&raw97,4),ERROR_SUCCESS)
#define RegCloseKey(a) ((void)0)
#define GetFileAttributesExA(p,b,a) mock97(p,a)
#include "Language97.h"
int main(void){
 static const DWORD ids[]={9,7,12,16,10,22,5,21,25,0,999};
 static const BYTE native[]={7,9,8};
 static const char *suffix[]={"cz","po","ru"};
 for(int i=0;i<COUNT(ids);i++)for(skip97=0;skip97<2;skip97++)for(int x=0;x<2;x++){
  memset(ad97,0,sizeof ad97);memset(mem97,0,sizeof mem97);raw97=ids[i];
  assert(language97(ad97,x));
  int enabled=i>=6&&i<=8&&!skip97;
  assert(ad97[0x1ff4]==(enabled?i:0));
  assert(ad97[0x1ff0]==0);
  assert(!memcmp(ad97+0x2eec+84,L"RÉGLAGE DE LA COURSE",42));
  if(enabled){
   assert(mem97[0xe0a6]==0xb8&&mem97[0xe0a7]==native[i-6]);
   assert(!strcmp((char*)mem97+0x11acf4+15,suffix[i-6])&&!strcmp((char*)mem97+0x11ad08+15,suffix[i-6]));
   for(int j=0;j<6;j++){
    const wchar_t *s=(const wchar_t*)(ad97+0x2a00+252*j);
    assert(*s&&wcslen(s)<=20);
   }
   for(int j=0;j<3;j++){
    const wchar_t *s=*(const wchar_t**)(ad97+0x6e48+4*j),*d=*(const wchar_t**)(ad97+0x6e00+4*j);
    if(x)assert(s&&*s&&d&&*d);else assert(!s&&!d);
   }
  }else assert(mem97[0xe0aa]==0x89&&!mem97[0x11acf4+15]);
 }
 puts("OK language packs, missing fonts, fallback, with and without expansion");
}
