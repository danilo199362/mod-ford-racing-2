#define NB181 (64*2160)
static BYTE book[3][NB181+16];
static int loaded181,locked181;
static const char file181[]="SAVEDATA\\FR2-Inverso181.dat";
static DWORD digest181(void){
 DWORD h=2166136261u;
 for(unsigned i=0;i<sizeof book;i++)h=(h^((BYTE*)book)[i])*16777619u;
 return h;
}
static void open181(void){
 for(int i=0;i<3;i++)U((raceBase+0x1e10)+i*4)=(DWORD)(uintptr_t)book[i];
 if(loaded181)return;
 loaded181=1;
 FILE *f=fopen(file181,"rb");
 if(!f){if(GetFileAttributesA(file181)!=INVALID_FILE_ATTRIBUTES)locked181=1;return;}
 DWORD h[2];
 int ok=fread(h,sizeof h,1,f)==1&&h[0]==0x1815246&&fread(book,sizeof book,1,f)==1&&fgetc(f)==EOF&&digest181()==h[1];
 fclose(f);
 if(!ok){locked181=1;memset(book,0,sizeof book);logmsg("reverse-records-invalid-readonly");}
}
static void save181(void){
 if(!loaded181||locked181)return;
 const char *tmp="SAVEDATA\\FR2-Inverso181.tmp";
 DWORD h[]={0x1815246,digest181()};
 FILE *f=fopen(tmp,"wb");
 if(!f){logmsg("records-open-failed");return;}
 int ok=fwrite(h,sizeof h,1,f)==1&&fwrite(book,sizeof book,1,f)==1;
 if(fclose(f)||!ok||!MoveFileExA(tmp,file181,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH))
  logmsg("records-save-failed");
 else logmsg("reverse-records-saved");
}
static int title181(const wchar_t *title){
 static wchar_t text[128];
 if(!title)return 0;
 int i=0;while(i<110&&title[i]){text[i]=title[i];i++;}
 text[i++]=' ';MultiByteToWideChar(CP_UTF8,0,TXT(reverse),-1,text+i,128-i);return (int)(uintptr_t)text;
}
