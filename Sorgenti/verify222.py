"""Verify the HUD branch, camera and secondary output channel on the 2004 PC image."""
import subprocess,sys,tempfile,struct
from pathlib import Path
src=Path(__file__).resolve().parent
game=Path(sys.argv[1]).resolve()
sys.path.insert(0,str(src))
from verify22 import e,base,reg,read,put,run,A,D
from unicorn.x86_const import *
with tempfile.TemporaryDirectory() as td:
 app=Path(td)/'testMirror.exe'
 out=Path(td)/'mirror.dat'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','testMirror222.c','-o',app],cwd=src,check=True)
 subprocess.run([app,game,out],check=True)
 blob=out.read_bytes()
changes=[]
while blob:
 rva,n=struct.unpack_from('<II',blob)
 ptr=0x400000+rva
 changes.append((ptr,bytes(e.mem_read(ptr,n)),blob[8:8+n]))
 blob=blob[n+8:]
assert len(changes)==4
assert all(any(new) and old!=new for _,old,new in changes)
def patch(on):
 for ptr,old,new in changes:
  e.ctl_remove_cache(ptr,ptr+len(old))
  e.mem_write(ptr,new if on else old)
def stub(addr,data):
 e.ctl_remove_cache(addr,addr+len(data))
 e.mem_write(addr,data)
def value(addr,result):
 stub(addr,b'\xb8'+struct.pack('<I',result)+b'\xc3')
def word(addr):return int.from_bytes(e.mem_read(addr,4),'little')
# Mock graphics resources, user profile and camera entities only.
stub(0x4db340,bytes.fromhex("8902c3"))
value(0x470bc0,0)
put(0x54dd80,1)
put(0x7999a8,1)
put(0x52cf6c,0xffffffff)
reg(UC_X86_REG_EBP,0x8ef000)
reg(UC_X86_REG_EDI,0x810000)
put(0x810004,0x811000)
put(0x812000,0)
put(0x8ef000-0x18,0x812000)
put(0x7828cc,0x815000)
put(0x782f4c,0x815010)
value(0x815010,0)
value(0x4a5710,0x818000)
put(0x818004,0x819000)
put(0x813000,0)
put(0x813004,0x814000)
value(0x4d6890,0)
value(0x4d68b0,0)

for addr in (0x4cc4d0,0x4cc400,0x4cc490):stub(addr,b'\xc3')
stub(0x4cc5b0,b'\xc2\x08\x00')
value(0x419060,1280)
value(0x419080,960)
def run(start,end):
 reg(UC_X86_REG_ESP,0x8ee000)
 e.ctl_flush_tb()
 try:e.emu_start(start,end,count=650)
 except Exception:
  print(role,n,option,hex(start),hex(read(UC_X86_REG_EIP)));raise
 assert read(UC_X86_REG_EIP)==end,(role,n,option,hex(start),hex(end),hex(read(UC_X86_REG_EIP)))
 assert read(UC_X86_REG_ESP)==0x8ee000
cases=0
for role,n in [(0,1),(0,2),(1,2),(0,2),(2,2),(1,1),(0,1)]:
 patch(role!=0 and n==2)
 put(base+0x1030,role)
 put(0x8ef000-0x1c,n)
 for option in (0,1):
  put(0x77c97c,option)
  put(0x7997dc,0);put(0x7997c4,0);put(0x7999bc,n)
  run(0x4dad9f,0x4dadc2 if n==1 else 0x4db135)
  mirror=n==1 or role!=0
  assert word(0x7997dc)==(0x521c04 if mirror else 0)
  assert word(0x7997c4)==int(mirror and option)
  run(0x4dc207,0x4dc21e if option and mirror else 0x4dc223)
  for slot in range(n):
   for inside in (False,True):
    value(0x815000,0x813000 if inside else 0)
    reg(UC_X86_REG_ESI,slot)
    active=mirror and slot==0
    channel=0x793118+2040*slot+680+0x28c
    put(channel,0)
    # Enter the camera gate after the primary viewport.
    run(0x4a3397,0x4a3447 if active else 0x4a33b1)
    assert word(channel)==int(active and option and inside),(role,n,option,slot,inside)
    cases+=1
