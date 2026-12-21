// Called only for keys in the initial waiting room or the in-session lobby.
static WCHAR letter92(int scan){
 if(scan<2||scan>=128)return 0;
 BYTE state[256]={0};
 HKL layout=GetKeyboardLayout(0);
 UINT vk=MapVirtualKeyExW(scan,MAPVK_VSC_TO_VK_EX,layout);
 if(!vk||vk==VK_TAB||vk==VK_ESCAPE||vk==VK_RETURN)return 0;
 if(GetAsyncKeyState(VK_SHIFT)&0x8000)state[VK_SHIFT]=0x80;
 if(GetAsyncKeyState(VK_RMENU)&0x8000)state[VK_MENU]=state[VK_CONTROL]=0x80;
 WCHAR letters[8];
 int count=ToUnicodeEx(vk,scan,state,letters,8,4,layout);
 if(count==1&&printable92(letters[0])){
  CharUpperBuffW(letters,1);
  return printable92(letters[0])?letters[0]:0;
 }
 if(scan>=71&&scan<=83)return character(scan);
 return 0;
}
// One Enter may reach both the keyboard and menu callbacks.
static int enterGuard93(void){
 return chat92.guarded&&GetTickCount()-chat92.enterAt<350u;
}
static int chatKey92(int scan){
 if(!chat92.typing&&(scan==28||scan==156)&&enterGuard93()){
  consume90(scan);return 1;
 }
 if(exit89||skip81||!available92())return 0;
 if(!chat92.typing){
  if(scan==0xc9||scan==0xd1){
   if(scan==0xc9&&chat92.scroll+1<chat92.count)chat92.scroll++;
   if(scan==0xd1&&chat92.scroll)chat92.scroll--;
  }else if(scan==20){
   armed81=0;cancel92();chat92.typing=1;
  }else return 0;
 }else{
  size_t len=wcslen(chat92.draft);
  if(scan==1)cancel92();
  else if(scan==28||scan==156){
   if(!chat92.submitting){
    chat92.submitting=1;
    if(!validText92(chat92.draft)||submit92(chat92.draft)){
     chat92.guarded=1;chat92.enterAt=GetTickCount();cancel92();
    }
    chat92.submitting=0;
   }
  }else if(scan==14){
   if(len)chat92.draft[len-1]=0;
  }else if(len<CHAT_LEN92){
   WCHAR c=letter92(scan);
   if(c){chat92.draft[len]=c;chat92.draft[len+1]=0;}
  }
 }
 consume90(scan);
 return 1;
}
