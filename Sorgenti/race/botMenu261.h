// GMOPT.UI on PC already has a complete, hidden row above DRIVING.
// Reuse that row's button, value, highlights, arrows and navigation.
// Never touch the native autosave flag or the driver's saved options.
static const WCHAR config261[]=L".\\FR2Mod\\Config.ini";
static int session261;
static int userFile261(WCHAR out[MAX_PATH],int create){
 WCHAR dir[MAX_PATH],base[MAX_PATH];
 DWORD n=GetFullPathNameW(config261,MAX_PATH,dir,NULL);
 DWORD m=GetEnvironmentVariableW(L"LOCALAPPDATA",base,MAX_PATH);
 if(!n||n>=MAX_PATH||!m||m>=MAX_PATH-42)return 0;
 for(DWORD i=0;i<n;i++)if(dir[i]>=L'A'&&dir[i]<=L'Z')dir[i]+=32;
 DWORD tag=2166136261u;
 for(DWORD i=0;i<n;i++)tag=(tag^dir[i])*16777619u;
 wcscat(base,L"\\FR2Mod");
 if(create&&!CreateDirectoryW(base,NULL)&&GetLastError()!=ERROR_ALREADY_EXISTS)return 0;
 return swprintf(out,MAX_PATH,L"%ls\\Bots-%08lX.ini",base,tag)>0;
}
static int choice262(UINT v){return v<=2?(int)v:1;}
static int readChoice261(void){
 WCHAR user[MAX_PATH];
 int initial=choice262(GetPrivateProfileIntW(L"Patch",L"BalancedBots",1,config261));
 if(userFile261(user,0)&&GetFileAttributesW(user)!=INVALID_FILE_ATTRIBUTES)
  return choice262(GetPrivateProfileIntW(L"Patch",L"BalancedBots",initial,user));
 return initial;
}
static int storeChoice261(const WCHAR *path,int enabled){
 return WritePrivateProfileStringW(L"Patch",L"BalancedBots",enabled==2?L"2":enabled?L"1":L"0",path)
     && GetPrivateProfileIntW(L"Patch",L"BalancedBots",3,path)==(UINT)enabled;
}
static int persist261(int enabled){
 WCHAR user[MAX_PATH];
 // If a protected installation has already used its per-user preference,
 // keep using that same file when running with different permissions.
 if(userFile261(user,0)&&GetFileAttributesW(user)!=INVALID_FILE_ATTRIBUTES)
  return storeChoice261(user,enabled);
 if(storeChoice261(config261,enabled))return 1;
 return userFile261(user,1)&&storeChoice261(user,enabled);
}
#ifndef BOT_MENU_TEST
#define GAMECALL261(fn,obj,arg) invoke261(fn,obj,arg)
static DWORD invoke261(DWORD fn,DWORD obj,DWORD arg){
 __asm__ volatile("call *%2":"+a"(obj),"+d"(arg):"r"(fn):"ecx","memory","cc",
   "xmm0","xmm1","xmm2","xmm3","xmm4","xmm5","xmm6","xmm7");
 return obj;
}
#endif
static void caption261(DWORD widget,const char *utf8){
 WCHAR text[64];
 if(!widget||U(widget)>=9||!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,utf8,-1,text,64))return;
 DWORD kind=4*U(widget),clear=U(0x77ae88+kind),set=U(0x77aeac+kind);
 if(!clear||!set)return;
 GAMECALL261(clear,widget,0);
 GAMECALL261(set,widget,(DWORD)text);
}
__attribute__((used,noinline)) static void showChoice261(void){
 caption261(U(0x77f73c),TXT(balance261));
 caption261(U(0x77f724),balancedBots98==2?TXT(adaptive262):balancedBots98?TXT(dynamic261):TXT(original261));
}
__attribute__((used,noinline)) static void helpChoice261(void){
 DWORD root=U(0x52ca94);
 if(!root)return;
 // Initialize the native bar with a short entry to reset any previous scroll.
 GAMECALL261(0x474c10,root,0x1a5);
 DWORD help=GAMECALL261(0x458ed0,root,(DWORD)L"HELPBAR");
 caption261(help,session261?TXT(session261):balancedBots98==2?TXT(follow262):TXT(hint261));
}
__attribute__((used,noinline)) static void toggleChoice261(DWORD direction){
 if(direction!=2&&direction!=3)return;
 balancedBots98=(balancedBots98+(direction==2?2:1))%3;
 session261=!persist261(balancedBots98);
 helpChoice261();
}
#ifndef BOT_MENU_TEST
// Resume at the game's common refresh, sound and focus paths respectively.
#define BRIDGE261(name,body,address,args) \
 __attribute__((naked)) static void name(void){ \
 __asm__ volatile("pushfl; pushal; cld; mov %esp,%ebx; sub $528,%esp; and $-16,%esp; " \
  "fxsave (%esp); fninit; sub $16,%esp; " args "call _" #body "; add $16,%esp; fxrstor (%esp); mov %ebx,%esp; popal; popfl; " \
  "mov $" #address ",%eax; jmp *%eax"); }
BRIDGE261(displayRow261,showChoice261,0x47f14d,"")
BRIDGE261(changeRow261,toggleChoice261,0x47f509,"mov (%edx),%eax; mov %eax,(%esp); ")
BRIDGE261(focusRow261,helpChoice261,0x47f5b6,"")
#undef BRIDGE261
static void installChoice261(void){
 static int tried;
 if(tried||!raceBase)return;
 tried=1;
 if(GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe"))return;
 BYTE *hide=(BYTE*)0x47eeca;
 if(memcmp(hide-3,"\x83\xfb\x01\x75\xaf",5)||
    U(0x47f03c)!=0x47f2b7||U(0x47f3f8)!=0x47f4f5||U(0x47f410)!=0x47f5bf||
    U(0x47f14d)!=0x388d148b||U(0x47f509)!=0x6b8||U(0x47f5b6)!=0xfffa95e8){
  logmsg("GMOPT: unexpected game options layout");return;
 }
 DWORD saved[2],tmp;
 BYTE *base=(BYTE*)0x47e000;
 if(!VirtualProtect(base,4096,PAGE_EXECUTE_READWRITE,saved))return;
 if(!VirtualProtect(base+4096,4096,PAGE_EXECUTE_READWRITE,saved+1)){
  VirtualProtect(base,4096,saved[0],&tmp);return;
 }
 U(0x47f03c)=(DWORD)displayRow261;
 U(0x47f3f8)=(DWORD)changeRow261;
 U(0x47f410)=(DWORD)focusRow261;
 *hide=0xeb;
 FlushInstructionCache(GetCurrentProcess(),base,8192);
 for(int i=0;i<2;i++)VirtualProtect(base+4096*i,4096,saved[i],&tmp);
}
#endif
