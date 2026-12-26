// Isolated x86 test, run from a temporary build directory.
#undef NDEBUG
#define LAB
#define BOT_MENU_TEST
#include <windows.h>
#include <stdio.h>
#include <assert.h>
#include "menus.h"
static int balancedBots98;
static DWORD row[4],value[4],help[4],root;
static WCHAR names[3][64];
static DWORD *lookup261(DWORD at){
 static DWORD clr=1,set=2,button,number,bar;
 if(at==0x77ae88+8)return &clr;
 if(at==0x77aeac+8)return &set;
 if(at==0x77f73c){button=(DWORD)row;return &button;}
 if(at==0x77f724){number=(DWORD)value;return &number;}
 if(at==0x52ca94){bar=(DWORD)&root;return &bar;}
 return (DWORD*)at;
}
#define U(a) (*lookup261((DWORD)(a)))
static DWORD mock261(DWORD fn,DWORD w,DWORD arg){
 if(fn==0x474c10){assert(w==(DWORD)&root&&arg==0x1a5);return 0;}
 if(fn==0x458ed0){assert(!wcscmp((WCHAR*)arg,L"HELPBAR"));return (DWORD)help;}
 int i=w==(DWORD)row?0:w==(DWORD)value?1:w==(DWORD)help?2:-1;
 assert(i>=0);
 if(fn==1){assert(!arg);names[i][0]=0;}
 else{assert(fn==2&&!*names[i]);wcscpy(names[i],(WCHAR*)arg);}
 return 0;
}
#define GAMECALL261(fn,obj,arg) mock261(fn,obj,arg)
#include "race/botMenu261.h"
int main(void){
 WCHAR here[MAX_PATH],user[MAX_PATH];
 assert(GetCurrentDirectoryW(MAX_PATH,here));
 assert(SetEnvironmentVariableW(L"LOCALAPPDATA",here));
 assert(CreateDirectoryW(L"FR2Mod",NULL));
 assert(readChoice261()==1);
 assert(WritePrivateProfileStringW(L"Patch",L"ReverseAIBraking",L"0",config261));
 assert(WritePrivateProfileStringW(L"Patch",L"BalancedBots",L"0",config261));
 balancedBots98=readChoice261();assert(!balancedBots98);
 row[0]=value[0]=help[0]=2;
 for(testLang=0;testLang<9;testLang++){
  showChoice261();helpChoice261();
  assert(*names[0]&&*names[1]&&*names[2]);
  if(testLang==3)assert(!wcscmp(names[0],L"BILANCIAMENTO BOT")&&!wcscmp(names[1],L"ORIGINALE"));
  WCHAR before[64];wcscpy(before,names[1]);
  toggleChoice261(3);showChoice261();
  assert(!session261&&balancedBots98&&readChoice261()&&wcscmp(before,names[1]));
  if(testLang==3)assert(!wcscmp(names[1],L"DINAMICO"));
  toggleChoice261(3);showChoice261();
  assert(!session261&&balancedBots98==2&&readChoice261()==2&&wcscmp(before,names[1]));
  if(testLang==3)assert(!wcscmp(names[1],L"ADATTIVO"));
  toggleChoice261(3);showChoice261();
  assert(!session261&&!balancedBots98&&!readChoice261()&&!wcscmp(before,names[1]));
  toggleChoice261(2);assert(readChoice261()==2);
  toggleChoice261(2);assert(readChoice261()==1);
  toggleChoice261(2);assert(readChoice261()==0);
  toggleChoice261(4);assert(!balancedBots98);
 }
 assert(choice262(9)==1);
 assert(!GetPrivateProfileIntW(L"Patch",L"ReverseAIBraking",1,config261));
 assert(userFile261(user,0)&&GetFileAttributesW(user)==INVALID_FILE_ATTRIBUTES);
 assert(SetFileAttributesW(config261,FILE_ATTRIBUTE_READONLY));
 toggleChoice261(3);
 assert(!session261&&readChoice261()==1&&GetFileAttributesW(user)!=INVALID_FILE_ATTRIBUTES);
 assert(SetFileAttributesW(config261,FILE_ATTRIBUTE_NORMAL));
 assert(GetPrivateProfileIntW(L"Patch",L"BalancedBots",2,config261)==0);
 toggleChoice261(3);assert(!session261&&readChoice261()==2);
 toggleChoice261(3);assert(!session261&&!readChoice261());
 assert(SetFileAttributesW(user,FILE_ATTRIBUTE_READONLY));
 toggleChoice261(3);assert(session261&&balancedBots98&&!readChoice261());
 assert(SetFileAttributesW(user,FILE_ATTRIBUTE_NORMAL));
 puts("GMOPT: 9 languages, original/dynamic/adaptive, reload, personal settings and protected folders OK");
 return 0;
}
