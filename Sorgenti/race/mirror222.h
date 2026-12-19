/* PC 2004. FR2 has two local player entries for a network race, but only
   viewport 0 is on this monitor. Keep the two-player HUD, load just the
   mirror frame and allow the local camera to render its secondary view.
   Leave the camera definition, option and normal state checks to FR2. */
typedef struct { DWORD rva, len; BYTE original[6], network[6]; } MirrorEdit222;
static const MirrorEdit222 mirrorEdits222[]={
 // test esi,esi / jne 4a33b1: only the local viewport can use channel 1.
 {0xa3397,6,{0x83,0x7d,0xe4,0x01,0x7f,0x14},{0x85,0xf6,0x75,0x16,0x90,0x90}},
 // LAN uses one display. The HUD reads camera+0x134..0x140. Use the
 // same normalized bounds for the local rear view, not the pre-scaled
 // split rectangle at +0x148..0x154. Keep the native render-size conversion.
 // CALL 48fbf0 -> 48fc00 at 4a3557, on the same page as the camera gate.
 {0xa3557,5,{0xe8,0x94,0xc6,0xfe,0xff},{0xe8,0xa4,0xc6,0xfe,0xff}},
 // After mirror.psd and its option, continue at the multiplayer HUD.
 {0xdadc2,5,{0xa1,0x3c,0x9a,0x79,0x00},{0xe9,0x6e,0x03,0x00,0x00}},
 // Only for the two-entry network grid. Solo has the native mirror.
 {0xdada5,3,{0x83,0xfb,0x01},{0x83,0xfb,0x02}}
};
#define MIRROR_EDIT_COUNT (sizeof mirrorEdits222/sizeof *mirrorEdits222)
static int mirrorActive222;
static int useMirror222(int activeRoom,unsigned role,unsigned locals){
 return activeRoom&&(role==1||role==2)&&locals==2;
}
static int setMirror222(BYTE *image,int enable){
 if(enable==mirrorActive222)return 1;
 if(!image)return 0;
 DWORD protCam,protHud;
 for(unsigned i=0;i<MIRROR_EDIT_COUNT;i++){
  const MirrorEdit222 *p=mirrorEdits222+i;
  if(memcmp(image+p->rva,enable?p->original:p->network,p->len))return 0;
 }
 // Each pair fits on a single page. Check all sites and permissions
 // before changing either path. No file on disk is opened or modified.
 BYTE *cam=image+0xa3397,*hud=image+0xdada5;
 const SIZE_T camSpan=0xa3557+5-0xa3397;
 if(!VirtualProtect(cam,camSpan,PAGE_EXECUTE_READWRITE,&protCam))return 0;
 if(!VirtualProtect(hud,34,PAGE_EXECUTE_READWRITE,&protHud)){
  DWORD dummy;VirtualProtect(cam,camSpan,protCam,&dummy);return 0;
 }
 for(unsigned i=0;i<MIRROR_EDIT_COUNT;i++){
  const MirrorEdit222 *p=mirrorEdits222+i;
  memcpy(image+p->rva,enable?p->network:p->original,p->len);
 }
 DWORD dummy;
 VirtualProtect(hud,34,protHud,&dummy);
 VirtualProtect(cam,camSpan,protCam,&dummy);
 FlushInstructionCache(GetCurrentProcess(),cam,camSpan);
 FlushInstructionCache(GetCurrentProcess(),hud,34);
 mirrorActive222=enable;
 return 1;
}
static void mirror222(int enable){
 if(enable==mirrorActive222)return;
 BYTE *image=(BYTE*)GetModuleHandleW(L"fr2.exe");
 if(image!=(BYTE*)0x400000||image!=(BYTE*)GetModuleHandleW(NULL))return;
 if(!setMirror222(image,enable))logmsg("mirror 22.8: incompatible code or page protection");
 else logmsg(enable?"mirror 22.8: local network view":"mirror 22.8: restored");
}

