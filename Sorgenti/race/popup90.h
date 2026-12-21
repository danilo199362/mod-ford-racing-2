// Ford Racing 2 PC 2004: use the same short confirmation as the main
// menu, with the original localized title, question, OK and Cancel.
// All UI calls stay on the menu thread, outside the room lock.
static DWORD parent90;
static int shown90;
#ifndef MENU82_TEST
static int attached90(void){
 return parent90&&U(0x52cadc)==parent90;
}
static DWORD open90(void){
 DWORD focus=U(0x52c730);
 if(!focus||U(0x52cadc)||!U(0x52caf0)||!U(0x52cb00)||
    !U(0x52caf8)||!U(0x52cafc)||!U(0x52cae8)||!U(0x52caf4))return 0;
 DWORD question=U(0x785990+4*0x13b),ok=U(0x785990+4*0xf2),cancel=U(0x785990+4*0xe3);
 if(!question||!ok||!cancel)return 0;
 // Do not call the main menu's exit handler. The default callback
 // only dismisses the dialog. Session teardown stays in the LAN flow.
 DWORD both=1,callback=0,interactive=1;
 __asm__ volatile("call *%4":"+a"(question),"+d"(both),"+b"(callback),"+c"(interactive)
                  :"r"(0x481930):"memory","cc");
 __asm__ volatile("call *%2":"+a"(ok),"+d"(cancel):"r"(0x482030):"ecx","memory","cc");
 return U(0x52cadc)==focus?focus:0;
}
static void dismiss90(void){
 __asm__ volatile("call *%0"::"r"(0x481e70):"eax","ecx","edx","ebx","memory","cc");
}
static void move90(int choice,int sound){
 DWORD target=U(choice==EXIT_OK89?0x52caf8:0x52cafc);
 if(!target||target==U(0x52c730))return;
 DWORD button=target;
 __asm__ volatile("call *%1":"+a"(button):"r"(0x45d210):"ecx","edx","memory","cc");
 __asm__ volatile("call *%1":"+a"(target):"r"(0x475870):"ecx","edx","memory","cc");
 if(sound){
  DWORD cue=6;
  __asm__ volatile("call *%1":"+a"(cue):"r"(0x4d02b0):"ecx","edx","memory","cc");
 }
}
#endif
static void close90(void){
 if(attached90())dismiss90();
 parent90=0;shown90=EXIT_NONE89;
}
static int sync90(int choice){
 if(!choice){close90();return 0;}
 if(parent90&&!attached90()){
  // A native dismissal must never close the LAN room or reopen the box.
  parent90=0;shown90=exit89=EXIT_NONE89;
  return 0;
 }
 if(!parent90){
  parent90=open90();
  if(!parent90)return 0;
  shown90=EXIT_CANCEL89;
  move90(shown90,0);
 }
 if(shown90!=choice){
  shown90=choice;
  move90(choice,1);
 }
 return 1;
}

