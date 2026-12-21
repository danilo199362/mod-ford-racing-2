"""Optional x86 regression test. Run with Python 3.12 and the original FR2 2004 executable path."""
import os,struct,sys,hashlib,subprocess,pefile
from pathlib import Path as P
raw=P(sys.argv[1]).read_bytes()
assert hashlib.sha256(raw).hexdigest()=='de0e88a1bda9df8aebd1ea1d27ce7bae500645aea9722e96b385324812e49768'
exe=pefile.PE(data=raw,fast_load=True).get_memory_mapped_image()
def put(f,s):f.write_text(s,encoding="utf-8")
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import *
import tempfile
with tempfile.TemporaryDirectory() as td:
 tmp=P(td)
 for version in [82,83]:
  d=P(__file__).resolve().parent
  subprocess.run([sys.executable,'-B','-c',"import sys;sys.path.insert(0,'.');from languages import header;from pathlib import Path;header(Path(sys.argv[1]))",tmp],cwd=d,check=True)
  code=r'''
#include "race/race17.c"
static Catalog97 cat;
__declspec(dllexport) DWORD prep(int n,int humans,int expanded){
  tx.role=1;tx.capacity=humans>2?humans:2;tx.humans=humans;tx.bots=n-humans;
  for(int j=1;j<humans;j++){guest[j].admitted=1;guest[j].frame.id=j;guest[j].frame.echo=tx.id;}
  tx.plan.track=1;tx.plan.seed97=1;active=1;racing=1;
  catalog97=expanded?&cat:0;
  for(int i=0;i<24;i++)cat.node[i]=0x860000+i*512;
  int real[8]={25,119,27,117,31,25,30,29};
  for(int j=0;j<n;j++)tx.plan.cars[j]=expanded?real[j]:j+1;
  if(!nativeGrid221(&tx.plan))return 0;
  grid(U(0x52c5d0),&tx.plan);
  return 1;
}
__declspec(dllexport) void back(void){restoreSeat81();}
'''
  if version==83:code+='\n__declspec(dllexport) DWORD getHook(void){return (DWORD)&afterMerge83;}\n'
  put(tmp/'merge.c',code)
  dest=tmp/f'probe{version}.dll'
  subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-shared','-mstackrealign','-I',d,'-I',tmp,tmp/'merge.c','-luser32','-lwinmm','-lgdi32','-lws2_32','-o',dest],check=True)
  im=pefile.PE(data=dest.read_bytes());b=im.OPTIONAL_HEADER.ImageBase
  uc=Uc(UC_ARCH_X86,UC_MODE_32);uc.mem_map(0x400000,0x500000);uc.mem_write(0x400000,bytes(exe))
  uc.mem_map(b,im.OPTIONAL_HEADER.SizeOfImage);uc.mem_write(b,im.get_memory_mapped_image())
  exports={i.name.decode():i.address+b for i in im.DIRECTORY_ENTRY_EXPORT.symbols}
  def write(p,x):uc.mem_write(p,struct.pack('<I',x&0xffffffff))
  def read(p):return int.from_bytes(uc.mem_read(p,4),'little')
  R=uc.reg_read;W=uc.reg_write
  def call(name,*args):
   sp=0x8ef000;W(UC_X86_REG_ESP,sp);write(sp,0x8fff00)
   for i,x in enumerate(args):write(sp+4+4*i,x)
   try:uc.emu_start(exports[name],0x8fff00,count=40000)
   except Exception:print('at',hex(R(UC_X86_REG_EIP)),hex(b));raise
   assert R(UC_X86_REG_EIP)==0x8fff00
   return R(UC_X86_REG_EAX)
  if version==83:
   assert exe[0xd8017:0xd801c]==bytes.fromhex('b803000000')
   uc.mem_write(0x4d8017,b'\xe8');write(0x4d8018,call('getHook')-0x4d801c)
  ctx=0x820000;script=0x821000;bp=0x8e0000
  write(0x52c5d0,ctx);write(ctx+0x58,2);write(ctx+0x70,ctx+0x200);write(ctx+0x208,ctx+0x300)
  write(script+0x68,script+0x200);write(script+0x208,script+0x300)
  write(0x52f8b8,0x830000);write(0x52feb8,0x830000);write(0x830008,0x831000)
  for i in range(32):
   node=0x831000+512*i
   write(node+12,node+512 if i<31 else 0);write(node+16+0x140,4)
  # Use native camera allocation indices, type dispatch, player table stores
  # and the failing bind. Stand in for allocation, graphics and engine APIs.
  from unicorn import UcError,UC_ERR_READ_UNMAPPED,UC_HOOK_CODE
  world=0x880000; data=world+0x1000; write(world+4,data)
  views=[]
  def allocate(uc,a,size,_):
   obj=0x885000+len(views)*0x400
   views.append(obj);write(obj,5);write(obj+4,obj+0x20)
   W(UC_X86_REG_EAX,obj)
  uc.mem_write(0x4ab4b0,b'\xc3')
  uc.hook_add(UC_HOOK_CODE,allocate,begin=0x4ab4b0,end=0x4ab4b0)
  uc.mem_write(0x4aa4d0,b'\xb8'+struct.pack('<I',world)+b'\xc3')
  for address in [0x49fea0,0x4cbef0,0x4a12e0,0x401810]:
   uc.mem_write(address,b'\xc3')
  # First and next camera lookups used by 4A5610, and a null old link.
  write(0x781560,0x890000);uc.mem_write(0x890000,b'\xb8'+struct.pack('<I',0x885000)+b'\xc3')
  write(0x782250+5*92,0x890010);uc.mem_write(0x890010,b'\x8b\x40\x08\xc3')
  write(0x781550+5*92+24,0x890020);uc.mem_write(0x890020,b'\x31\xc0\xc3')
  def run(a,end):
   W(UC_X86_REG_ESP,bp-0x200);W(UC_X86_REG_EBP,bp)
   uc.emu_start(a,end,count=3000);assert R(UC_X86_REG_EIP)==end
  def cameras(h,total,old=False):
   views.clear()
   if old:write(ctx+0x58,2) # 25.83 left both views active
   W(UC_X86_REG_ECX,ctx)
   run(0x46f706,0x4a42a8)
   assert len(views)==(2 if old or h>1 else 1)
   for i,obj in enumerate(views):
    write(obj+8,views[i+1] if i+1<len(views) else 0)
    assert read(obj+0x20+0x4c)==i
   write(data+0x140,0);write(data+0x144,0)
   for j in range(total):
    e=ctx+0x310+128*j;obj=0x88a000+j*0x200
    write(bp-0x18,obj);write(obj+4,obj+0x20);write(obj+0x48,read(e+12))
    W(UC_X86_REG_EDI,e);W(UC_X86_REG_ECX,obj)
    if read(e+4)==1:
     run(0x49bdd5,0x49bde1)
    else:
     run(0x49bdd5,0x49be0e)
   for i,obj in enumerate(views):
    W(UC_X86_REG_ECX,obj)
    try:run(0x4a31b3,0x4abaf8)
    except UcError as err:
     assert old and i==1 and err.errno==UC_ERR_READ_UNMAPPED
     assert R(UC_X86_REG_EIP)==0x4abaf6 and R(UC_X86_REG_EDI)==0
     assert R(UC_X86_REG_ECX)==0x1e4 and R(UC_X86_REG_ESI)==6
     print("25.83 reproduced null second camera target at 4ABAF6, host + 6 bots")
     write(ctx+0x58,1)
     return
    assert R(UC_X86_REG_EDI)==0x88a000+i*0x200
   assert not old

  def case(h,bot,expanded):
   total=h+bot
   for a,n in [(ctx,total),(script,2)]:
    for j in range(n):
     node=a+0x300+128*j;uc.mem_write(node,bytes(128));write(node+12,node+128 if j+1<n else 0)
     e=node+16;write(e,0x831010);write(e+4,4 if j<2 else 1);write(e+12,j if j<2 else -1);write(e+16,j);write(e+0x24,2)
   assert call('prep',total,h,expanded)==1
   seat=ctx+0x390;car=read(seat)
   # Reconstruct the premature AI conversion from 25.82 for the failing control.
   if version==82:write(seat+4,1);write(seat+12,-1)
   assert car==(0x860010+512*19 if expanded else 0x831210),hex(car)
   uc.mem_write(bp-0x50,bytes(0x50));write(bp-0x38,script)
   W(UC_X86_REG_EBP,bp);W(UC_X86_REG_ESP,bp-0x50);W(UC_X86_REG_ESI,ctx);W(UC_X86_REG_ECX,ctx)
   # Stop before SCHEDULE:509. The native script loop uses type-4 entries, both have paint.
   if version==82:uc.emu_start(0x4d7f12,0x4d7f7a,count=250)
   if version==82:
    assert R(UC_X86_REG_EIP)==0x4d7f7a and read(bp-0x18)==1
    print('25.82 reproduced SCHEDULE:509 index=1 at native 4D7F7A');return
   assert R(UC_X86_REG_EIP)!=0x4d7f7a
   # Rerun through the first position assignment, including the actual compiled hook.
   W(UC_X86_REG_ESP,bp-0x50);W(UC_X86_REG_ESI,ctx);W(UC_X86_REG_ECX,ctx)
   uc.emu_start(0x4d7f12,0x4d802a,count=5000)
   assert R(UC_X86_REG_EIP)==0x4d802a
   assert (R(UC_X86_REG_ECX),R(UC_X86_REG_ESP),read(bp-0x2c))==(ctx,bp-0x50,3)
   assert read(seat+4)==(1 if h==1 else 4) and read(seat)==car
   assert read(seat+12)==(0xffffffff if h==1 else 1)
   assert read(ctx+0x58)==(1 if h==1 else 2)
   if h==1 and bot==6 and expanded:cameras(h,total,True)
   cameras(h,total)
   call('back');assert read(seat+4)==4 and read(seat+12)==1 and read(ctx+0x58)==2
  if version==82:case(1,6,1)
  else:
   for h in range(1,9):
    for bot in range(1 if h==1 else 0,9-max(2,h)):
     for ex in [0,1]:case(h,bot,ex)
   print('25.84 OK 68 native setup merges, view bindings and restorations, 1..8 humans, stock and expansion')



