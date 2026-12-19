/* FR2 PC 2004. The original source is tried normally. Only the WMA:347
   failure branch is redirected. No global COM registration or file edits. */
#include "music.h"
#include <wincrypt.h>
#include <stdint.h>
static const BYTE expected[]={0xde,0x0e,0x88,0xa1,0xbd,0xa9,0xdf,0x8a,0xeb,0xd1,0xea,0x1d,0x27,0xce,0x7b,0xae,0x50,0x06,0x45,0xae,0xa9,0x72,0x2e,0x96,0xb3,0x85,0x32,0x48,0x12,0xe4,0x97,0x68};
static wchar_t logfile[MAX_PATH];
static void statusWma(const char *state,HRESULT old,HRESULT next){
 if(!*logfile)return;
 FILE *f=_wfopen(logfile,L"w");
 if(f){
  fprintf(f,"FR2 2004 WMA:347 | %s | original=0x%08lX reader=0x%08lX\n",state,(DWORD)old,(DWORD)next);
  fclose(f);
 }
}
static int __cdecl __attribute__((used,noinline)) recoverWma(const char *filename,HRESULT reason){
 IGraphBuilder *graph=*(IGraphBuilder**)0x52bcb8;
 IBaseFilter **slot=(IBaseFilter**)0x52bccc;
 WCHAR shortname[MAX_PATH],path[MAX_PATH];
 HRESULT hr=E_INVALIDARG;
 *slot=NULL;
 if(filename&&MultiByteToWideChar(CP_ACP,0,filename,-1,shortname,MAX_PATH)){
  DWORD n=GetFullPathNameW(shortname,MAX_PATH,path,NULL);
  if(n>4&&n<MAX_PATH&&!_wcsicmp(path+n-4,L".wma")&&GetFileAttributesW(path)!=INVALID_FILE_ATTRIBUTES)
   hr=openTrack(graph,path,slot);
 }
 statusWma(SUCCEEDED(hr)?"WM ASF Reader OK":"Music skipped",reason,hr);
 return SUCCEEDED(hr);
}
// 457570 saved EBX, ECX, EDX, ESI and EDI. ESI holds the filename.
// Use the game's own epilogue for both success and failure. Its caller
// checks EAX before starting playback and accepts zero for a skipped track.
__attribute__((naked,noinline)) static void onMissing(void){
 __asm__("pushl %eax\n\tpushl %esi\n\tcall _recoverWma\n\taddl $8,%esp\n\tmovl $0x457674,%edx\n\tjmp *%edx");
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
__declspec(dllexport) void __cdecl InitializeASI(void){
 static LONG once;
 if(InterlockedExchange(&once,1))return;
 wchar_t path[MAX_PATH];
 DWORD n=GetModuleFileNameW(NULL,path,MAX_PATH);
 if(!n||n>=MAX_PATH)return;
 WCHAR *name=wcsrchr(path,L'\\');
 if(!name||_wcsicmp(name+1,L"fr2.exe")||GetModuleHandleW(NULL)!=(HMODULE)0x400000||!original(path))return;
 if(name-path+26>=MAX_PATH)return;
 wcscpy(name,L"\\FR2Mod\\Config.ini");
 if(!GetPrivateProfileIntW(L"Patch",L"Enabled",1,path)||!GetPrivateProfileIntW(L"Patch",L"WMAFallback",1,path))return;
 if(GetPrivateProfileIntW(L"Patch",L"StartupLog",1,path)){
  wcscpy(name,L"\\FR2-WMA347.log");wcscpy(logfile,path);
 }
 const BYTE error347[]={0xba,0x5b,1,0,0,0xb8,0x90,0xaa,0x4f,0};
 const BYTE done[]={0x5f,0x5e,0x5a,0x59,0x5b,0xc3};
 const BYTE branch[]={0x85,0xc0,0x0f,0x8c,0x22,1,0,0};
 BYTE *at=(BYTE*)0x4576c6;
 if(memcmp(at,error347,sizeof error347)||memcmp((void*)0x457674,done,sizeof done)||
    memcmp((void*)0x45759c,branch,sizeof branch)||memcmp((void*)0x523d04,&legacy,sizeof legacy)){
  statusWma("Incompatible module",E_FAIL,E_FAIL);return;
 }
 DWORD old,tmp;
 if(!VirtualProtect(at,5,PAGE_EXECUTE_READWRITE,&old))return;
 DWORD rel=(DWORD)(uintptr_t)onMissing-(DWORD)(uintptr_t)(at+5);
 at[0]=0xe9;memcpy(at+1,&rel,4);
 VirtualProtect(at,5,old,&tmp);
 FlushInstructionCache(GetCurrentProcess(),at,5);
 statusWma("Ready - waiting for WMA:347",S_FALSE,S_FALSE);
}
