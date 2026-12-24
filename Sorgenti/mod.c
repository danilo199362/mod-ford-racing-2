/* FR2 PC 2004 only. Called once by Ultimate ASI Loader outside DllMain.
   25.2 owns dispatch, both render paths, memory and the expansion interface. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <wchar.h>
#include "data.h"
#define COUNT(x) (sizeof(x)/sizeof(x[0]))
static const wchar_t cfg[]=L".\\FR2Mod\\Config.ini";
static int enabled(const wchar_t *key){return GetPrivateProfileIntW(L"Patch",key,1,cfg)!=0;}
static void report(const char *msg){
 if(!enabled(L"StartupLog"))return;
 FILE *f=fopen("FR2Mod\\Startup.log","w");
 if(f){fprintf(f,"FR2 25.2 / PC 2004\n%s\n",msg);fclose(f);}
}
static int original(const wchar_t *path){
 HCRYPTPROV provider=0;HCRYPTHASH hash=0;BYTE sum[32],buf[8192];DWORD n=32;
 FILE *f=_wfopen(path,L"rb");
 if(!f)return 0;
 int ok=CryptAcquireContextW(&provider,NULL,NULL,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)
        &&CryptCreateHash(provider,CALG_SHA_256,0,0,&hash);
 size_t got;
 while(ok&&(got=fread(buf,1,sizeof buf,f)))ok=CryptHashData(hash,buf,got,0);
 ok=ok&&!ferror(f)&&CryptGetHashParam(hash,HP_HASHVAL,sum,&n,0)&&n==32&&!memcmp(sum,expected,n);
 if(hash)CryptDestroyHash(hash);
 if(provider)CryptReleaseContext(provider,0);
 fclose(f);return ok;
}
#include "host251.h"
typedef struct { DWORD rva,n,index; } Write251;
static Write251 plan[2048];
static BYTE values[32768];
static DWORD used,items;
static int __cdecl queue251(DWORD rva,const void *data,DWORD size){
 if(!size||!data||rva<0x1000||rva>=0x136000||size>0x136000-rva||
    items==COUNT(plan)||size>sizeof values-used)return 0;
 // The patch owns both native rendering sites.
 if((rva<0x384e1&&rva+size>0x384dc)||(rva<0x38522&&rva+size>0x3851d))return 0;
 plan[items++]=(Write251){rva,size,used};
 memcpy(values+used,data,size);used+=size;return 1;
}
#include "Language97.h"
static HMODULE localModule(const wchar_t *dir,const wchar_t *file){
 wchar_t full[MAX_PATH];
 if(wcslen(dir)+wcslen(file)+1>=MAX_PATH)return NULL;
 wcscpy(full,dir);wcscat(full,file);return LoadLibraryW(full);
}
static Dispatch25 core251;
static int __cdecl stock251(int action,void *entity){
 return action==203?0:core251(action,entity);
}
__declspec(dllexport) void __cdecl InitializeASI(void){
 static LONG once;
 if(InterlockedExchange(&once,1))return;
 wchar_t path[MAX_PATH];
 DWORD len=GetModuleFileNameW(NULL,path,MAX_PATH);
 if(!len||len>=MAX_PATH)return;
 wchar_t *name=wcsrchr(path,L'\\');
 if(!name||_wcsicmp(name+1,L"fr2.exe"))return;
 BYTE *base=(BYTE*)GetModuleHandleW(NULL);
 if(!original(path)||base!=(BYTE*)0x400000)return;
 *name=0;
 if(!SetCurrentDirectoryW(path))return;
 if(GetFileAttributesW(cfg)==INVALID_FILE_ATTRIBUTES)return;
 if(!enabled(L"Enabled")){report("OFF");return;}
 int rev=enabled(L"ReverseTracks"),hard=enabled(L"SuperHard");
 const wchar_t *files[]={L"UI\\LAN10.UI",L"UI\\NET19.UI",L"UI\\R18H.UI",L"FR2Mod\\FR2Race21.dll"};
 for(unsigned i=0;i<COUNT(files);i++)if(GetFileAttributesW(files[i])==INVALID_FILE_ATTRIBUTES){
  report("OFF - installazione incompleta");return;
 }
 BYTE *addon=VirtualAlloc(NULL,0x97000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
 if(!addon){report("OFF - memoria insufficiente");return;}
 memcpy(addon,extra,sizeof extra);
 memcpy(addon+0x77580,projection,sizeof projection);
 DWORD delta=(DWORD)addon-0x7b0000;
 for(unsigned k=0;k<COUNT(absolute);k++){
  DWORD word;memcpy(&word,addon+absolute[k],4);word+=delta;memcpy(addon+absolute[k],&word,4);
 }
 for(unsigned k=0;k<COUNT(external);k++){
  DWORD word;memcpy(&word,addon+external[k],4);word-=delta;memcpy(addon+external[k],&word,4);
 }
 HMODULE race=localModule(path,L"\\FR2Mod\\FR2Race21.dll");
 HMODULE lan=localModule(path,L"\\plugins\\FR2Lan25.asi");
 if(!race||!lan)goto fail;
 void (__cdecl *bindRace)(DWORD)=(void*)GetProcAddress(race,"Bind21");
 core251=(void*)GetProcAddress(race,"Event");
 BindLan25Fn connect=(void*)GetProcAddress(lan,"BindLan25");
 if(!bindRace||!core251||!connect)goto fail;
 bindRace((DWORD)addon);
 DrawLan25 draw=NULL;
 Dispatch25 shared=connect((DWORD)addon,stock251,&draw);
 if(!shared)goto fail;
 Dispatch25 event=shared;
 int expanded=GetFileAttributesW(L"FR2Mod\\FR2X82.dll")!=INVALID_FILE_ATTRIBUTES;
 if(expanded){
  HMODULE x=localModule(path,L"\\FR2Mod\\FR2X82.dll");
  Register251 attach=x?(void*)GetProcAddress(x,"RegisterExpansion251"):NULL;
  event=x?(void*)GetProcAddress(x,"Event"):NULL;
  const Host251 api={API251,sizeof(Host251),addon,shared,draw,queue251};
  if(!attach||!event||!attach(&api))goto fail;
 }
 if(!language97(addon,expanded))goto fail;
 memcpy(addon+0x1000,&event,4);
 // Keep the 20.1 menu layout. Skip selection of the disabled values.
 if(!rev)addon[0x20b8]=0xeb;
 if(!hard)addon[0x3707]=0xeb;
 DWORD tmp;
 if(!VirtualProtect(addon,4096,PAGE_EXECUTE_READ,&tmp)||
    !VirtualProtect(addon+8192,0x7000,PAGE_EXECUTE_READ,&tmp)||
    !VirtualProtect(addon+0x71000,0x7000,PAGE_EXECUTE_READ,&tmp))goto fail;
 // Acquire every affected page before making any change. Never touch the disk image.
 DWORD old[0x136]={0};
 int committed=0;
 for(unsigned i=0;i<COUNT(edits)+items;i++){
  DWORD off=i<COUNT(edits)?edits[i].rva:plan[i-COUNT(edits)].rva;
  DWORD size=i<COUNT(edits)?edits[i].n:plan[i-COUNT(edits)].n;
  DWORD last=(off+size-1)>>12;
  for(DWORD j=off>>12;j<=last;j++){
   if(!old[j]&&!VirtualProtect(base+j*4096,4096,j<0xf1?PAGE_EXECUTE_READWRITE:PAGE_READWRITE,&old[j]))goto restore;
  }
 }
 for(unsigned i=0;i<COUNT(edits);i++)memcpy(base+edits[i].rva,edits[i].data,edits[i].n);
 for(unsigned k=0;k<COUNT(calls);k++){
  DWORD off=calls[k].pos;
  DWORD word=(DWORD)(addon+calls[k].target)-(DWORD)(base+off+4);
  memcpy(base+off,&word,4);
 }
 for(unsigned k=0;k<items;k++)memcpy(base+plan[k].rva,values+plan[k].index,plan[k].n);
 FlushInstructionCache(GetCurrentProcess(),NULL,0);
 committed=1;
restore:
 for(unsigned j=0;j<COUNT(old);j++)if(old[j])VirtualProtect(base+j*4096,4096,old[j],&tmp);
 if(!committed)goto fail;
 char msg[160];
 snprintf(msg,sizeof msg,"ON - base=%u expansion=%lu LAN smoothing=%d ReverseTracks=%d SuperHard=%d", (unsigned)COUNT(edits),items,draw!=NULL,rev,hard);
 report(msg);return;
fail:
 VirtualFree(addon,0,MEM_RELEASE);report("OFF - controlla memoria, moduli della patch e versione espansione");
}

