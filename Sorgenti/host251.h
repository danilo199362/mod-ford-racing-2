#pragma once
#include "lan25_api.h"
#define API251 0x25101u
// Queue game-side additions before the patch commits a single page.
// The loader owns relocation, common options, the LAN API and page protection.
typedef int (__cdecl *Queue251)(DWORD rva,const void *data,DWORD size);
typedef struct {
 DWORD version,size;
 BYTE *addon;
 Dispatch25 dispatch;
 DrawLan25 draw;
 Queue251 queue;
} Host251;
typedef int (__cdecl *Register251)(const Host251*);
