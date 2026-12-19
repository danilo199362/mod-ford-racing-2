from pathlib import Path as P
import re,struct,hashlib,sys,os,zipfile,tempfile,subprocess
root=P(__file__).resolve().parent

sys.path.insert(0,str(root))

def check(test):
 if not test: raise RuntimeError('Input non valido')
def arr(b):return '{'+','.join(map(str,b))+'}'
def templates():
 src,target,size,*lines=(root/'edits.txt').read_text().splitlines()
 check(src=='DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768' and int(size)==1355776)
 extra=bytearray(0x5000)
 parts=[]
 for line in lines:
  pos,value=line.split()
  i=int(pos,16);v=bytes.fromhex(value)
  if i<1024:continue # no PE header changes
  if i>=0x145800:
   if i<0x146000:
    check(not any(v[:0x146000-i]))
    v=v[0x146000-i:];i=0x146000
   check(i+len(v)<=int(size))
   extra[i-0x146000:i-0x146000+len(v)]=v
  else:
   check(i+len(v)<=0xefa00 or 0xf0a00<=i and i+len(v)<=0x133e00)
   parts.append((i+(0xc00 if i<0xefa00 else 0x1600),v))
 check(extra[0xe00:0xe1c]==b'EXPERIMENTAL\\fr2raceP20.dll\0')
 extra[0xe00:0xe1c]=b'FR2Mod\\FR2Race21.dll'.ljust(28,b'\0')
 check(extra[0x3707:0x3709]==b'\x75\x6e' and extra[0x20b8:0x20ba]==b'\x75\x16')
 return src,extra,parts,[(int(pos,16),int(target,16)) for pos,target in (line.split() for line in (root/'race04.map').read_text().splitlines())]
def builddata(d):
 src,extra,parts,refs=templates()
 with (d/'data.h').open('w') as f:
  # FR2 2004: rel32 operands of calls from game code to the race extension.
  check(len(refs)==56)
  from room22 import install22
  install22(extra,parts,refs)
  # Guard the confirmed LAN paint at the 2004 car constructor, after grid setup.
  from keystone import Ks, KS_ARCH_X86, KS_MODE_32
  at=0x4c00
  code=bytes(Ks(KS_ARCH_X86,KS_MODE_32).asm("""
    cmp dword ptr [0x7b1030],0
    je native
    cmp dword ptr [0x7b1000],0
    je native
    pushad
    push edx
    push 202
    call dword ptr [0x7b1000]
    add esp,8
    popad
  native:
    jmp 0x49bfd0
  """,0x7b0000+at)[0])
  check(at+len(code)<=len(extra) and not any(extra[at:at+len(code)]))
  check(not any(i<0x9bc5b and i+len(v)>0x9bc56 for i,v in parts))
  extra[at:at+len(code)]=code
  refs.append((0x9bc57,at))
  parts.append((0x9bc56,b'\xe8'+struct.pack('<i',0x7b0000+at-0x49bc5b)))

  # Both layouts use the same camera projection and model draw callback.
  extra.extend(bytes(0x78000-len(extra)))
  from visual151 import draw151
  def add_draw(at,_,asm):
   block=bytes(Ks(KS_ARCH_X86,KS_MODE_32).asm(asm,0x7b0000+at)[0])
   check(not any(extra[at:at+len(block)]))
   extra[at:at+len(block)]=block
  draw151(add_draw)
  for site,target in ((0x384dc,0x77580),(0x3851d,0x77620)):
   parts.append((site,bytes([233])+struct.pack('<i',0x7b0000+target-0x400005-site)))
   refs.append((site+1,target))
  print('static const struct {DWORD pos,target;} calls[]={',file=f)
  for pos,target in refs:
   check(target<len(extra) and 0x1000<=pos<0xf0000)
   print('{%d,%d},'%(pos,target),file=f)
  print('};',file=f)
  # Relocations for the known 20.1 blocks only.
  absolute=[i for i in range(len(extra)-3) if 0x7b0000<=struct.unpack_from('<I',extra,i)[0]<0x7b5000 or 0x7b96dc<=struct.unpack_from("<I",extra,i)[0]<=0x7b97a0]
  external=[m.end() for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',extra)
            if 0x401000<=0x7b0004+m.end()+struct.unpack_from('<i',extra,m.end())[0]<0x4f1000]
  print('static const DWORD absolute[]='+arr(absolute)+',external[]='+arr(external)+';',file=f)
  print('static const BYTE expected[]='+arr(bytes.fromhex(src))+';',file=f)
  print('static const BYTE projection[]='+arr(extra[0x77580:0x77700])+';',file=f)
  print('static const BYTE extra[]='+arr(extra[:0x5000])+';',file=f)
  print('static const struct {DWORD rva,n;BYTE data[%d];} edits[]={'%max(len(b) for _,b in parts),file=f)
  for off,b in parts:print('{%d,%d,%s},'%(off,len(b),arr(b)),file=f)
  print('};',file=f)
  return extra,parts,refs,absolute,external
