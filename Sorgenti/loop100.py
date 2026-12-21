"""Dynamic lobbies on localhost. No game files or public network required."""
from pathlib import Path
import random, subprocess as sp, sys, tempfile, time
src=Path(__file__).resolve().parent
def ask(p,cmd='status'):
 p.stdin.write(cmd+'\n');p.stdin.flush()
 line=p.stdout.readline()
 if not line:raise RuntimeError(('peer stopped',p.pid,cmd,p.poll()))
 data=[int(x) for x in line.split()]
 return data if cmd=='status' else data[0]
def wait(check,*peers,timeout=4):
 end=time.monotonic()+timeout
 while time.monotonic()<end:
  if check():return
  time.sleep(.025)
 raise AssertionError([ask(p) for p in peers])
def until(p,cmd):wait(lambda:ask(p,cmd),p)
def leave(p):
 p.stdin.write('quit\n');p.stdin.flush()
 assert p.wait(timeout=3)==0
def start(peer):
 until(peer,'enter');until(peer,'mode')
 assert not ask(peer,'car')
def grid(h,*clients):
 wait(lambda:ask(h)[7]==2,h)
 assert ask(h,'track')
 until(h,'start')
 assert not ask(h,'grid')
 for p in clients:
  until(p,'car');until(p,'track')
  assert not ask(p,'grid')
 until(h,'grid')
 for p in clients:until(p,'grid')
 for p in (h,*clients):assert not ask(p,'gate')
 for p in (h,*clients):until(p,'gate')
 for p in (h,*clients):
  st=ask(p)
  assert st[10] and st[1]==1+len(clients) and st[12]==len(clients)-1+st[9],st
