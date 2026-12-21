"""Compile and run the Windows x86 loopback test without launching the game."""
from pathlib import Path
import random, subprocess, sys, tempfile
src=Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as work:
 lab=Path(work)
 sys.path.insert(0,str(src))
 from languages import header
 header(lab)
 exe=lab/'testColour214.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(lab),'testColour214.c','-luser32','-lwinmm','-lgdi32','-luser32','-lws2_32','-o',exe],cwd=src,check=True)
 for players,bots in [(2,0),(4,4),(8,0)]:
  port=random.randrange(31000,46000)
  procs=[]
  try:
   for i in range(players):
    procs.append(subprocess.Popen([exe,'1' if i==0 else '2',str(port),str(players),str(bots)],cwd=lab,stdout=subprocess.PIPE,stderr=subprocess.STDOUT))
   for pr in procs:print(pr.communicate(timeout=14)[0].decode().strip())
   if any(p.returncode for p in procs):raise RuntimeError('loopback failed')
  finally:
   for pr in procs:
    if pr.poll() is None:pr.terminate();pr.wait()
