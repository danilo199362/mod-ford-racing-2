// Sole owner of LAN smoothing, loaded by the patch in either configuration.
#ifdef LAB25
#include <windows.h>
#include <math.h>
__declspec(dllexport) DWORD slots25[8];
#define U(a) ((DWORD)(a)-0x78e7c0u<=7*0x14cu?slots25[((DWORD)(a)-0x78e7c0u)/0x14c]:*(DWORD*)(a))
#define DT25 .01f
#include "smooth25.h"
#else
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <math.h>
#define U(a) (*(DWORD*)(a))
#define DT25 (*(float*)0x52e810)
#include "smooth25.h"
#endif
#include "lan25_api.h"
static DWORD __cdecl model25(unsigned j,DWORD owner,DWORD visible,DWORD level,DWORD count){
 if(!owner||!visible||!remote25(j)||views25[j].actor!=owner)return 0;
 if(visible==owner)return draw25(owner,level,count);
 // Relay can display another shell for the same driver. Change only the
 // internal lookup key for this projection, never the actor in the game.
 views25[j].actor=visible;
 DWORD out=draw25(visible,level,count);
 views25[j].actor=owner;
 return out;
}
static int __cdecl filtered25(int action,void *entity){
 if(action==203){
  const DWORD *q=entity;
  return q?(int)draw25(q[0],q[1],q[2]):0;
 }
 return event25(action,entity);
}
__declspec(dllexport) Dispatch25 __cdecl BindLan25(DWORD base,Dispatch25 original,DrawLan25 *draw){
 if(!base||!original||original==event25||!draw)return NULL;
 *draw=NULL;
 const wchar_t *ini=L".\\FR2Mod\\Config.ini";
 if(!GetPrivateProfileIntW(L"Patch",L"LAN",1,ini)||
    !GetPrivateProfileIntW(L"Patch",L"LanSmoothing",1,ini))return original;
 room=(Room97){0};
 memset(views25,0,sizeof views25);
 baseEvent=original;
 departed=(DWORD*)(base+0x96e0);
 *draw=model25;
 return filtered25;
}

