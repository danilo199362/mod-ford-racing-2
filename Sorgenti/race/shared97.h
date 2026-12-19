// Local ABI between the two DLLs. Only Ghost97 is serialized.
typedef struct { DWORD node[24]; BYTE category[24],colors[24],*paint; } Catalog97;
typedef struct {DWORD model,paint;} Paint98;
typedef struct { DWORD seed,seat,players,total; } Room97;
typedef struct { float xyz[3]; signed char axes[6]; BYTE leg,active; } Ghost97;
typedef struct { DWORD slot; Ghost97 state; } Update97;
static unsigned seat97(unsigned local,unsigned seat){
 if(!seat)return local;
 return !local?seat:local==1?0:local==seat?1:local;
}