def run(cap,bots,abrupt,expanded,scenario=''):
 workers=[];port=random.randrange(32000,49000)
 def peer(role=2):
  p=sp.Popen([exe,str(port),str(cap),str(bots),str(role),str(expanded)],cwd=work,stdin=sp.PIPE,stdout=sp.PIPE,text=True)
  workers.append(p)
  assert p.stdout.readline().strip()=='lan'
  return p
 try:
  h=peer(1)
  wait(lambda:ask(h)[3]==int(bots>0),h)
  if not bots:
   assert ask(h,'waiting') and not ask(h,'enter') and ask(h,'waiting')
  if scenario=='closefirst':
   until(h,'prompt');until(h,'close')
   print('OK 25.94 initial room confirmation, no guests',flush=True)
   return
  if scenario=='back89':
   a=peer();wait(lambda:ask(h)[1]==2,h)
   until(h,'prompt');until(h,'enter')
   for _ in range(3):
    until(h,'escmode');until(h,'prompt')
    assert ask(a)[3] and ask(a)[2]==1
    until(h,'enter')
   until(h,'escmode')
   b=peer();wait(lambda:ask(h)[1]==3,h)
   start(h);start(a);start(b);until(h,'car');grid(h,a,b)
   for p in (h,a,b):assert ask(p,'results') and ask(p,'back') and ask(p,'lobby')
   until(h,'prompt');until(h,'enter');until(h,'escmode');until(h,'close')
   print('OK 25.94 Esc, repeat, cancel, stay connected, join, race, postrace, close',flush=True)
   return
  if scenario=='solo':
   until(h,'enter');until(h,'mode');until(h,'car')
   assert ask(h,'track')
   outsider=peer();until(outsider,'busy')
   until(h,'start');until(h,'grid');until(h,'gate')
   assert ask(h)[1]==1 and ask(h)[12]==bots-1
   assert ask(h,'results') and ask(h,'back') and ask(h,'lobby')
   wait(lambda:ask(h)[1]==2,h)
   start(h);start(outsider);until(h,'car');grid(h,outsider)
   print('OK solo +',bots,'bots -> waiting guest admitted next race',flush=True)
   return
  if isinstance(scenario,int):
   clients=[]
   for n in range(3):
    clients.append(peer())
    wait(lambda:ask(h)[1]==n+2,h,*clients)
   for p in (h,*clients):
    if p==h:until(p,'enter')
    until(p,'stock'+str(scenario))
   until(h,'mode');assert not ask(h,'car')
   assert ask(h,'check91'+str(scenario))
   for j,p in enumerate(clients):
    until(p,'enter');until(p,'mode')
    assert ask(p,'check91'+str(scenario))
    if j==2:until(p,'stock'+str(32+(scenario-31)%4)) # stale native selection
    assert not ask(p,'car')
   until(h,'car')
   grid(h,*clients)
   for p in (h,*clients):assert ask(p,'grid91'+str(scenario))
   print('OK Stock',scenario,'4 humans + 4 AI, individual paint, stale card, race grid',flush=True)
   return

  if scenario=="fault93":
   a=peer()
   peers=(h,a)
   for p in peers:until(p,'chatready')
   for p in peers:assert ask(p,'fault93 1')
   for i,p in enumerate(peers):
    for scan in (20,30,28):assert ask(p,'chatkey'+str(scan))
    assert ask(p,'guard93')
    for q in peers:
     until(q,'chatlast '+('1' if p==h else '0')+' A')
     until(q,'drained93')
     assert ask(q,'view93 '+str(i+1))
   for p in peers:assert ask(p,'fault93 2')
   for p in peers:
    for _ in range(2):assert ask(p,'chatpost SAME')
   for p in peers:until(p,'chatnum6');until(p,'drained93')
   time.sleep(.2)
   for p in peers:assert ask(p,'view93 6') and ask(p,'fault93 3')
   assert ask(a,'chatpost CLIENT-HOLD') and ask(h,'chatpost HOST-HOLD')
   time.sleep(1.7)
   for p in peers:assert ask(p,'fault93 0')
   for p in peers:
    until(p,'chatlast 0 CLIENT-HOLD')
    until(p,'drained93')
    assert ask(p,'view93 8')
   assert ask(a,'chatorder')==ask(h,'chatorder')
   print('OK 25.94 two-way lobby with 6 bots, lost chat datagrams, triplicates, deliberate repeats, Enter guard, 1.7s chat outage, ordered views',flush=True)
   return
  if scenario=="chat":
   a=peer();wait(lambda:ask(h)[1]==2,h)
   for p in (h,a):until(p,'chatready')
   for p in (h,a):
    assert ask(p,'chatkey20') and ask(p,'typing')
    for scan in (30,57,20,14,211,203,205):assert ask(p,'chatkey'+str(scan))
    assert ask(p,'typing') and ask(p,'chatkey1') and ask(p,'idle92')
    assert ask(p,'chatnum0')
   assert ask(h,'chatpost FIRST')
   until(a,'chatlast 1 FIRST')
   others=[peer() for _ in range(6)]
   peers=[h,a]+others
   wait(lambda:ask(h)[1]==8,h)
   for p in others:until(p,'chatready');assert ask(p,'chatnum0')
   assert not ask(a,'chatpost '+'A'*121) and not ask(h,'chatpost    ')
   assert ask(a,'chatpost '+'W'*120)
   for p in peers:until(p,'chatlast 0 '+'W'*120)
   assert ask(h,'chatfault')
   for i in range(5):
    for j,p in enumerate(peers):assert ask(p,'chatpost MSG-%s-%s'%(i,j))
   for p in peers:until(p,'chatnum32')
   wait(lambda:len(set(ask(p,'chatorder') for p in peers))==1,*peers,timeout=10)
   assert ask(h,'chatkey20') and ask(h,'chatkey57') and ask(h,'chatkey30') and ask(h,'chatkey28') and ask(h,'idle92')
   for p in peers:until(p,'chatlast 1  A')
   until(h,'enter')
   wait(lambda:not ask(a,'chatready'),a)
   assert not ask(h,'chatpost CLOSED')
   until(h,'escmode')
   for p in peers:until(p,'chatready')
   for p in others:leave(p)
   wait(lambda:ask(h)[1]==2,h)
   start(h);start(a);until(h,'car');grid(h,a)
   for p in (h,a):assert not ask(p,'chatpost RACE')
   for p in (h,a):assert ask(p,'results') and ask(p,'back') and ask(p,'lobby')
   for p in (h,a):until(p,'chatready');assert ask(p,'chatlast 1  A')
   for p in (h,a):
    assert ask(p,'chatkey20') and ask(p,'typing') and ask(p,'chatkey1') and ask(p,'idle92')
    assert ask(p,'chatkey20') and ask(p,'chatkey30') and ask(p,'chatkey28') and ask(p,'idle92')
    for q in (h,a):until(q,'chatlast '+('1' if p==h else '0')+' A')
   print('OK 25.94 chat, 8 UDP peers, 120/121 boundary, order, invalid inputs, compact, off during setup/race, post-race T/Enter/Esc',flush=True)
   return
  if scenario=='kick':
   a=peer();wait(lambda:ask(h)[1]==2,h)
   c=peer();wait(lambda:ask(h)[1]==3,h)
   until(h,'list');until(a,'list')
   assert ask(h,'nav205') and ask(h,'nav211')
   time.sleep(.31);assert ask(h,'nav211')
   until(a,'flag');wait(lambda:ask(h)[1]==2,h)
   assert not ask(c,'flag')
   start(h);assert not ask(h,'nav211')
   b=peer();until(b,'busy');start(c);until(h,'car')
   wait(lambda:ask(c,'picked')==3,h,c)
   grid(h,c)
   for p in (h,c):assert ask(p,'results') and ask(p,'back') and ask(p,'lobby')
   wait(lambda:ask(h)[1]==3,h)
   until(h,'list');until(c,'list')
   assert ask(h,'nav205') and ask(h,'nav211')
   time.sleep(.31);assert ask(h,'nav211')
   until(c,'flag');wait(lambda:ask(h)[1]==2,h)
   print('OK host kick before/after, car statuses, admission locked, results to room',flush=True)
   return
  assert ask(h)[:2]==[1,1] and ask(h)[9]==bots
  until(h,'count1')
  a=peer();wait(lambda:ask(h)[1]==2,h)
  until(a,'count2');until(h,'count2');start(h);assert not ask(h,'car')
  start(a);until(h,'car')
  if scenario=='drop':
   assert ask(h,'track')
   until(h,'start')
   assert not ask(h,'grid')
   leave(a)
   wait(lambda:ask(h)[4]==2,h)
   assert not ask(h,'grid') and not ask(h,'start')
   assert not ask(h,'track') and ask(h,'mode')
   assert ask(h,'native')==2 and ask(h)[10]==0
   b=peer();wait(lambda:ask(h)[1]==2,h)
   start(h);start(b);until(h,'car');grid(h,b)
   print('OK last guest left before grid, new guest admitted',flush=True)
   return
  grid(h,a)
  if scenario=='reserve':
   assert ask(h)[0:2]==[2,2] and ask(h)[9]==4 and ask(h)[13]==4
   b=peer();until(b,'busy');until(b,'count3');c=peer();until(c,'busy');until(b,'count4');until(c,'count4')
   assert ask(h)[:2]==[4,2] and ask(h)[9]==4 and not ask(b,'enter') and not ask(c,'enter')
   assert ask(h,'finish') and ask(h,'back') and ask(a,'back')
   until(h,'mode');assert not ask(h,'car')
   for p in (a,b,c):start(p)
   until(h,'car');grid(h,a,b,c)
   assert ask(h)[:2]==[4,4] and ask(h)[9]==4
   print('OK four human slots + four bots: six cars -> two waiting -> eight cars',flush=True)
   return
  if scenario=='duel':
   assert ask(h)[12]==0 and ask(h)[9]==0
   leave(a);wait(lambda:ask(h)[4]==2,h)
   assert ask(h,'drive') and ask(h,'finish') and ask(h,'back')
   assert not ask(h,'mode') and not ask(h,'start') and not ask(h,'grid')
   b=peer();wait(lambda:ask(h)[1]==2,h)
   start(h);start(b);until(h,'car');grid(h,b)
   print('OK two humans without bots, next round waits for another player',flush=True)
   return
  if cap==2:
   outsider=peer();time.sleep(.45)
   assert not ask(outsider)[3] and ask(h)[0]==2 and ask(h)[9]==6
   print('OK 2 humans + 6 bots, no extra seats',flush=True)
   return
  late=peer();until(late,'busy')
  assert ask(h)[:2]==[3,2]
  assert not ask(late,'enter')
  if abrupt:
   a.kill();a.wait()
  else:leave(a)
  wait(lambda:ask(h)[4]==2,h,timeout=7)
  assert ask(h,'drive') and ask(late,'busy')
  back=peer();until(back,'busy')
  assert ask(h)[:2]==[3,2] and ask(h)[4]==2
  assert ask(h,'finish') and ask(h,'back')
  until(h,'mode');assert not ask(h,'car')
  start(late);start(back);until(h,'car')
  fourth=peer();until(fourth,'busy')
  grid(h,late,back)
  for p in (h,late,back):assert ask(p,'results') and ask(p,'back')
  wait(lambda:ask(h)[1]==4,h)
  start(h);start(late);start(back);start(fourth);until(h,'car')
  grid(h,late,back,fourth)
  leave(late)
  wait(lambda:ask(h)[4]!=0 and ask(back)[4]==ask(h)[4] and ask(fourth)[4]==ask(h)[4],h,back,fourth)
  assert ask(h,'finish')
  for p in (h,back,fourth):assert ask(p,'back')
  until(h,'mode');assert not ask(h,'car')
  start(back);start(fourth);until(h,'car')
  grid(h,back,fourth)
  assert ask(h)[6]==4 and {ask(p)[2] for p in (back,fourth)}=={1,2}
  print('OK','LAN','2 -> 4 -> 3 humans, bots',bots,'join in menu and race, disconnect, rejoin, compact, three gates',flush=True)
 finally:
  for p in workers:
   if p.poll() is None:p.terminate();p.wait()
sys.path.insert(0,str(src))
from languages import header
with tempfile.TemporaryDirectory() as work:
 header(Path(work))
 exe=Path(work)/'room.exe'
 sp.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',work,'testRoom100.c','-luser32','-lwinmm','-lgdi32','-luser32','-lws2_32','-o',exe],cwd=src,check=True)
 sp.run([exe],cwd=work,check=True)
 for expanded in [0,1]:
  print('expanded' if expanded else 'base',flush=True)
  run(2,6,False,expanded,"fault93")
  run(8,0,False,expanded,"chat")
  for pick in range(32,36):run(4,4,False,expanded,pick)
  run(2,1,False,expanded,'closefirst')
  run(4,1,False,expanded,'back89')
  run(2,1,False,expanded,'solo')
  run(2,6,False,expanded,'solo')
  run(4,1,False,expanded,'kick')
  run(8,0,False,expanded,'duel')
  run(2,0,False,expanded,'duel')
  run(4,4,False,expanded,'reserve')
  run(2,6,False,expanded,'drop')
  run(4,0,False,expanded)
  run(4,2,True,expanded)
  run(2,6,False,expanded)
