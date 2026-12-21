// FR2 2004 counts slots of type 4/5 at 4D7F27, then the LAN script
// resolves player indices 0 and 1 at 4D7F6C. Keep both seats intact
// through that loop. Convert the second slot before placement/controllers.
static DWORD pending83;
static struct { DWORD ctx,entry,control,index,position,detail,locals; } saved83;
static int installed83;
static DWORD seatEntry83(DWORD ctx){
 if(!ctx||!U(ctx+0x70))return 0;
 for(DWORD node=U(U(ctx+0x70)+8),i=0;node&&i<8;node=U(node+12),i++){
  DWORD e=dataOf(node);
  if(U(e+16)==1)return e;
 }
 return 0;
}
static void restoreSeat81(void){
 pending83=0;
 if(!saved83.entry)return;
 DWORD ctx=U(0x52c5d0);
 if(ctx&&ctx==saved83.ctx){
  DWORD e=seatEntry83(ctx);
  if(e==saved83.entry&&U(e+4)==1&&U(e+12)==0xffffffff){
   U(e+4)=4;U(e+8)=saved83.control;U(e+12)=saved83.index;
   U(e+28)=saved83.position;U(e+32)=saved83.detail;
   if(U(ctx+0x58)==1)U(ctx+0x58)=saved83.locals;
  }
 }
 saved83.entry=0;
}
__attribute__((used,noinline,force_align_arg_pointer)) static void __cdecl assignBot83(DWORD ctx){
 if(!pending83||pending83!=ctx||!active||!racing||ended||tx.role!=1||
    tx.humans!=1||!tx.bots||tx.bots>6)return;
 DWORD e=seatEntry83(ctx);
 if(!e||U(e+4)!=4||U(e+12)!=1||U(ctx+0x58)!=2)return;
 saved83.locals=U(ctx+0x58);
 saved83.ctx=ctx;saved83.entry=e;saved83.control=U(e+8);saved83.index=U(e+12);
 saved83.position=U(e+28);saved83.detail=U(e+32);
 U(e+4)=1;U(e+8)=0;U(e+12)=0xffffffff;U(e+28)=1;U(e+32)=0;
 pending83=0;
 // Native 46F706 reads the number of local views from the setup.
 // Only type 4 fills the player table at 49BEE2. Creating a second view
 // after converting seat 1 to AI would bind a null car at 4A31CA.
 // Keep the LAN room capacity and the number of grid entries intact.
 U(ctx+0x58)=1;
 logmsg("solo-bot-after-merge local-views=1");
}
// ECX is the race setup. Reproduce the original MOV and preserve flags.
__attribute__((naked)) static void afterMerge83(void){
 __asm__ volatile("pushfl; pushal; cld; push %ecx; call _assignBot83; add $4,%esp; popal; popfl; mov $3,%eax; ret");
}
static void installSeat83(void){
 if(installed83||!allowLAN||GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe"))return;
 BYTE *p=(BYTE*)0x4d8017;
 if(memcmp(p,"\xb8\x03\x00\x00\x00\x31\xff\x89\x45\xd4",10))return;
 DWORD old,tmp,offset=(DWORD)&afterMerge83-(DWORD)(p+5);
 if(!VirtualProtect(p,5,PAGE_EXECUTE_READWRITE,&old))return;
 p[0]=0xe8;memcpy(p+1,&offset,4);VirtualProtect(p,5,old,&tmp);
 FlushInstructionCache(GetCurrentProcess(),p,5);installed83=1;
}

