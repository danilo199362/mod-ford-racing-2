/* FR2 PC 2004 / Drafting (CATCH) and Duel (VERSUS), free race options and mixed bot grids.
   Calls use the game's x86 register convention. No files are modified. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <wchar.h>
#include <string.h>
#define U(a) (*(volatile DWORD *)(a))
#define USED __attribute__((used,noinline))
#define ENTRY __attribute__((used,naked)) static void
#define CODE(x) __asm__ volatile(".intel_syntax noprefix\n" x "\n.att_syntax prefix")
#define ARGS "pushad\n"
#define DONE "popad\n"
enum { LAPS=9, SLOTS=7, MAX_TARGETS=9 };
enum { CATCH=1, VERSUS=8 };
static volatile DWORD menu, menuMode, session, sessionMode, flow, count, live;
static volatile DWORD draftEnabled=1, duelEnabled=1;
static DWORD freeMode(DWORD ctx){
    if(!ctx || U(ctx+0x58)!=1 || U(ctx+0xb80)==3)return 0;
    DWORD mode=U(ctx);
    if((mode==CATCH && draftEnabled) || (mode==VERSUS && duelEnabled))return mode;
    return 0;
}
static DWORD lapsFor(DWORD mode,DWORD n){return mode==VERSUS?n:LAPS;}
static DWORD targets(DWORD n){return n<2?2:n>MAX_TARGETS?MAX_TARGETS:n;}
static USED int options(void){
    DWORD ctx=U(0x52c5d0);
    menuMode=freeMode(ctx);
    menu=menuMode?ctx:0;
    if(!menu)return 0;
    U(0x77f960)=2;
    U(0x77f918)=MAX_TARGETS;
    U(0x77f8fc)=targets(U(0x77f8fc));
    U(0x77f8f4)=lapsFor(menuMode,U(0x77f8fc));
    return 1;
}
// FR2 sets a disabled flag per row. Keep the actual mode on the first row
// (laps locked), then use the Standard presentation on rows 2 and 3.
// Only a stack local in the renderer changes, never the active mode.
ENTRY paint(void){
    CODE(ARGS "call _options\n" DONE "push 0x485024\nret");
}
ENTRY opponents(void){
    CODE("cmp dword ptr [_menu],0\nje 1f\npush eax\nmov eax,[_menuMode]\ncmp [ebp-0x1c],eax\npop eax\njne 1f\n"
         "mov dword ptr [ebp-0x1c],5\n1: push 0x48505a\nret");
}
ENTRY lapsKey(void){
    CODE("push eax\nmov eax,[0x52c5d0]\ntest eax,eax\njz 1f\n"
         "cmp eax,[_menu]\njne 1f\nmov eax,[eax]\ncmp eax,[_menuMode]\njne 1f\n"
         "pop eax\npush 0x485293\nret\n1: pop eax\npush 0x48529d\nret");
}
// Help ID 0x249. Retain the game's own language. Substitute only the
// numeric range while the native help routine formats this row.
static wchar_t help[256];
static volatile DWORD savedHelp;
static USED void beginHelp(void){
    savedHelp=0;
    if(!menu || menu!=U(0x52c5d0) || freeMode(menu)!=menuMode)return;
    wchar_t *s=(wchar_t*)U(0x785990+0x249*4);
    if(!s)return;
    unsigned first=0,last=0;
    for(unsigned i=0;i<256;i++){
        wchar_t c=s[i];help[i]=c;
        if(!c){
            if(first && last>first){
                help[first]=L'2';help[last]=L'9';
                savedHelp=(DWORD)s;U(0x785990+0x249*4)=(DWORD)help;
            }
            return;
        }
        if(c==L'1')first=i;
        if(c==L'5'||c==L'9')last=i;
    }
}
static const DWORD USED_HELP __attribute__((used))=0x474c10;
ENTRY amountHelp(void){
    CODE(ARGS "call _beginHelp\n" DONE "call dword ptr [_USED_HELP]\n"
         "push eax\nmov eax,[_savedHelp]\ntest eax,eax\njz 1f\n"
         "mov [0x7862b4],eax\n1: pop eax\nret");
}
#include "variety258.h"
// Shuffle in a private stream. Never advance FR2's global physics RNG.
static DWORD state256, deck256[21], left256, size256;
static DWORD cars256[8];
static volatile DWORD mixed256,wins256,extra256[2];
static DWORD draw256(DWORD n){
    state256=state256*1664525u+1013904223u;
    return (state256>>8)%n;
}
static void reset256(void){
    localSlot258=0;
    size256=left256=wins256=mixed256=0;
    for(unsigned j=0;j<8;j++)cars256[j]=0;
    extra256[0]=1;extra256[1]=2;
    state256^=U(0x52d184);
    draw256(1);
}
static DWORD paint256(DWORD car,DWORD own){
    DWORD n=*(BYTE*)(car+0x22),ids[13],used=0;
    if(n>13)return 0;
    for(DWORD j=0;j<n;j++){
        DWORD id=U(car+0x4c+20*j);
        if(!id||id>12||id==own)continue;
        DWORD k=0;
        while(k<used&&ids[k]!=id)k++;
        if(k==used)ids[used++]=id;
    }
    return used?ids[draw256(used)]:0;
}
static int import256(DWORD car){
    DWORD body=U(car+0x174);
    if(!body)return 0;
    const char *s=(const char*)(body+0x58);
    return s[0]=='X'&&s[1]>='0'&&s[1]<='2'&&s[2]>='0'&&s[2]<='9'&&!s[3];
}
static DWORD humanPaint256(DWORD frame){
    DWORD list=U(frame-0x28),q=list?U(list+8):0;
    for(int j=0;j<8&&q;j++,q=U(q+12)){
        DWORD d=(q+31)&~15u;
        if(U(d+4)==4&&U(d)==U(frame-0x34))return U(d+0x24);
    }
    return U(session+0xc08);
}
// The grid builder has already gathered the current class in its
// 20-entry local array. The player's expansion car may be outside it.
static USED DWORD assign256(DWORD frame,DWORD n,DWORD entry,DWORD ctx){
    if(!ctx||ctx!=gridContext258||U(0x52c5d0)!=ctx||U(frame-0x44)!=1||
       !entry||U(entry+4)!=1||n<1||n>20||localSlot258>=7)return 0;
    int special=session==ctx&&freeMode(ctx)==sessionMode;
    DWORD group=U(frame-0x3c),own=U(frame-0x34);
    if(!own||group>6||group==5||(!special&&(!group||U(ctx+0x58)>2)))return 0;
    // Keep the original exclusion of the player's car outside Duel/Catch.
    DWORD colour=special?humanPaint256(frame):0;
    if(!size256){
        int eligible=special&&(import256(own)?*(BYTE*)(own+0x22)>1:paint256(own,colour)!=0);
        for(DWORD j=0;j<=n;j++){
            DWORD car=j==n?own:U(frame-0x98+4*j);
            if(!car||(car==own&&!eligible))continue;
            if(!contains258(deck256,size256,car))deck256[size256++]=car;
        }
    }
    if(!size256)return 0;
    DWORD players[2],humans=0;
    if(!special&&U(ctx+0x58)==2){
        DWORD list=U(frame-0x28),q=list?U(list+8):0;
        for(int j=0;j<8&&q&&humans<2;j++,q=U(q+12)){
            DWORD d=(q+31)&~15u;
            if(U(d+4)==4)players[humans++]=U(d);
        }
    }
    if(!left256)left256=size256;
    DWORD k=choose258(&local258[group],deck256,left256,players,humans,localSlot258++,state256);
    DWORD picked=deck256[k];
    deck256[k]=deck256[left256-1];deck256[left256-1]=picked;
    DWORD car=deck256[--left256],slot=U(entry+16);
    U(entry)=car;
    if(!special)return 0; // the original per-car paint selector runs next
    mixed256=1;
    if(slot>=1&&slot<=7)cars256[slot]=car;
    // Imported skins are independent texture banks assigned by the
    // expansion. Their duplicated donor material ID is not a colour.
    if(import256(car))return U(car+0x4c);
    return paint256(car,car==own?colour:0);
}
ENTRY select256(void){
    CODE(ARGS "push esi\npush edi\npush ecx\npush ebp\ncall _assign256\nadd esp,16\n"
         "test eax,eax\njz 1f\nmov [esp+28],eax\n" DONE "ret\n"
         "1: " DONE "mov edx,[edi]\npush 0x49b2d0\nret");
}
// Seats 8 and 9 must reuse retired hardware slots. Prefer underused
// models, never the immediately preceding one if there is an alternative.
static void reuse256(void){
    if(!mixed256||!cars256[7])return;
    DWORD prev=cars256[7];
    for(int j=0;j<2;j++){
        DWORD best=100,choices=0;
        for(DWORD k=1;k<=7;k++){
            DWORD car=cars256[k];
            if(!car||(j&&extra256[0]==k))continue;
            DWORD cost=(car==prev?16:0);
            for(DWORD i=1;i<=7;i++)cost+=cars256[i]==car;
            if(j)cost+=cars256[extra256[0]]==car;
            if(cost<best){best=cost;choices=0;}
            if(cost==best&&!draw256(++choices))extra256[j]=k;
        }
        prev=cars256[extra256[j]];
    }
}
// Called after any expansion paint override. When a short deck wraps,
// a native alternative must still win over the player's paint.
static USED DWORD finalPaint256(DWORD entry,DWORD paint){
    if(!mixed256||!session||session!=U(0x52c5d0)||freeMode(session)!=sessionMode||
       !entry||U(entry+4)!=1||!U(entry)||import256(U(entry)))return paint;
    DWORD list=U(session+0x70),q=list?U(list+8):0;
    for(int i=0;i<8&&q;i++,q=U(q+12)){
        DWORD d=(q+31)&~15u;
        if(U(d+4)==4&&U(d)==U(entry)&&U(d+0x24)==paint){
            DWORD alternative=paint256(U(entry),paint);
            if(alternative){U(entry+0x24)=alternative;return alternative;}
            break;
        }
    }
    return paint;
}
ENTRY finishPaint256(void){
    CODE(ARGS "push edx\npush dword ptr [ebp-0x14]\ncall _finalPaint256\nadd esp,8\n"
        "mov [esp+20],eax\n" DONE "push 0x49bf50\nret");
}


// Called only when committing the racing options. Do not expand any
// native physics, paint or start grid array past eight vehicles.
static USED DWORD gridSize(DWORD ctx,DWORD n){
    session=sessionMode=live=count=0;
    reset256();
    gridContext258=ctx;
    if(!menu||ctx!=menu||freeMode(ctx)!=menuMode)return n;
    session=ctx;sessionMode=menuMode;flow=U(ctx+0xb80);
    count=targets(n);
    U(ctx+0x48)=lapsFor(sessionMode,count);
    return count>SLOTS?SLOTS:count;
}
ENTRY grid(void){
    CODE(ARGS "push edx\npush eax\ncall _gridSize\nadd esp,8\n"
         "mov [esp+20],eax\n" DONE "push 0x470150\nret");
}
// The original CATCH-only branch forced Mixed. Follow the player's
// choice via the normal FR2 Mixed/Same selector. Stock keeps its liveries.
ENTRY model(void){
    CODE("mov eax,[0x52c5d0]\ncmp eax,[_session]\njne 1f\ncmp dword ptr [ebp-0x44],1\njne 2f\nmov dword ptr [_mixed256],1\n2: "
         "cmp dword ptr [eax],1\njne 1f\ncmp dword ptr [ebp-0x44],2\njne 1f\n"
         "mov eax,2\nret\n1: mov eax,[eax]\nret");
}
static DWORD lastPair257,round257;
static int side257;
static USED DWORD raceSize(DWORD actual){
    DWORD ctx=U(0x52c5d0);
    live=0;lastPair257=round257=0;side257=0;
    if(session && session==ctx && freeMode(ctx)==sessionMode &&
       U(ctx+0xb80)==flow && U(ctx+0x48)==lapsFor(sessionMode,count) &&
       actual==1+(count>SLOTS?SLOTS:count)){
        live=count;wins256=0;
        if(live>SLOTS)reuse256();
        return live+1;
    }
    return actual;
}
static const DWORD nativeCount __attribute__((used))=0x4ae020;
ENTRY roster(void){
    CODE("call dword ptr [_nativeCount]\n" ARGS
         "push eax\ncall _raceSize\nadd esp,4\nmov [esp+28],eax\n" DONE "ret");
}
// VERSUS uses (roster size - human count) both for its HUD and for
// the native lap check. One winning crossing retires one opponent.
// The last null target ends the duel. Losing still ends it immediately.
// Each target is retired by FR2 before the next one is activated. After
// number seven, reuse two retired drivers. Do not wrap the
// final request: a null target invokes the original victory path.
ENTRY nextTarget(void){
    CODE("cmp dword ptr [_live],0\nje 1f\ncmp edx,[_live]\nja 2f\n"
         "cmp edx,7\njbe 1f\nmov edx,[_extra256+edx*4-32]\n1: push 0x4ae2c0\nret\n"
         "2: xor eax,eax\nret 8");
}
// Native result detail arrays at +DCC and +DE4 have six entries each.
// Totals use +D94/+D98 and are maintained separately for all nine.
ENTRY detail(void){
    CODE("push ecx\nmov ecx,[0x52c5d0]\ncmp dword ptr [ecx+0xdc8],6\npop ecx\n"
         "jae 1f\npush 0x46d1c0\nret\n1: ret 4");
}
// CATCH normally ends on the last capture or on timeout. Also apply
// FR2's lap counter to the player's finish-line callback, never to AI.
static const DWORD nativeLap __attribute__((used))=0x4ae0c0;
ENTRY crossing(void){
    CODE("cmp eax,[0x7851f8]\njne 1f\ncmp dword ptr [_live],0\nje 1f\n"
         "cmp dword ptr [0x7851f4],0\nje 1f\n" ARGS
         "mov edx,9\ncall dword ptr [_nativeLap]\ntest eax,eax\njz 2f\n"
         "mov dword ptr [0x7851dc],0\n2: " DONE "1: ret");
}
static const DWORD nativeTick __attribute__((used))=0x4adb10;
ENTRY registerTick(void){
    CODE("call dword ptr [_nativeTick]\ncmp dword ptr [_live],0\nje 1f\n"
         "mov dword ptr [eax+0x348],offset _crossing\n1: ret");
}
// Keep the bounded native detail list. Count every won duel independently.
ENTRY duelDetail256(void){
    CODE("cmp dword ptr [_live],0\nje 1f\ncmp dword ptr [_sessionMode],8\njne 1f\n"
         "push eax\nmov eax,[_live]\ncmp [_wins256],eax\npop eax\njae 1f\n"
         "inc dword ptr [_wins256]\n1: jmp _detail");
}
static const DWORD label256 __attribute__((used))=0x483ff0;
ENTRY result256(void){
    // Replay the original label call, then replace 'push 3 / mov ebx,[esi+68]'.
    CODE("call dword ptr [_label256]\nadd esp,4\n"
         "cmp dword ptr [_sessionMode],8\njne 1f\ncmp dword ptr [_live],0\nje 1f\n"
         "mov ebx,[0x52c5d0]\ncmp ebx,[_session]\njne 1f\n"
         "add ebx,0xd60\ncmp ebx,esi\njne 1f\n"
         "push dword ptr [_live]\nmov ebx,[_wins256]\npush 0x483e45\nret\n"
         "1: push 3\nmov ebx,[esi+0x68]\npush 0x483e45\nret");
}


// A Duel has one active pair. The HUD must not compare the retired
// driver's previous total with the current player's lap count.
#define F256(a) (*(const float*)(a))

static int duel257(DWORD player,DWORD rival){
    return live&&sessionMode==VERSUS&&session&&U(0x52c5d0)==session&&
           freeMode(session)==VERSUS&&player&&rival&&player!=rival&&
           player==U(0x7853f4)&&rival==U(0x7853f0)&&U(player+4)&&U(rival+4);
}
// Positive means that the rival leads. Interpolate the road direction
// across node boundaries so passing on the inside does not flip the sign.
static float separation257(DWORD p,DWORD r,float length,float original){
    float a=F256(p+0x68),b=F256(r+0x68);
    if(!(a>=0&&a<=1&&b>=0&&b<=1&&length>100.f&&length<100000.f))return original;
    float delta=b-a;
    if(delta>.5f)delta-=1.f;
    if(delta<-.5f)delta+=1.f;
    float meters=delta*length;
    float limit=length*.35f;
    if(limit>200.f)limit=200.f;
    if(meters>limit||meters< -limit)return original;
    DWORD track=U(0x7997a0);
    if(!track||meters>65.f||meters< -65.f)return delta;
    DWORD n=U(track+0x94),nodes=U(track),path=U(track+0x24);
    if(n<4||n>65536||!nodes||!path)return delta;
    float dx=F256(r+0x44)-F256(p+0x44),dy=F256(r+0x48)-F256(p+0x48),dz=F256(r+0x4c)-F256(p+0x4c);
    float sq=dx*dx+dy*dy+dz*dz;
    if(!(sq>=0.f&&sq<=1600.f))return delta;
    float mid=a+delta*.5f;
    if(mid>=1)mid-=1;
    if(mid<0)mid+=1;
    DWORD lo=0,hi=n;
    while(lo+1<hi){
        DWORD at=(lo+hi)/2;
        if(F256(path+4*at)<=mid)lo=at;else hi=at;
    }
    DWORD x=nodes+16*lo,y=nodes+16*((lo+1)%n);
    DWORD prev=lo?x-16:nodes+16*(n-1),next=nodes+16*((lo+2)%n);
    float f=F256(path+4*lo),end=lo+1<n?F256(path+4*(lo+1)):1.f;
    float t=end>f?(mid-f)/(end-f):.5f;
    if(!(t>=0&&t<=1))t=.5f;
    float vec[3],t2=0;
    for(int j=0;j<3;j++){
        DWORD o=4*j;
        float center=F256(y+o)-F256(x+o);
        float adj=(1-t)*(F256(x+o)-F256(prev+o))+t*(F256(next+o)-F256(y+o));
        vec[j]=.5f*(center+adj);
        t2+=vec[j]*vec[j];
    }
    if(!(t2>.01f&&t2<40000.f))return delta;
    float along=(dx*vec[0]+dy*vec[1]+dz*vec[2])/__builtin_sqrtf(t2);
    if(!(along*along<=sq+.01f&&sq-along*along<225.f))return delta;
    float w=(1600.f-sq)/700.f;
    if(w>1.f)w=1.f;
    return delta+(along/length-delta)*w;
}
static USED float lead256(DWORD player,DWORD rival,float other,float mine,float length){
    float original=other-mine;
    if(!duel257(player,rival)||!(length>100.f&&length<100000.f))return original;
    DWORD p=U(player+4),r=U(rival+4);
    float lead=separation257(p,r,length,original);
    DWORD round=U(0x7853a8);
    if(lastPair257!=rival||round257!=round){
        lastPair257=rival;round257=round;side257=0;
    }
    // Six centimetres of tie tolerance, never a car-length threshold.
    if(lead*length>.06f)side257=1;
    else if(lead*length<-.06f)side257=-1;
    else if(!side257)side257=lead<0?-1:1;
    else return side257*.001f/length;
    return lead;
}
static USED DWORD place257(DWORD driver){
    DWORD player=U(0x7853f4),rival=U(0x7853f0);
    if(driver!=player||!duel257(player,rival))return 0;
    float length=F256(0x785398);
    if(!(length>100.f&&length<100000.f))return 0;
    float lead=lead256(player,rival,F256(U(rival+4)+0x64),F256(U(player+4)+0x64),length);
    return lead<0?1:2;
}
// Replace only VERSUS's two position draw registrations. Do not write to
// the race standings, physics, or the native finish line arbitration.
ENTRY position257(void){
    CODE("push ebx\npush ecx\n" ARGS
         "push eax\ncall _place257\nadd esp,4\nmov [esp+16],eax\n" DONE
         "test ebx,ebx\njnz 1f\npush 0x4b25d2\nret\n"
         "1: push 0x4b25de\nret");
}

ENTRY gap256(void){
    // 4ae940: ECX player, EDX active rival, EBP+8 track length.
    CODE(ARGS "push dword ptr [ebp+8]\npush dword ptr [esp+44]\npush dword ptr [esp+44]\n"
         "push edx\npush ecx\ncall _lead256\nadd esp,20\n" DONE "ret 8");
}

typedef struct { DWORD at,expected; void (*fn)(void); DWORD isCall; } Site;
__declspec(dllexport) const Site DraftSites254[]={
    {0x484ecc,0x485024,paint,0},{0x484ed0,0x48505a,opponents,0},
    {0x4851f4,0x48529d,lapsKey,0},
    {0x4854e5,0x474c10,amountHelp,1},{0x46ebe2,0x470150,grid,1},
    {0x47021b,0x46cdd0,model,1},{0x4aee03,0x4ae020,roster,1},
    {0x4af39c,0x46d1c0,detail,1},{0x4af411,0x4ae2c0,nextTarget,1},
    {0x4aee9b,0x4adb10,registerTick,1},
    {0x4b21e9,0x4ae020,roster,1},{0x4b2324,0x46d1c0,duelDetail256,1},
    {0x4b23ea,0x4ae2c0,nextTarget,1},
    {0x4703e9,0x49b2d0,select256,1},{0x483e3b,0x483ff0,result256,1},
    {0x4ae962,0x4ae140,gap256,1},{0x49c029,0x49bf50,finishPaint256,1},
    {0x4b2295,0x4b25d0,position257,0},{0x4b22a4,0x4b25d0,position257,0}
};
static void installDraft(void){
    if(U(0x483e40)!=0x5e8b036a||*(BYTE*)0x483e44!=0x68)return;
    state256=GetTickCount();
    DWORD old[_countof(DraftSites254)]={0};
    unsigned i=0;
    for(;i<_countof(DraftSites254);i++){
        const Site *p=DraftSites254+i;
        DWORD back=p->isCall?p->at+5:0;
        if((p->isCall && *(BYTE*)p->at!=0xe8)|| U(p->at+p->isCall)+back!=p->expected)break;
        if(!VirtualProtect((void*)p->at,5,PAGE_EXECUTE_READWRITE,old+i))break;
    }
    if(i==_countof(DraftSites254)){
        for(unsigned j=0;j<i;j++){
            const Site *p=DraftSites254+j;
            U(p->at+p->isCall)=(DWORD)p->fn-(p->isCall?p->at+5:0);
            FlushInstructionCache(GetCurrentProcess(),(void*)p->at,5);
        }
    }
    while(i){DWORD tmp;--i;VirtualProtect((void*)DraftSites254[i].at,5,old[i],&tmp);}
}

static int known258(const wchar_t *path,const BYTE *expected) {
    HCRYPTPROV provider=0;
    HCRYPTHASH hash=0;
    BYTE digest[32],buf[8192];
    DWORD size=sizeof digest;
    FILE *f=_wfopen(path,L"rb");
    if(!f)return 0;
    int ok=CryptAcquireContextW(&provider,NULL,NULL,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)
        &&CryptCreateHash(provider,CALG_SHA_256,0,0,&hash);
    size_t n;
    while(ok && (n=fread(buf,1,sizeof buf,f)))ok=CryptHashData(hash,buf,(DWORD)n,0);
    ok=ok&&!ferror(f)&&CryptGetHashParam(hash,HP_HASHVAL,digest,&size,0)
         &&size==32&&!memcmp(digest,expected,32);
    if(hash)CryptDestroyHash(hash);
    if(provider)CryptReleaseContext(provider,0);
    fclose(f);
    return ok;
}
static int pc2004(const wchar_t *path){
    static const BYTE expected[]={
        0xde,0x0e,0x88,0xa1,0xbd,0xa9,0xdf,0x8a,0xeb,0xd1,0xea,0x1d,0x27,0xce,0x7b,0xae,
        0x50,0x06,0x45,0xae,0xa9,0x72,0x2e,0x96,0xb3,0x85,0x32,0x48,0x12,0xe4,0x97,0x68};
    return known258(path,expected);
}
static const BYTE priv258[]={0xc3,0x7a,0x19,0x8b,0x08,0xb0,0x90,0x90,0xd9,0x3e,0xfa,0x72,0xed,0x95,0xd2,0xbf,0xb4,0x03,0x8f,0xee,0xaa,0x51,0x8f,0x03,0x59,0x6a,0xf6,0x71,0xd4,0x6c,0xe5,0x93};
static const BYTE pub258[]={0x07,0x70,0xc2,0xd4,0x38,0xc1,0x3d,0x2c,0x3e,0xf2,0xd5,0x78,0x80,0xd2,0xa2,0x24,0x2f,0xdc,0x08,0x6a,0xaa,0x2d,0x2e,0x5c,0x6b,0x13,0xef,0x9d,0xf8,0x77,0xbd,0xbc};
static const BYTE mixedLoop258[]={0x89,0x74,0x24,0x0c,0x8b,0x74,0x24,0x18,0x85,0xf6,0x0f,0x44,0x74,0x24,0x08,0x8b,0x44,0x24,0x10,0x69,0xc0,0x0d,0x66,0x19,0x00,0x05,0x5f,0xf3,0x6e,0x3c,0x89,0x44,0x24,0x10,0x31,0xd2,0xf7,0xf6,0x8b,0x7c,0x94,0x1c,0x8b,0x44,0xb4,0x18,0x89,0x44,0x94,0x1c,0x89,0x7c,0xb4,0x18,0x8d,0x46,0xff,0x8b,0x74,0x24,0x0c,0x89,0x44,0x24,0x18,0x8b,0x44,0x24,0x14,0x8d,0x04,0x88,0x89,0x3c,0x98};

static void installHost258(wchar_t *path,wchar_t *last){
    static const wchar_t file[]=L"FR2Mod\\FR2Race21.dll";
    if(last+1-path+_countof(file)>MAX_PATH)return;
    wcscpy(last+1,file);
    // Keep the two original 25.2 cores accepted by Expansion 2.9.7.
    DWORD rva=known258(path,priv258)?0x9381:known258(path,pub258)?0x8c81:0;
    if(!rva)return;
    HMODULE race=GetModuleHandleW(path);
    if(!race)race=LoadLibraryW(path);
    if(!race||memcmp((BYTE*)race+rva,mixedLoop258,sizeof mixedLoop258))return;
    BYTE *site=(BYTE*)race+rva+0x22;
    DWORD old,tmp;
    if(!VirtualProtect(site,8,PAGE_EXECUTE_READWRITE,&old))return;
    site[0]=0xe8;U(site+1)=(DWORD)HostGrid258-(DWORD)(site+5);
    memset(site+5,0x90,3);
    FlushInstructionCache(GetCurrentProcess(),site,8);
    VirtualProtect(site,8,old,&tmp);
}

__declspec(dllexport) void __cdecl InitializeASI(void) {
    BYTE *base=(BYTE*)GetModuleHandleW(NULL);
    if(base!=(BYTE*)0x400000)return;
    wchar_t path[MAX_PATH];
    DWORD n=GetModuleFileNameW(NULL,path,MAX_PATH);
    if(!n||n>=MAX_PATH)return;
    wchar_t *last=wcsrchr(path,L'\\');
    if(!last||_wcsicmp(last+1,L"fr2.exe")||!pc2004(path))return;
    static const wchar_t config[]=L"FR2Mod\\Config.ini";
    if(last+1-path+_countof(config)>MAX_PATH)return;
    wcscpy(last+1,config);
    if(GetFileAttributesW(path)==INVALID_FILE_ATTRIBUTES ||
       !GetPrivateProfileIntW(L"Patch",L"Enabled",1,path))return;
    draftEnabled=GetPrivateProfileIntW(L"Patch",L"DraftOptions",1,path);
    duelEnabled=GetPrivateProfileIntW(L"Patch",L"DuelOptions",1,path);
    installDraft();
    if(GetPrivateProfileIntW(L"Patch",L"LAN",1,path))installHost258(path,last);
}
