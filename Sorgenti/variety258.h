/* Mixed bot grids. The caller removes the chosen index from its live pool.
   This state holds identities only, never dereferences a previous car. */
enum { MAX258=21 };
typedef struct {
    DWORD seen[MAX258], used, now[7], before[7], last, seed, remix;
} History258;
static History258 local258[7], host258[7];
static DWORD localSlot258,gridContext258;
static DWORD random258(History258 *h){
    DWORD x=(h->seed+=0x9e3779b9u);
    x=(x^(x>>16))*0x7feb352du;
    x=(x^(x>>15))*0x846ca68bu;
    return x^(x>>16);
}
static int contains258(const DWORD *ids,DWORD n,DWORD id){
    for(DWORD j=0;j<n;j++)if(ids[j]==id)return 1;
    return 0;
}
static DWORD choose258(History258 *h,const DWORD *pool,DWORD left,
                       const DWORD *human,DWORD people,DWORD slot,DWORD seed){
    if(!slot){
        memcpy(h->before,h->now,sizeof h->now);
        memset(h->now,0,sizeof h->now);
        h->seed+=seed;
        // With exactly two grids in the eligible class, banning overlap
        // forever would alternate the same two sets. After a complete
        // cycle, trade one randomly chosen seat to break that pattern.
        DWORD seats=0,eligible=0,fresh=0;
        while(seats<7&&h->before[seats])seats++;
        for(DWORD j=0;j<left;j++){
            if(contains258(human,people,pool[j]))continue;
            eligible++;
            fresh+=!contains258(h->seen,h->used,pool[j]);
        }
        h->remix=~0u;
        if(!fresh){
            h->used=0;
            if(seats>=3&&eligible==2*seats)h->remix=1+random258(h)%(seats-1);
        }
    }
    DWORD best=~0u,pick=0,ties=0;
    for(DWORD j=0;j<left;j++){
        DWORD id=pool[j];
        // Never repeat immediate neighbours within the grid when the
        // class wraps. Prefer unused models and rotate across races.
        DWORD score=64*(slot && id==h->last)
            +32*contains258(human,people,id)
            +16*contains258(h->seen,h->used,id)
            +8*(contains258(h->before,7,id)^(slot==h->remix))
            +4*(id==h->before[slot])
            +2*(id==h->last);
        if(score<best){best=score;pick=j;ties=1;}
        else if(score==best&&random258(h)%++ties==0)pick=j;
    }
    DWORD id=pool[pick];
    // Exhaustion can occur part way through a grid. The caller's shortened
    // pool still prevents picking any car twice before the full field cycles.
    if(h->used>=MAX258||contains258(h->seen,h->used,id))h->used=0;
    h->seen[h->used++]=id;
    h->last=h->now[slot]=id;
    return pick;
}
// A separate record per class on the host. The released FR2Race21 module
// retains its Plan validation, colour policy, acknowledgement and retries.
// Only replace the index used inside roster()'s Mixed loop in race/flow15.h.
static USED DWORD hostIndex258(const DWORD *frame,DWORD left,DWORD people,DWORD slot){
    DWORD group=frame[0],total=frame[2];
    if(group<1||group>6||group==5||slot>=6||people<2||people+slot>=8||
       left>total||total>MAX258||!frame[5])return frame[4]%left;
    return choose258(&host258[group],frame+7,left,(DWORD*)frame[5],people,slot,frame[3]);
}
__declspec(dllexport) __attribute__((naked)) void HostGrid258(void){
    // EBX = bot ordinal, ECX = humans, ESI = number of candidates left.
    CODE(ARGS "lea eax,[esp+36]\npush ebx\npush ecx\npush esi\npush eax\n"
         "call _hostIndex258\nadd esp,16\nmov [esp+20],eax\n" DONE
         "mov edi,[esp+edx*4+32]\nret");
}

