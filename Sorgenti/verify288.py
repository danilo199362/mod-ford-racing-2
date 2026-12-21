"""Exercise the compiled Stock hook. Optional PC 2004 image stays local."""
import struct,pefile
from pathlib import Path
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32,UC_HOOK_CODE
from unicorn.x86_const import *
def verify(path,image=None):
 if not __debug__:raise RuntimeError('Assertions required')
 pe=pefile.PE(data=Path(path).read_bytes())
 base=pe.OPTIONAL_HEADER.ImageBase
 entry=next(base+e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name==b'StockView88')
 u=Uc(UC_ARCH_X86,UC_MODE_32)
 u.mem_map(base,(pe.OPTIONAL_HEADER.SizeOfImage+4095)&~4095)
 u.mem_write(base,bytes(pe.get_memory_mapped_image()))
 u.mem_map(0x400000,0x600000)
 site=0x4cb48e
 def put(p,*v):u.mem_write(p,struct.pack('<%dI'%len(v),*v))
 def fl(p,*v):u.mem_write(p,struct.pack('<%df'%len(v),*v))
 def r(p):return struct.unpack('<I',u.mem_read(p,4))[0]
 def f(p):return struct.unpack('<f',u.mem_read(p,4))[0]
 def points(ptr):
  pts=[]
  while ptr:
   assert len(pts)<2
   data=r(ptr)
   pts.append(tuple(round(f(data+q),3) for q in (0,4,8,24,48,52,56)))
   ptr=r(ptr+8)
  return pts
 bp,sp=0x8e0000,0x8dd000
 entity,props,car,body,drive,actor=range(0x900000,0x906000,0x1000)
 queue=[]
 if image:
  u.mem_write(0x400000,bytes(image[:0x3b0000]))
  assert u.mem_read(site-5,12)==bytes.fromhex('833a04750b8b5ddc8b45e8e8')
  def capture(emu,pc,size,user):
   a=emu.reg_read(UC_X86_REG_EDX)
   queue.append((round(f(a),3),round(f(a+4),3),round(f(a+8),3),emu.reg_read(UC_X86_REG_ECX)&0xffffff))
  u.hook_add(UC_HOOK_CODE,capture,begin=0x4521b0,end=0x4521b0)
  u.mem_write(0x4521b0,bytes.fromhex('c20800'))
 u.mem_write(site,b'\xe8'+struct.pack('<I',(entry-site-5)&0xffffffff)+b'\x90')
 put(bp-36,actor);put(bp-24,0x919000)
 fl(actor+8,1,0,0,0,0,1,0,0,0,0,1,0,2,3,4,1)
 put(entity,4,props);put(props+0xc8,drive);put(props+0x134,car);put(car+0x174,body)
 regs=[UC_X86_REG_EBX,UC_X86_REG_EAX,UC_X86_REG_ECX,UC_X86_REG_EDX,UC_X86_REG_EDI,UC_X86_REG_ESI,UC_X86_REG_EBP,UC_X86_REG_ESP]
 def run():
  for a,b in zip(regs,[99,12,34,entity,56,78,bp,sp]):u.reg_write(a,b)
  u.emu_start(site,site+6,count=1600)
  out=u.reg_read(UC_X86_REG_EDX)
  assert u.reg_read(UC_X86_REG_EIP)==site+6
  assert [u.reg_read(a) for a in regs]==[actor,0x919000,34,out,56,78,bp,sp]
  return out
 total=0
 for name in ['TAURUSA','TAURUSB','TAURUSC','TAURUSD','TAURUSE','TAURUSAA','FORDGT','X17']:
  u.mem_write(body+0x58,name.encode()+b'\0')
  put(car+0x140,4);assert run()==entity
  put(car+0x140,5)
  if name not in ('TAURUSA','TAURUSB','TAURUSC','TAURUSD'):
   assert run()==entity
   continue
  for s in (0,.1,.2,.3,.5,1):
   for state in ('off','pedal','hand','remote','fade','reverse','off'):
    reverse=state=='reverse'
    brake=state not in ('off','reverse')
    fl(0x746db4,s);put(drive+0x11,255 if reverse else 2)
    put(props+0x1f5,int(state=='remote'))
    fl(props+0x1fc,.4 if state=='fade' else 0)
    fl(drive+0x34,float(state=='pedal'),float(state=='hand'))
    before=u.mem_read(entity,0x5100)
    out=run();p=r(out+4)
    assert out!=entity and r(out)==4 and not r(p+0xc8) and not r(p+0x134)
    assert u.mem_read(entity,0x5100)==before
    assert points(r(p+0x1b8))==[(x,.54,2.258,1,1,1,1) for x in (.63,-.63)]
    assert len(points(r(p+0x1bc)))==(2 if s and not brake else 0)
    aft=points(r(p+0x1c0))
    if reverse:assert aft==[(x,.661,-2.333,-1,1,1,1) for x in (.58,-.58)]
    elif brake:assert aft==[(x,.73,-2.303,-1,1,0,0) for x in (.7,-.7)]
    else:assert not aft
    desired=max(.75,s)*(.4 if state=='fade' else float(brake or reverse))
    assert abs(f(p+0x1fc)*max(.2,s)-desired)<1e-5
    if image:
     queue.clear();u.emu_start(site+6,0x4cb499,count=4000)
     assert u.reg_read(UC_X86_REG_EIP)==0x4cb499 and u.reg_read(UC_X86_REG_ESP)==sp
     assert len(queue)==2+(2 if s and not brake else 0)+len(aft),queue
     assert queue[0][:3]==(2.63,3.54,6.258),queue
     if aft:
      red=queue[-1][-1]>>16
      assert red>=75 and queue[-1][-1]==(red*0x10101 if reverse else red<<16),queue
    total+=1
 print('OK 25.88 Stock A-D:',total,'light states, dry run with native renderer' if image else 'light states, registers and model isolation')

