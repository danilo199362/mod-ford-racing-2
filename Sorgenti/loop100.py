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
  assert ask(h,'waiting') and not ask(h,'enter') and ask(h,'waiting')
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
   assert not ask(h,'track') and not ask(h,'mode')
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
  # A further client joins after the initial selection. No start until their choice.
  fourth=peer();wait(lambda:ask(h)[1]==4,h)
  assert not ask(h,'start')
  start(fourth)
  grid(h,late,back,fourth)
  leave(late)
  wait(lambda:ask(h)[4]!=0 and ask(back)[4]==ask(h)[4] and ask(fourth)[4]==ask(h)[4],h,back,fourth)
  assert ask(h,'finish')
  for p in (h,back,fourth):assert ask(p,'back')
  until(h,'mode');assert not ask(h,'car')
  start(back);start(fourth);until(h,'car')
  grid(h,back,fourth)
  assert ask(h)[6]==3 and {ask(p)[2] for p in (back,fourth)}=={1,2}
  print('OK','LAN','2 -> 4 -> 3 humans, bots',bots,'join in menu and race, disconnect, rejoin, compact, three gates',flush=True)
 finally:
  for p in workers:
   if p.poll() is None:p.terminate();p.wait()
sys.path.insert(0,str(src))
from languages import header
with tempfile.TemporaryDirectory() as work:
 header(Path(work))
 exe=Path(work)/'room.exe'
 sp.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',work,'testRoom100.c','-luser32','-lwinmm','-lws2_32','-o',exe],cwd=src,check=True)
 sp.run([exe],cwd=work,check=True)
 for expanded in [0,1]:
  print('expanded' if expanded else 'base',flush=True)
  run(8,0,False,expanded,'duel')
  run(2,0,False,expanded,'duel')
  run(4,4,False,expanded,'reserve')
  run(2,6,False,expanded,'drop')
  run(4,0,False,expanded)
  run(4,2,True,expanded)
  run(2,6,False,expanded)
