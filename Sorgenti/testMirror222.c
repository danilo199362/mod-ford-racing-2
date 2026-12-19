/* Exercise both toggles against the 2004 code in a private test buffer. */
#include <windows.h>
#include <stdio.h>
#undef NDEBUG
#include <assert.h>
static void logmsg(const char *msg){(void)msg;}
#include "race/mirror222.h"
int main(int argc,char **argv){
 assert(argc==3);
 HMODULE unused=NULL;(void)unused;
 BYTE *g=VirtualAlloc(NULL,0x100000,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
 assert(g);
 FILE *f=fopen(argv[1],"rb");assert(f);
 assert(fseek(f,0x400,SEEK_SET)==0&&fread(g+0x1000,1,0xef600,f)==0xef600);
 fclose(f);
 BYTE *baseline=malloc(0x100000);assert(baseline);
 memcpy(baseline,g,0x100000);
 for(unsigned j=0;j<MIRROR_EDIT_COUNT;j++){
  g[mirrorEdits222[j].rva]^=1;
  assert(!setMirror222(g,1));
  g[mirrorEdits222[j].rva]^=1;
  assert(!memcmp(baseline,g,0x100000));
 }
 DWORD old;
 assert(VirtualProtect(g,0x100000,PAGE_READONLY,&old));
 for(unsigned i=0;i<32;i++){
  unsigned role=i%4,active=(i>>2)&1,locals=1+((i>>3)&1);
  int on=useMirror222(active,role,locals);
  assert(on==(active&&locals==2&&(role==1||role==2)));
  assert(setMirror222(g,on)&&setMirror222(g,on));
  if(on){
   f=fopen(argv[2],"wb");assert(f);
   for(int j=0;j<MIRROR_EDIT_COUNT;j++){
    const MirrorEdit222 *p=mirrorEdits222+j;
    fwrite(&p->rva,4,1,f);fwrite(&p->len,4,1,f);fwrite(g+p->rva,1,p->len,f);
   }
   fclose(f);
  }else assert(!memcmp(baseline,g,0x100000));
  for(unsigned j=0;j<MIRROR_EDIT_COUNT;j++){
   MEMORY_BASIC_INFORMATION m;
   assert(VirtualQuery(g+mirrorEdits222[j].rva,&m,sizeof m)&&m.Protect==PAGE_READONLY);
  }
 }
 assert(setMirror222(g,0)&&!memcmp(baseline,g,0x100000));
 VirtualFree(g,0,MEM_RELEASE);free(baseline);
 puts("OK network-only scope, mismatch rejection, repeated activation, page and byte restoration");
}

