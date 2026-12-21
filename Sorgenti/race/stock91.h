// LAN clients use local player zero, so FR2 never applies the second
// split-screen driver's Stock Car restriction. Keep the four cards and
// let FR2 draw its own disabled tint and use the selected car's paints.
static DWORD stockNode91(void){
 if(!active||racing||unwind||tx.role!=2||!linked||rx.round!=tx.round||
    rx.plan.stage<1||rx.plan.stage>4||rx.stop||rx.busy)return 0;
 DWORD pick=rx.plan.cars[0];
 if(!stockId91(pick))return 0;
 DWORD node=lookup(CAR,pick,0);
 if(!node||U(node)!=pick-1||U(dataOf(node)+0x140)!=5)return 0;
 return node;
}
__attribute__((used,noinline,force_align_arg_pointer)) static DWORD __cdecl focusStock91(void){
 if(!active||racing||tx.role!=2)return 0;
 EnterCriticalSection(&lock);
 DWORD node=stockNode91();
 LeaveCriticalSection(&lock);
 return node;
}
// EAX contains the zero-based database ID at all seven menu calls.
// Outside this specific selection, chain to the original target, which
// may be the expansion's per-site adapter for imported cars.
static DWORD __attribute__((used)) original91[7];
#define STOCK_SITE91(N,OFFSET) \
__attribute__((naked)) static void card91_##N(void){ \
 __asm__ volatile("pushfl; pushal; cld; call _focusStock91; test %eax,%eax; jz 1f;" \
  "mov (%eax),%eax; cmp 28(%esp),%eax; sete %al; movzbl %al,%eax; lea (%eax,%eax,2),%eax;" \
  "mov %eax,28(%esp); popal; popfl; ret;" \
  "1: popal; popfl; jmp *_original91+" #OFFSET); \
}
STOCK_SITE91(0,0)
STOCK_SITE91(1,4)
STOCK_SITE91(2,8)
STOCK_SITE91(3,12)
STOCK_SITE91(4,16)
STOCK_SITE91(5,20)
STOCK_SITE91(6,24)
#undef STOCK_SITE91
// Replace only this menu's saved cursor, before both the availability
// check and the pointer comparison. Never change the profile or player ID.
__attribute__((naked)) static void cursor91(void){
 __asm__ volatile("pushfl; pushal; cld; call _focusStock91; test %eax,%eax; jz 1f;"
  "mov %eax,-28(%ebp); 1: popal; popfl; mov $0x4785f0,%eax; ret");
}
static int installed91;
static void installStock91(void){
 if(installed91||!allowLAN||!raceBase||GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe"))return;
 static const DWORD sites[]={0x477b0d,0x477d74,0x4784a1,0x478721,0x478cc0,0x478d9f,0x4789fd,0x4789e3};
 static void (*const handlers[])(void)={card91_0,card91_1,card91_2,card91_3,card91_4,card91_5,card91_6,cursor91};
 for(unsigned i=0;i<7;i++){
  BYTE *p=(BYTE*)sites[i];
  DWORD target=sites[i]+5+U(p+1);
  if(*p!=0xe8||(target!=0x4e0180&&target!=raceBase+0x77000+i*64)){
   logmsg("stock-menu unexpected availability adapter");return;
  }
  original91[i]=target;
 }
 if(memcmp((void*)sites[7],"\xb8\xf0\x85\x47\x00\x8b\x7d\xe4",8))return;
 DWORD old[2],tmp;
 BYTE *page=(BYTE*)0x477000;
 if(!VirtualProtect(page,4096,PAGE_EXECUTE_READWRITE,old))return;
 if(!VirtualProtect(page+4096,4096,PAGE_EXECUTE_READWRITE,old+1)){
  VirtualProtect(page,4096,old[0],&tmp);return;
 }
 for(unsigned i=0;i<8;i++){
  BYTE *p=(BYTE*)sites[i];
  DWORD delta=(DWORD)handlers[i]-(sites[i]+5);
  *p=0xe8;memcpy(p+1,&delta,4);
 }
 FlushInstructionCache(GetCurrentProcess(),page,8192);
 for(unsigned i=0;i<2;i++)VirtualProtect(page+4096*i,4096,old[i],&tmp);
 installed91=1;logmsg("stock-menu host class and local paint");
}