print('OK',cases,'camera cases: single, split, host, client, solo host, local and remote, options and return to split')


# Run the original viewport math, rear-view getter, HUD getter and
# float-to-pixel conversion. Only display size and resources are mocked.
import re
folder=game.parent/'DATA/ASCII/CAMERAS'
rect=(.315,.085,.685,.185)
layouts=[(0.,0.,1.,.5),(0.,.075,.5,.9)]
if (folder/'CAMERAS.DAT').exists() and (folder/'CA_VPORT.DAT').exists():
 def coords(s):return tuple(float(v.strip()) for v in s.strip().rstrip(',').split(','))
 camera=(folder/'CAMERAS.DAT').read_text(encoding='latin1')
 views=(folder/'CA_VPORT.DAT').read_text(encoding='latin1')
 rect=coords(re.search(r'RATIO_TYPE_MAINTAIN[ \t]+([0-9., \t]+)',camera.split('"c_mirror"',1)[1])[1])
 layouts=[coords(line) for line in re.findall(r'PRIMARY_VIEWPORT_PLAYER_COORDS\s+2\s+1[ \t]+([0-9., \t]+)',views)]
 assert len(layouts)>=2 and len(rect)==4
 print('Using camera and layout data from this installation',rect,layouts)
def floats(addr):return struct.unpack('<4f',e.mem_read(addr,16))
def write4(addr,vals):e.mem_write(addr,struct.pack('<4f',*vals))
def close(a,b,tol=.001):return all(abs(x-y)<tol for x,y in zip(a,b))
cam=0x814000
vp=0x817000
channel=0x793118+680+0x294
primary=0x793118+0x294
put(cam+0x130,1)
write4(cam+0x134,rect)
value(0x815000,0x813000)
reg(UC_X86_REG_ESI,0x813000)
run(0x4a5924,0x4a5954)
frame=floats(0x8ef000-0x20)
assert close(rect,frame)
put(0x8ef000-0x18,0x812000) # restore the local camera handle in the reused stack frame
option=1
put(0x77c97c,option)
def project(layout):
 write4(vp,layout)
 reg(A,0x813000);reg(D,vp);reg(UC_X86_REG_EBX,cam+0x130)
 write4(0x8ee004,(layout[2]-layout[0],layout[3]-layout[1],0,0))
 run(0x4a5fc0,0x4a6101)
 return floats(cam+0x148)
def render(width,height,role,n,old=False):
 patch(role!=0)
 if old:
  ptr,orig,_=next(c for c in changes if c[0]==0x4a3557)
  stub(ptr,orig)
 put(0x8ef000-0x1c,n);put(base+0x1030,role)
 value(0x419060,width);value(0x419080,height)
 reg(UC_X86_REG_ESI,0)
 write4(channel,(0.,0.,0.,0.))
 run(0x4a3397,0x4a3447 if role or n==1 else 0x4a33b1)
 return floats(channel)
checked=0
for width,height in [(640,480),(1280,960),(1280,720),(1920,1080),(2560,1440),(3440,1440)]:
 expected=tuple(v*dim for v,dim in zip(frame,(width,height)*2))
 project((0.,0.,1.,1.))
 solo=render(width,height,0,1)
 assert close(solo,expected),(solo,expected)
 for layout in layouts:
  project(layout)
  before=render(width,height,1,2,True)
  assert not close(before,expected),(layout,before)
  if width==1280 and height==960:print('22.7 vs frame',before,expected)
  for role in (1,2):
   saved=floats(primary)
   actual=render(width,height,role,2)
   assert close(actual,expected) and actual==solo,(role,layout,actual,expected)
   assert floats(primary)==saved
   checked+=1
  assert render(width,height,0,2)==(0.,0.,0.,0.)
print('OK 22.8:',checked,'LAN rectangles match the HUD and single player, split stays off')

