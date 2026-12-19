#define U(x) (*(DWORD*)(x))
static DWORD tab[210],nodes[10][128],roots[4][8];
static int step(int module,int status){
 DWORD arg[]={module,status,(DWORD)tab};tab[0]=module;
 return event(17,arg);
}
static void init(void){
 DWORD lists[]={0x52f8b8,0x52fa24,0x52feb8};
 for(int i=0;i<3;i++){U(lists[i])=(DWORD)roots[i];roots[i][2]=(DWORD)nodes;}
 for(int i=0;i<9;i++){
  nodes[i][3]=(DWORD)nodes[i+1];U((((DWORD)nodes[i]+31)&~15u)+0x140)=i==8?4:2;
 }
 U(0x52cb7c)=(DWORD)nodes[9];nodes[9][33]=9;U(0x77f8f0)=3;
}
static int waitstep(int module,int status){
 DWORD st=GetTickCount();
 do{if(step(module,status)==2)return 1;Sleep(15);}while(GetTickCount()-st<3500);
 printf("timeout %d ",module);return 0;
}
