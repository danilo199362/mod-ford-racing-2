// Authoritative colour at the last point before FR2 creates each live car.
// A client places its own seat first, then the host, then remaining racers.
// The received index is never used as a texture pointer or as a palette slot.
static int paint214(DWORD entry){
 if(!entry||!active||!racing||ended||!worker)return 0;
 DWORD slot=U(entry+16);
 if(slot>=8)return 0;
 EnterCriticalSection(&lock);
 DWORD j=slot;
 if(tx.role==2)j=slot==0?tx.seat:slot==1?0:slot==tx.seat?1:slot;
 int valid=tx.plan.stage==4&&j<8&&j<tx.humans+tx.bots;
 DWORD id=valid?tx.plan.cars[j]:0,colour=valid?tx.plan.paint[j]:0;
 LeaveCriticalSection(&lock);
 if(!id||id>35)return 0; // the expansion handles its own texture banks
 DWORD node=lookup(CAR,id,0);
 if(!node||dataOf(node)!=U(entry))return 0;
 DWORD car=U(entry),count=*(BYTE*)(car+0x22);
 if(!count||count>13||colour!=palette(id,colour,0))return 0;
 DWORD old=U(entry+0x24);
 U(entry+0x24)=colour;
 if(netlog){
  char msg[126];snprintf(msg,sizeof msg,"LAN paint slot=%lu seat=%lu model=%lu selected=%lu previous=%lu",slot,j,id,colour,old);
  logmsg(msg);
 }
 return 1;
}
