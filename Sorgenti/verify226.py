"""Test the 22.7 caption code with the 2004 engine's text methods and a simulated menu."""
from pathlib import Path
import tempfile,sys,subprocess,struct,pefile
from unicorn.x86_const import *
folder=Path(__file__).resolve().parent
sys.path.insert(0,str(folder))
from verify22 import e,reg,read,put,A,D
with tempfile.TemporaryDirectory() as td:
 tmp=Path(td)
 (tmp/'probe.c').write_text(r'''
#include <windows.h>
#define GetModuleHandleW(p) ((HMODULE)0x400000)
#define U(p) (*(DWORD*)(p))
static struct {DWORD count,capacity,role;} tx;
static int linked,unwind;
#include "race/counter226.h"
__declspec(dllexport) void __cdecl show(DWORD mod,DWORD state,DWORD n,DWORD cap,DWORD role,int conn){
 tx.count=n;tx.capacity=cap;tx.role=role;linked=conn;
 roomTitle226(mod,state);
}
''')
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-I',folder,'-O2','-shared','-mstackrealign',tmp/'probe.c','-o',tmp/'test.dll'],check=True)
 image=pefile.PE(data=(tmp/'test.dll').read_bytes())
 addr=image.OPTIONAL_HEADER.ImageBase
 e.mem_map(addr,image.OPTIONAL_HEADER.SizeOfImage)
 e.mem_write(addr,image.get_memory_mapped_image())
 show=addr+next(i.address for i in image.DIRECTORY_ENTRY_EXPORT.symbols if i.name==b'show')
 # Supply CRT functions for the probe, while FR2 uses its own text functions.
 def get(p):return int.from_bytes(e.mem_read(p,4),'little')
 def wide(p):
  s=bytearray()
  while e.mem_read(p,2)!=b'\0\0':
   s.extend(e.mem_read(p,2));p+=2
   assert len(s)<256
  return s.decode('utf-16le')
 imports={}
 for lib in image.DIRECTORY_ENTRY_IMPORT:
  for i in lib.imports:
   p=0x8c0000+len(imports)*8
   put(i.address,p);imports[p]=i.name
   e.mem_write(p,b'\xc3')
 def crt(uc,at,size,data):
  off=read(UC_X86_REG_ESP)
  a,b,n=[get(off+k) for k in (4,8,12)]
  fn=imports[at]
  if fn==b'wcscmp':reg(A,int(wide(a)!=wide(b)))
  elif fn==b'wcscpy':e.mem_write(a,(wide(b)+'\0').encode('utf-16le'));reg(A,a)
  elif fn==b'memcpy':e.mem_write(a,bytes(e.mem_read(b,n)));reg(A,a)
  else:raise AssertionError(fn)
 from unicorn import UC_HOOK_CODE
 e.hook_add(UC_HOOK_CODE,crt,begin=0x8c0000,end=0x8cffff)
 def call(at,a=0,d=0,args=()):
  sp=0x8e0000
  reg(A,a);reg(D,d);reg(UC_X86_REG_ESP,sp)
  for k,x in enumerate((0x8cffff,*args)):put(sp+4*k,x)
  e.emu_start(at,0x8cffff,count=50000)
  assert read(UC_X86_REG_EIP)==0x8cffff
  return read(A)
 # One named element in a stand-in widget tree. FR2 owns lookup,
 # method registration, string ID fallback and the UTF16 copy.
 el=0x8b0000;data=el+0x100;strings=0x785990
 put(0x52c9ac,el);put(0x52bd10,strings);put(el,1);put(el+4,data)
 call(0x4678e0,1)
 for base in (0x77a454,0x77a214,0x779b70):put(base+4,0x8b2000 if base!=0x779b70 else 0x8b2010)
 e.mem_write(0x8b2000,b'\x31\xc0\xc3')
 e.mem_write(0x8b2010,b'\xb8'+struct.pack('<I',0x4fd5a0)+b'\xc3')
 # Simulate the game's text allocator with a single reusable test buffer.
 e.mem_write(0x40d480,b'\xb8'+struct.pack('<I',0x8b4000)+b'\xc3')
 e.mem_write(0x40d540,b'\xc3')
 title='SCEGLI UNA MODALITÀ DI GARA'
 e.mem_write(0x8b3000,(title+'\0').encode('utf-16le'))
 put(strings+4*688,0x8b3000)
 for mod in (21,1,43,37):
  for role in (1,2):
   put(data+0x13c,688)
   put(data+0x138,0)
   for n in (1,2,2,4,3):
    call(show,args=(mod,4,n,4,role,1))
    if role==2:
     assert get(data+0x13c)==688 and not get(data+0x138)
     continue
    assert get(data+0x13c)==0
    assert wide(get(data+0x138))==f'LAN {n}/4   '+title
   call(show,args=(mod,1,3,4,role,1))
   assert get(data+0x13c)==688
 print('OK 22.7: native TITLE, 4 menus, host only, client unchanged, count changes, original title restored')

