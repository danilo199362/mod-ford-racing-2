/* FR2 PC 2004. Native group list used by the selector and records.
   Only the STOCK row changes. Neither the unlock flags nor the selected
   event, car, track, direction or LAN packets are modified. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <wchar.h>
#include <string.h>

enum { BAY=1, DESERT=2, FLORIDA=3, JUNGLE=4, RACE=5, TRACK=6 };
static int enableRoads(DWORD *stock) {
    const DWORD ovals=(1u<<RACE)|(1u<<TRACK);
    if(stock[0]!=5 || stock[1]!=17 || stock[2]!=0 || stock[3]!=TRACK || stock[4]!=ovals)
        return 0;
    stock[4]=ovals|(1u<<BAY)|(1u<<FLORIDA);
    return 1;
}

#include "lights88.h"
#ifndef TEST253
static int pc2004(const wchar_t *path) {
    static const BYTE expected[]={
        0xde,0x0e,0x88,0xa1,0xbd,0xa9,0xdf,0x8a,0xeb,0xd1,0xea,0x1d,0x27,0xce,0x7b,0xae,
        0x50,0x06,0x45,0xae,0xa9,0x72,0x2e,0x96,0xb3,0x85,0x32,0x48,0x12,0xe4,0x97,0x68};
    HCRYPTPROV provider=0;
    HCRYPTHASH hash=0;
    BYTE digest[32],buf[8192];
    DWORD size=sizeof digest;
    FILE *f=_wfopen(path,L"rb");
    if(!f)return 0;
    int ok=CryptAcquireContextW(&provider,NULL,NULL,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)
        &&CryptCreateHash(provider,CALG_SHA_256,0,0,&hash);
    size_t n;
    while(ok && (n=fread(buf,1,sizeof buf,f)))ok=CryptHashData(hash,buf,(DWORD)n,0);
    ok=ok&&!ferror(f)&&CryptGetHashParam(hash,HP_HASHVAL,digest,&size,0)
         &&size==sizeof expected&&!memcmp(digest,expected,sizeof expected);
    if(hash)CryptDestroyHash(hash);
    if(provider)CryptReleaseContext(provider,0);
    fclose(f);
    return ok;
}
__declspec(dllexport) void __cdecl InitializeASI(void) {
    BYTE *base=(BYTE*)GetModuleHandleW(NULL);
    if(base!=(BYTE*)0x400000)return;
    wchar_t path[MAX_PATH];
    DWORD n=GetModuleFileNameW(NULL,path,MAX_PATH);
    if(!n||n>=MAX_PATH)return;
    wchar_t *last=wcsrchr(path,L'\\');
    if(!last||_wcsicmp(last+1,L"fr2.exe")||!pc2004(path))return;
    static const wchar_t config[]=L"FR2Mod\\Config.ini";
    if(last+1-path+_countof(config)>MAX_PATH)return;
    wcscpy(last+1,config);
    if(GetFileAttributesW(path)==INVALID_FILE_ATTRIBUTES ||
       !GetPrivateProfileIntW(L"Patch",L"Enabled",1,path))return;
    if(GetPrivateProfileIntW(L"Patch",L"StockLights",1,path))installLamps88(base);
    if(!GetPrivateProfileIntW(L"Patch",L"StockRoads",1,path))return;
    // The original, writable class data is not part of the expansion.
    enableRoads((DWORD*)(base+0x12c088));
}
#else
#include <assert.h>
int main(void){
    DWORD table[]={0x1234,5,17,0,6,0x60,0x4321};
    assert(enableRoads(table+1));
    for(unsigned i=1;i<=6;i++)
        assert(!!(table[5]&(1u<<i))==(i!=DESERT && i!=JUNGLE));
    assert(table[0]==0x1234 && table[6]==0x4321 && table[4]==6);
    assert(!enableRoads(table+1) && table[5]==0x6a);
    for(int j=1;j<=5;j++){
        DWORD wrong[]={0,5,17,0,6,0x60};
        wrong[j]^=1;
        DWORD mask=wrong[5];
        assert(!enableRoads(wrong+1)&&wrong[5]==mask);
    }
    puts("OK Stock Car: Bay, Florida, Race, Track. Desert and Jungle excluded.");
    return 0;
}
#endif
