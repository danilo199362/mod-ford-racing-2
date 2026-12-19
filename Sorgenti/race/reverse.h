/* AI_TRACK after parsing, before native distance/edge preparation. */
typedef struct {float x,y,z,pad;} Vec18;
static int reverseLine(void *track){
 DWORD t=(DWORD)(uintptr_t)track;
 if(!t)return 0;
 int n=U(t+0x94);
 if(n<3||n>4096)return 0;
 Vec18 *p=(Vec18*)U(t),*side=(Vec18*)U(t+4),*dir=(Vec18*)U(t+8);
 float *r=(float*)U(t+0x28),*l=(float*)U(t+0x2c),*radius=(float*)U(t+0x30);
 if(!p||!side||!dir||!r||!l||!radius)return 0;
 for(int i=1;i<n-i;i++){
  int j=n-i;
#define SWAP18(a,T) do{T tmp=a[i];a[i]=a[j];a[j]=tmp;}while(0)
  SWAP18(p,Vec18);SWAP18(side,Vec18);SWAP18(dir,Vec18);
  SWAP18(r,float);SWAP18(l,float);SWAP18(radius,float);
#undef SWAP18
 }
 for(int i=0;i<n;i++){
  side[i].x=-side[i].x;side[i].y=-side[i].y;side[i].z=-side[i].z;
  dir[i].x=-dir[i].x;dir[i].y=-dir[i].y;dir[i].z=-dir[i].z;
  /* +28 is full width; +2c is signed offset. */ l[i]=-l[i];radius[i]=-radius[i];
 }
 return n;
}
