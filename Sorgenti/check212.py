"""Replay samples from one single-player F9 CSV against the x86 braking code.
Use the CSV from a reverse race. A sample is evaluated independently.
This checks where intervention occurs, not the resulting trajectory.
"""
from pathlib import Path
import csv,sys,subprocess
game,file,probe=map(Path,sys.argv[1:])
rows=list(csv.DictReader(file.open()))
intervals={'SPRING':[(1070,1220)],'SPRING2':[(1070,1220),(1470,1630)],'BAYC':[(218,451),(759,1021)],'DESB':[(548,642),(1655,1869),(2152,2350),(2399,2457)]}
payload=[]
samples=[]
for tr,n in [('SPRING',326),('SPRING2',260),('BAYC',208),('DESB',257)]:
 d=(game/f'DATA/ASCII/TRACKS/{tr}.DAT').read_text('latin1')
 lines=[l for l in d.split(':TRACK_TOOL_RACING_LINE_POINTS_START')[1].splitlines() if l.strip() and not l.startswith('//')]
 payload.append(str(n))
 for j in [0,*range(n-1,0,-1)]:
  x,y,z=lines[j*6].split()
  payload.append(x+' '+z)
 for r in rows:
  if r['track']!=tr or r['event']!='sample' or not r['slot'] or int(r['slot'])==0:continue
  payload.append(' '.join(r[k] for k in ('segment','x','z','vx','vy','vz'))+' 0.0083')
  samples.append(r)
 payload.append('-1')
result=subprocess.run([probe.resolve(),'--check'],input='\n'.join(payload)+'\n',text=True,capture_output=True,check=True)
dvs=list(map(float,result.stdout.split()))
assert len(dvs)==len(samples)
print('Samples:',len(dvs),'interventions:',sum(v>0 for v in dvs))
for tr in intervals:
 print(tr,'segments with additional braking:',sorted(set(int(r['segment']) for r,dv in zip(samples,dvs) if dv>0 and r['track']==tr)))
