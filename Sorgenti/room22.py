"""Room counter, retired drivers and menu focus for the 2004 base game."""
from keystone import Ks,KS_ARCH_X86,KS_MODE_32
def install22(extra,parts,refs):
 ks=Ks(KS_ARCH_X86,KS_MODE_32)
 def block(at,asm,old=None):
  data=bytes(ks.asm(asm,0x7b0000+at)[0])
  expected=bytes.fromhex(old) if old else bytes(len(data))
  if len(data)>len(expected) or extra[at:at+len(expected)]!=expected:raise ValueError(hex(at))
  extra[at:at+len(expected)]=data.ljust(len(expected),b'\x90')
 def branch(at,op,target,size=5):
  code=bytes(ks.asm(op+' '+hex(0x7b0000+target),0x400000+at)[0])
  if len(code)!=5 or any(k<at+size and k+len(blob)>at for k,blob in parts):raise ValueError(hex(at))
  parts.append((at,code.ljust(size,b'\x90')))
  refs.append((at+1,target))
 block(0x2cc,'call 0x7b4c40','83f8187505e8ea030000')
 block(0x4c40,"""
  cmp eax,24
  je 0x7b06c0
  cmp eax,25
  jne done
  mov eax,[0x77f518]
  test eax,eax
  jz displayed
  mov ebx,[eax]
  mov edx,0x7b9700
  call dword ptr [ebx*4+0x77aeac]
 displayed:
  mov eax,4
 done:
  ret
 """)
 branch(0xbbd41,'call',0x4c80)
 block(0x4c80,"""
  cmp dword ptr [0x7b96e0],0
  je regular
  push ecx
  push edx
  mov edx,[0x7b96e0]
  mov ecx,0x78e7c0
 check:
  shr edx,1
  jnc advance
  cmp esi,[ecx]
  je skip
  cmp edi,[ecx]
  je skip
 advance:
  add ecx,0x14c
  test edx,edx
  jne check
  pop edx
  pop ecx
 regular:
  movzx eax,byte ptr [eax+2]
  ret
 skip:
  pop edx
  pop ecx
  xor eax,eax
  ret
 """)
 branch(0xcb3dc,'jmp',0x4ce0,6)
 block(0x4ce0,"""
  cmp dword ptr [0x7b96e0],0
  je visible
  push ecx
  mov ecx,7
 check:
  cmp edx,[ecx*4+0x7b9780]
  je skip
  dec ecx
  jnz check
  pop ecx
 visible:
  test byte ptr [edx+0x68],1
  jne 0x4cb41b
  jmp 0x4cb3e2
 skip:
  pop ecx
  jmp 0x4cb3e2
 """)
 for site in [0x755b9,0x75669,0x75719,0x757c9]:branch(site,'call',0x4d40)
 block(0x4d40,"""
  cmp dword ptr [0x7b1030],2
  jne normal
  cmp dword ptr [0x7b96dc],0
  je normal
  xor eax,eax
  ret
 normal:
  jmp 0x475aa0
 """)
 block(0x2090,'jmp 0x7b4d80','85d2740a833a027417833a037412c3')
 block(0x4d80,"""
  test edx,edx
  jz redraw
  cmp dword ptr [edx],2
  je 0x7b20b0
  cmp dword ptr [edx],3
  je 0x7b20b0
 redraw:
  pushad
  call 0x484ee0
  popad
  ret
 """)
