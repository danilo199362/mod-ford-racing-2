// Keep the room count separate from mode descriptions. Only touch the
// current screen on its UI thread. The engine owns and frees the text copy.
static int caption226(wchar_t *out,const wchar_t *title,DWORD count,unsigned capacity){
 if(!title||!count||capacity<2||capacity>8||count>capacity)return 0;
 int n=0;
 while(n<54&&title[n])n++;
 if(!n||n>=54)return 0;
 memcpy(out,L"LAN 0/0   ",10*sizeof(*out));
 out[4]+=count;out[6]+=capacity;
 memcpy(out+10,title,(n+1)*sizeof(*out));
 return 1;
}
static DWORD uiCall226(DWORD fn,DWORD object,const wchar_t *value){
 __asm__ volatile("call *%2" : "+a"(object),"+d"(value) : "r"(fn) : "ecx","memory","cc");
 return object;
}
static void roomTitle226(DWORD mod,DWORD state){
 static DWORD original,owner226;
 static wchar_t lastCaption[64];
 if(tx.role!=1)return;
 if((mod!=1&&mod!=21&&mod!=37&&mod!=43)||state==3)return;
 if(GetModuleHandleW(NULL)!=GetModuleHandleW(L"fr2.exe"))return;
 DWORD screen=U(0x52c9ac);
 if(!screen||U(screen)>=9)return;
 // Use the optional lookup. Some transitional screens have no Ford bar.
 DWORD el=uiCall226(0x458ed0,screen,L"TITLE");
 if(!el||U(el)>=9||U(0x77aeac+4*U(el))!=0x466ee0)return;
 DWORD data=U(el+4);
 if(!data)return;
 DWORD id=U(data+0x13c);
 const wchar_t *text=(const wchar_t*)U(data+0x138);
 int ours=!id&&original&&owner226==data&&text&&!wcscmp(text,lastCaption);
 if(ours)id=original;
 if(!id||id>2048)return;
 if(state!=4||unwind){
  if(ours){U(data+0x13c)=original;original=0;}
  return;
 }
 DWORD strings=U(0x52bd10);
 wchar_t caption[64];
 if(!strings||!caption226(caption,(const wchar_t*)U(strings+id*4),tx.count,tx.capacity))return;
 if(ours&&!wcscmp(caption,lastCaption))return;
 uiCall226(0x466ee0,el,caption);
 if(!U(data+0x138))return;
 wcscpy(lastCaption,caption);
 owner226=data;original=id;U(data+0x13c)=0;
}

