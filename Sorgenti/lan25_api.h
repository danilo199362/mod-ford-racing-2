#pragma once
typedef int (__cdecl *Dispatch25)(int,void *);
typedef DWORD (__cdecl *DrawLan25)(unsigned,DWORD,DWORD,DWORD,DWORD);
typedef Dispatch25 (__cdecl *BindLan25Fn)(DWORD,Dispatch25,DrawLan25*);
