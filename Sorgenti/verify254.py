"""Emulate the actual Drafting and Duel ASI in isolation, or with a local FR2 image."""
from pathlib import Path
import struct,sys,hashlib,pefile
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX as A, UC_X86_REG_EBX as B, UC_X86_REG_EDX as D, UC_X86_REG_ESP as SP, UC_X86_REG_EBP as BP, UC_X86_REG_EIP as IP
def verify(asi,image=None):
    if not __debug__: raise RuntimeError("Enable assertions")
    p=pefile.PE(data=Path(asi).read_bytes())
    u=Uc(UC_ARCH_X86,UC_MODE_32)
    u.mem_map(0x400000,0x600000)
    if image:u.mem_write(0x400000,bytes(image))
    base=p.OPTIONAL_HEADER.ImageBase
    u.mem_map(base,(p.OPTIONAL_HEADER.SizeOfImage+4095)&~4095)
    u.mem_write(base,bytes(p.get_memory_mapped_image()))
    export={e.name:base+e.address for e in p.DIRECTORY_ENTRY_EXPORT.symbols}
    site=export[b'DraftSites254']
    def r(a):return struct.unpack('<I',u.mem_read(a,4))[0]
    def w(a,n):u.mem_write(a,struct.pack('<I',n&0xffffffff))
    def stub(a,s):u.mem_write(a,bytes.fromhex(s));u.ctl_remove_cache(a,a+32)
    fn={}
    for j in range(19):
        at,expected,target,call=struct.unpack('<4I',u.mem_read(site+16*j,16))
        offset=at+5 if call else 0
        if image:
            assert not call or u.mem_read(at,1)[0]==232
            assert (r(at+call)+offset)&0xffffffff==expected,hex(at)
        if call:stub(at,'e8')
        w(at+call,target-offset)
        fn[at]=target
    ctx=0x890000;bp=0x920000;stack=0x930000;end=0x950000
    player=0x910000;car=player+0x100
    def run(start,stop=end,a=0,d=0,b=0,pop=4):
        for reg,val in [(SP,stack),(BP,bp),(A,a),(D,d),(B,b)]:u.reg_write(reg,val)
        w(stack,end)
        u.emu_start(start,stop,count=50000)
        assert u.reg_read(IP)==stop,(hex(start),hex(u.reg_read(IP)))
        assert u.reg_read(SP)==stack+pop,(hex(start),hex(u.reg_read(SP)))
        return u.reg_read(A),u.reg_read(D)
    w(0x52c5d0,ctx);w(ctx+0x58,1)
    w(0x7851f8,player);w(player+4,car)
    w(0x7851f4,player+0x600)
    stub(0x4adb10,'b8 00 00 94 00 c3')
    if not image:stub(0x4ae0c0,'fe 05 2e 02 91 00 80 3d 2e 02 91 00 09 0f 97 c0 0f b6 c0 c3')
    for mode in [5,3,7,1]:
        w(ctx,mode)
        w(bp-28,mode);w(0x77f8f4,3);w(0x77f8fc,1)
        run(r(0x484ecc),0x485024,pop=0)
        assert r(bp-28)==mode
        run(r(0x484ed0),0x48505a,pop=0)
        assert r(bp-28)==(5 if mode==1 else mode)
        assert r(0x77f8f4)==(9 if mode==1 else 3)
        assert r(0x77f8fc)==(2 if mode==1 else 1)
        run(r(0x4851f4),0x485293 if mode==1 else 0x48529d,pop=0)
    assert r(0x77f918)==9 and r(0x77f960)==2
    w(0x7862b4,0x960000)
    u.mem_write(0x960000,'DA 1 A 5.\0'.encode('utf-16le'))
    stub(0x474c10,'a1 b4 62 78 00 c3')
    addr,_=run(fn[0x4854e5])
    assert u.mem_read(addr,18).decode('utf-16le')=='DA 2 A 9.' and r(0x7862b4)==0x960000
    if image:
        stub(0x4d02b0,'c3')
        stub(0x484ee0,'c3')
        for n in range(2,10):
            for key,step in [(2,-1),(3,1)]:
                w(0x77f8fc,n);w(0x980000,key);w(stack+16,end)
                run(0x48533d,a=0x980000,pop=20)
                assert r(0x77f8fc)==max(2,min(9,n+step))
                for kind in (1,2):
                    w(0x77f91c,kind)
                    run(0x4853c4,a=0x980000,pop=20)
                    assert r(0x77f91c)==3-kind
    for n in [2,3,4,5,6,7,8,9,2]:
        for kind in [1,2]:
            w(0x77f8fc,n);w(0x77f8f4,1);w(ctx+0x48,3)
            run(r(0x484ecc),0x485024,pop=0)
            assert r(0x77f8fc)==n and r(0x77f8f4)==9
            a,slots=run(0x46ebe2,0x470150,ctx,n,kind,-4)
            assert slots==min(7,n) and a==ctx and r(ctx+0x48)==9
            w(bp-0x44,kind)
            assert run(fn[0x47021b])[0]==kind
            stub(0x4ae020,'b8 %02x 00 00 00 c3'%(slots+1))
            total=run(fn[0x4aee03])[0];assert total==n+1,(n,slots,total)
            w(ctx+0xdc8,0);w(ctx+0xdfc,1234)
            for i in range(1,n+1):
                if image:run(fn[0x4af39c],a=i,pop=8)
                # The engine spawns the first car, then asks for the next ID.
                if i<n:
                    assert run(fn[0x4af411],0x4ae2c0,player,i+1,pop=0)==(player,i%7+1)
                else: assert run(fn[0x4af411],a=player,d=i+1,pop=12)[0]==0
            if image: assert r(ctx+0xdc8)==min(n,6) and r(ctx+0xdfc)==1234
            w(0x940348,0);run(fn[0x4aee9b])
            callback=r(0x940348);assert callback
            w(car+0x12e,1);w(0x7851dc,0x42700000)
            run(callback,a=player+0x600)
            assert r(car+0x12e)==1
            for lap in range(1,10):
                run(callback,a=player)
                assert (r(car+0x12e)&255)==lap+1
                assert (r(0x7851dc)==0)==(lap==9)
    w(ctx,5);w(ctx+0x48,3)
    assert run(fn[0x46ebe2],0x470150,ctx,1,pop=0)[1]==1 and r(ctx+0x48)==3
    assert run(fn[0x4aee03])[0]==3
    w(0x940348,0);run(fn[0x4aee9b]);assert not r(0x940348)
    # Duel uses the same rows as Drafting, with a different lap rule.
    for n in [2,3,4,5,6,7,8,9,2]:
        for kind in (1,2):
            w(ctx,8); w(bp-28,8); w(0x77f8fc,n); w(0x77f8f4,1)
            w(0x77f91c,kind)
            run(r(0x484ecc),0x485024,pop=0)
            assert r(0x77f8f4)==r(0x77f8fc)==n and r(bp-28)==8
            run(r(0x484ed0),0x48505a,pop=0)
            assert r(bp-28)==5 and r(ctx)==8
            run(r(0x4851f4),0x485293,pop=0)
            assert r(0x77f918)==9 and r(0x77f960)==2
            w(ctx+0x48,3)
            a,slots=run(0x46ebe2,0x470150,ctx,n,kind,-4)
            assert slots==min(7,n) and a==ctx and r(ctx+0x48)==n
            assert u.reg_read(B)==kind
            stub(0x4ae020,'b8 %02x 00 00 00 c3'%(slots+1))
            for retry in range(2):
                assert run(fn[0x4b21e9])[0]==1+n
                w(ctx+0xdc8,0);w(ctx+0xdfc,1234)
                for i in range(1,n+1):
                    if image:run(fn[0x4b2324],a=i,pop=8)
                    if i<n:
                        assert run(fn[0x4b23ea],0x4ae2c0,player,i+1,pop=0)==(player,i%7+1)
                    else:assert run(fn[0x4b23ea],a=player,d=i+1,pop=12)[0]==0
                if image:assert r(ctx+0xdc8)==min(n,6) and r(ctx+0xdfc)==1234
    # 25.6. Test the compiled selector, retired slots, actual result
    # arguments and signed HUD distance with a synthetic straight and seam.
    from unicorn.x86_const import UC_X86_REG_ECX as CX,UC_X86_REG_EDI as DI,UC_X86_REG_ESI as SI
    def fl(a,x):u.mem_write(a,struct.pack('<f',x))
    def entry(a):return r(a+16)
    def grid(mode,n=9):
        w(ctx,mode);w(ctx+0x58,1);w(ctx+0xb80,0);w(0x77f8fc,n)
        run(r(0x484ecc),0x485024,pop=0)
        run(fn[0x46ebe2],0x470150,ctx,n,1,0)
        w(bp-0x44,1)
        run(fn[0x47021b])
    stub(0x483ff0,'c3')
    stub(0x46d1c0,'c20400')
    u.reg_write(SI,ctx+0xd60)
    for n in range(2,10):
        grid(8,n)
        stub(0x4ae020,'b8 %02x 00 00 00 c3'%(min(n,7)+1))
        run(fn[0x4b21e9])
        for i in range(1,n+1):
            w(ctx+0xdc8,min(i-1,6))
            run(fn[0x4b2324],pop=8)
            w(ctx+0xdc8,min(i,6))
            run(fn[0x483e3b],0x483e45,pop=0)
            assert (u.reg_read(B),r(stack))==(i,n),(i,n,u.reg_read(B),r(stack))
    w(0x7853f4,player); rival=0x913000;w(0x7853f0,rival);w(rival+4,rival+0x100)
    track=0x970000;nodes=0x971000;axis=0x972000
    w(0x7997a0,track);w(track,nodes);w(track+0x24,axis);w(track+0x94,100)
    for j in range(100):
        fl(nodes+16*j,(j+50)%100*10);fl(axis+j*4,j/100)
    fl(bp+8,1000);u.reg_write(CX,player)
    for sign in (-1,1):
        for centre in (0,.25,.75):
            for metres in (6,12,23,29):
                fl(car+0x68,centre);fl(rival+0x168,(centre+sign*metres/1000)%1)
                fl(car+0x44,500);fl(rival+0x144,500+sign*metres)
                fl(stack+4,7-sign*.020);fl(stack+8,7.)
                stub(stack+128,'d91d00009800')
                u.reg_write(SP,stack);w(stack,stack+128);u.reg_write(D,rival)
                u.emu_start(fn[0x4ae962],stack+134,count=2000)
                assert u.reg_read(IP)==stack+134 and u.reg_read(SP)==stack+12
                diff=struct.unpack('<f',u.mem_read(0x980000,4))[0]*1000
                assert abs(diff-sign*metres)<.02,(centre,sign,metres,diff)
    # Both position registrations and signed gap use the current pair.
    # Deliberately invert the native rank and accumulated progress.
    fl(0x785398,1000)
    for lap in range(1,10):
        w(0x7853a8,lap)
        for seam in (0.,.25):
            for direction in (1,-1):
                for j in range(100):
                    fl(nodes+16*j,direction*((j+50)%100)*10)
                fl(car+0x68,seam);fl(car+0x44,500)
                fl(car+0x4c,2);fl(rival+0x14c,-1)
                for distance in (122.,58.,41.,39.,26.,12.,5.,1.,.15,.01,-.02,-.1,-.8,-3.,-8.,-23.,-40.,-62.,-89.,-105.,-18.,-.1,.02,.1,9.):
                    if abs(distance)>.06:side=1 if distance>0 else -1
                    fl(rival+0x168,(seam+distance/1000)%1)
                    fl(rival+0x144,500+direction*distance)
                    fl(car+0x64,lap+seam)
                    fl(rival+0x164,lap+seam-side*.020)
                    w(car+0x12d,1 if side>0 else 2)
                    w(stack,end)
                    u.reg_write(CX,player)
                    fl(stack+4,lap+seam-side*.020);fl(stack+8,lap+seam)
                    u.reg_write(SP,stack);w(stack,stack+128);u.reg_write(D,rival)
                    u.emu_start(fn[0x4ae962],stack+134,count=2000)
                    assert u.reg_read(IP)==stack+134
                    value=struct.unpack('<f',u.mem_read(0x980000,4))[0]*1000
                    assert value*side>0 and abs(value-distance)<.07,(lap,distance,value)
                    for callback in (0x4b2295,0x4b22a4):
                        u.reg_write(CX,123)
                        run(r(callback),0x4b25de,player,42,18,-8)
                        assert u.reg_read(B)==(2 if side>0 else 1),(lap,distance,callback)
                        assert r(stack-4)==18 and r(stack-8)==123 and u.reg_read(D)==42
                    assert r(car+0x12d)==(1 if side>0 else 2)
    run(r(0x4b2295),0x4b25d2,rival,pop=-8)
    w(0x7853f0,0);run(r(0x4b22a4),0x4b25d2,player,pop=-8)
    w(0x7853f0,rival)
    print('OK 25.7 Duel: 900 paired gap and rank checks, 1..9, wrap, mirrored road, ties and repasses')


    listaddr=0x961000;head=0x962000
    w(ctx+0x70,listaddr);w(listaddr+8,head);w(bp-0x28,listaddr)
    pool=0x930800
    for j in range(8):
        d=head+128*j+16
        w(d-4,d+112 if j<7 else 0);w(d+4,1 if j else 4);w(d+16,j);w(d+0x24,4)
        w(d,pool)
        model=pool+512*j;w(model+0x22,3);w(model+0x4c,1);w(model+0x60,4);w(model+0x74,10)
        w(bp-0x98+4*j,model)
    w(bp-0x3c,2)
    w(bp-0x34,pool)
    stub(0x4ae020,'b808000000c3')
    samples=set()
    for mode in [1,8]:
        for n in (2,3,4,5,6,7,8):
            for seed in range(12):
                grid(mode)
                cars=[]
                for j in range(1,8):
                    d=head+128*j+16
                    u.reg_write(SI,ctx);u.reg_write(DI,d);u.reg_write(CX,n)
                    paint=run(fn[0x4703e9],a=ctx,d=pool)[0]
                    chosen=r(d)
                    assert paint in (1,4,10) and (chosen!=pool or paint!=4)
                    assert chosen in range(pool,pool+512*n,512)
                    if chosen==pool:
                        w(bp-0x14,d)
                        assert run(fn[0x49c029],0x49bf50,d=4,pop=0)[1] in (1,10)
                    cars.append(chosen)
                assert len(set(cars[:n]))==min(n,7)
                assert all(a!=b for a,b in zip(cars,cars[1:]))
                samples.add(tuple(cars))
                run(fn[0x4b21e9 if mode==8 else 0x4aee03])
                slots=[run(fn[0x4b23ea if mode==8 else 0x4af411],0x4ae2c0,d=j,pop=0)[1] for j in (8,9)]
                assert slots[0]!=slots[1] and min(slots)>=1 and max(slots)<=7
                if n>2:assert cars[slots[0]-1]!=cars[-1] and cars[slots[0]-1]!=cars[slots[1]-1]
    assert len(samples)>50
    # Repeated Mixed starts, with the same game seed and catalog each time.
    # A full class of 13 leaves twelve different opponents in solo.
    for j in range(20):
        w(bp-0x98+4*j,pool+512*j)
        w(pool+512*j+0x22,3)
    for people in [1,2]:
        grids=set()
        for round_id in range(32):
            w(ctx,5);w(ctx+0x58,people);w(ctx+0xb80,3 if people==2 else 0)
            w(0x52d184,1234);w(bp-0x3c,people+2)
            w(head+128+20,4 if people==2 else 1);w(head+128+16,pool+512)
            run(fn[0x46ebe2],0x470150,ctx,6,1,0)
            w(bp-0x44,1)
            chosen=[]
            for j in range(people,people+6):
                d=head+128*j+16
                u.reg_write(SI,ctx);u.reg_write(DI,d);u.reg_write(CX,people+12)
                run(fn[0x4703e9],0x49b2d0,ctx,pool,pop=0)
                assert u.reg_read(D)==r(d) and r(d) in range(pool+512*people,pool+512*(people+12),512)
                chosen.append(r(d))
            assert len(set(chosen))==6 and r(0x52d184)==1234
            if round_id:assert len(set(chosen).intersection(previous))==(0 if round_id%2 else 1),(round_id,chosen,previous)
            previous=chosen
            grids.add(tuple(chosen))
        assert len(grids)>26
    w(bp-0x44,2);w(d,pool)
    run(fn[0x4703e9],0x49b2d0,ctx,pool,pop=0)
    assert r(d)==pool
    print('OK 25.8 solo and split, 64 mixed starts, 12 choices per pair, remixed between cycles, Same unchanged')
    # Run the actual host's compiled inner loop (flow15.h) with the ASI
    # index callback. Keep human IDs and the selected room fixed across rounds.
    from unicorn.x86_const import UC_X86_REG_ESI,UC_X86_REG_ECX,UC_X86_REG_EDI
    host=0x9a4000
    code=bytes.fromhex('8974240c8b74241885f60f447424088b44241069c00d661900055ff36e3c8944241031d2f7f68b7c941c8b44b4188944941c897cb4188d46ff8b74240c894424188b4424148d0488893c98')
    assert code in Path(asi).read_bytes()
    u.mem_write(host,code)
    stub(host+34,'e8');w(host+35,export[b'HostGrid258']-host-39);stub(host+39,'909090')
    def room258(group,humans,candidates,count,round_id):
        f=stack
        ids=0x978000
        for j,c in enumerate(humans):w(ids+4*j,c)
        w(f,group);w(f+8,len(candidates));w(f+16,779);w(f+20,ids);w(f+24,len(candidates))
        for j,c in enumerate(candidates):w(f+28+4*j,c)
        for j in range(count):
            u.reg_write(SP,f);u.reg_write(B,j);u.reg_write(UC_X86_REG_ECX,len(humans))
            u.reg_write(UC_X86_REG_ESI,(779^(round_id*2654435761))&0xffffffff)
            u.emu_start(host,host+len(code),count=50000)
            assert u.reg_read(IP)==host+len(code) and u.reg_read(SP)==f
            assert u.reg_read(B)==j and u.reg_read(UC_X86_REG_ECX)==len(humans)
        assert [r(ids+4*j) for j in range(len(humans))]==humans
        return [r(ids+4*(len(humans)+j)) for j in range(count)]
    group=[1,2,3,4,5,6,7,100,101,102,103,104,105,106]
    orders=set()
    for i in range(40):
        result=room258(2,[1,101],group,6,i+1)
        assert len(set(result))==6 and not {1,101}.intersection(result)
        if i:assert len(set(result+prev))==(12 if i%2 else 11)
        prev=result
        orders.add(tuple(sorted(result)))
    assert len(orders)>34
    for people in range(2,8):
        for size in range(1,21):
            ids=list(range(1,size+1))
            people_ids=[ids[j%size] for j in range(people)]
            result=room258(3,people_ids,ids,8-people,3)
            assert len(set(result))==min(size,8-people)
            assert all(x in ids for x in result)
            if size>1:assert all(a!=b for a,b in zip(result,result[1:]))
    print('OK 25.8 LAN host, 40 consecutive grids + 120 small/full classes, humans preserved')

    print('OK 25.6 Duel scores 2..9, 24 signed passes, 168 mixed grids, paint protection and slot reuse')


    for mode,humans,flow in [(8,2,3),(8,1,3),(5,1,0),(3,1,0),(7,1,0)]:
        w(ctx,mode);w(ctx+0x58,humans);w(ctx+0xb80,flow)
        w(0x77f8f4,4);w(0x77f8fc,3);w(ctx+0x48,4)
        run(r(0x484ecc),0x485024,pop=0)
        assert r(0x77f8f4)==4
        assert run(fn[0x46ebe2],0x470150,ctx,3,pop=0)[1]==3 and r(ctx+0x48)==4
    print("OK Duel 2-9, locked laps, Mixed/Same, retries, other modes")

    print("OK Drafting 2-9, Mixed/Same, nine laps, final target and reset", "FR2" if image else "standalone")
if __name__=='__main__':
    image=None
    if len(sys.argv)>2:
        path=Path(sys.argv[2])
        assert hashlib.sha256(path.read_bytes()).hexdigest()=='de0e88a1bda9df8aebd1ea1d27ce7bae500645aea9722e96b385324812e49768'
        image=pefile.PE(str(path)).get_memory_mapped_image()
    verify(sys.argv[1],image)
