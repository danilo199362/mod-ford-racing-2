/* FR2 PC 2004 Stock Car light sources. Supply the game's light submitter
   with a short-lived descriptor. Neither physics nor model data are edited.
   The four Taurus shells share lamp coordinates across all eight liveries. */
typedef struct {float point[4],direction[4],unused[4],color[4];} Light88;
typedef struct Node88 {Light88 *light;DWORD state;struct Node88 *next;} Node88;
typedef struct {
    DWORD entity[2],props[128];
    Node88 nodes[6];
    Light88 lights[6];
} Lamps88;
_Static_assert(sizeof(Light88)==64 && sizeof(Node88)==12,"FR2 32-bit lights");
static Lamps88 stock88;
static DWORD pair88(int first,float x,float y,float z,float red,float green,float blue){
    Node88 *head=NULL;
    for(int k=0;k<2;k++){
        Light88 *l=stock88.lights+first+k;
        l->point[0]=k?x:-x;l->point[1]=y;l->point[2]=z;
        l->direction[2]=z>0?1.f:-1.f;
        l->color[0]=red;l->color[1]=green;l->color[2]=blue;l->color[3]=1.f;
        Node88 *n=stock88.nodes+first+k;
        n->light=l;n->state=0;n->next=head;head=n;
    }
    return (DWORD)head;
}
static DWORD at88(DWORD addr){return *(const DWORD*)addr;}
static float level88(DWORD addr){float f;memcpy(&f,(const void*)addr,4);return f;}
static int taurus88(const char *s){
    return s[0]=='T'&&s[1]=='A'&&s[2]=='U'&&s[3]=='R'&&s[4]=='U'&&s[5]=='S'
        &&s[6]>='A'&&s[6]<='D'&&!s[7];
}
// Before 4cb494, while EDX is still the actual driver, even in Relay.
// EBX will carry the visible actor so the six positions follow a handover.
__attribute__((used,noinline)) static DWORD __cdecl lamps88(DWORD entity){
    if(!entity||at88(entity)!=4)return entity;
    DWORD p=at88(entity+4);
    if(!p)return entity;
    DWORD drive=at88(p+0xc8),car=at88(p+0x134);
    if(!drive||!car||at88(car+0x140)!=5)return entity;
    DWORD body=at88(car+0x174);
    if(!body||!taurus88((const char*)(body+0x58)))return entity;
    // Keep driver and car links empty on this render-only descriptor.
    // Expansion Event 190 then passes the supplied rows through unchanged.
    stock88.entity[0]=4;stock88.entity[1]=(DWORD)stock88.props;
    DWORD *out=stock88.props;
    int reverse=*(BYTE*)(drive+0x11)==255;
    int brake=*(BYTE*)(p+0x1f5)||level88(drive+0x34)>.01f||level88(drive+0x38)>.01f;
    float tail=level88(p+0x1fc);
    if(!(tail>0.f&&tail<=1.f))tail=0.f;
    float strength=level88(0x746db4);
    float rear=strength>.20f?strength:.20f;
    // FR2 multiplies the signal by max(.20, track strength). Keep stop
    // and reverse signals readable on daylight ovals without brightening
    // the headlamps. Let the native brake signal decay after release.
    float signal=reverse||brake?1.f:tail;
    if(rear<.75f)signal*=.75f/rear;
    memcpy(out+0x1fc/4,&signal,4);
    out[0x1b8/4]=pair88(0,.630f,.540f,2.258f,1.f,1.f,1.f);
    out[0x1bc/4]=strength>.0f&&(reverse||!signal)?
        pair88(2,.700f,.730f,-2.303f,.20f,0.f,0.f):0;
    out[0x1c0/4]=!signal?0:reverse?
        pair88(4,.580f,.661f,-2.333f,1.f,1.f,1.f):
        pair88(4,.700f,.730f,-2.303f,1.f,0.f,0.f);
    return (DWORD)stock88.entity;
}
#ifndef TEST253
// Replace only the two register loads immediately BEFORE the native
// call. The call itself is owned by FR2 or by Expansion Event 190.
__declspec(dllexport) __attribute__((naked)) void __cdecl StockView88(void){
    __asm__ volatile(
        "pushal\n\tpushl %edx\n\tcall _lamps88\n\taddl $4,%esp\n\t"
        "movl %eax,20(%esp)\n\tpopal\n\t"
        "movl -36(%ebp),%ebx\n\tmovl -24(%ebp),%eax\n\tret\n\t");
}
static void installLamps88(BYTE *base){
    BYTE *site=base+0xcb48e;
    const BYTE before[]={0x83,0x3a,4,0x75,0x0b,0x8b,0x5d,0xdc,0x8b,0x45,0xe8,0xe8};
    if(memcmp(site-5,before,sizeof before))return;
    DWORD old,tmp,offset=(DWORD)&StockView88-(DWORD)(site+5);
    if(!VirtualProtect(site,6,PAGE_EXECUTE_READWRITE,&old))return;
    site[0]=0xe8;memcpy(site+1,&offset,4);site[5]=0x90;
    FlushInstructionCache(GetCurrentProcess(),site,6);
    VirtualProtect(site,6,old,&tmp);
}
#endif
