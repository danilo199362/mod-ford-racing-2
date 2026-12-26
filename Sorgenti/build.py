from pathlib import Path as P
import re,struct,hashlib,sys,os,zipfile,tempfile,subprocess
root=P(__file__).resolve().parent
os.chdir(root)
sys.path.insert(0,str(root))
from languages import header
from core251 import builddata,check
def cc(src,out,*opts):
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-shared','-s','-I',str(out.parent),src,'-o',str(out),*opts],check=True)
with tempfile.TemporaryDirectory() as t:
 d=P(t)
 header(d);builddata(d)
 choice=d/'testBotMenu261.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(d),'testBotMenu261.c','-luser32','-o',choice],check=True)
 with tempfile.TemporaryDirectory() as work:
  subprocess.run([choice],check=True,cwd=work)
 pace=d/'testPace98.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','testPace98.c','-o',pace],check=True)
 subprocess.run([pace],check=True)
 check212=d/'test212.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','test212.c','-o',check212],check=True)
 subprocess.run([check212],check=True)
 rank=d/'rank87.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(d),'test87.c','-luser32','-lwinmm','-lgdi32','-lws2_32','-o',rank],check=True)
 subprocess.run([rank],check=True,cwd=d)
 drift=d/'drift95.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(d),'testDrift95.c','-luser32','-lwinmm','-lgdi32','-lws2_32','-o',drift],check=True)
 subprocess.run([drift],check=True,cwd=d)
 probe=d/'testMenu224.exe' 
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(d),'testMenu224.c','-luser32','-lwinmm','-lws2_32','-o',probe],check=True)
 subprocess.run([probe],check=True,cwd=d)
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(d),'testPanel82.c','-luser32','-lwinmm','-lws2_32','-o',d/'panel82.exe'],check=True)
 subprocess.run([d/'panel82.exe'],check=True)
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-I',str(d),'testChat94.c','-luser32','-lwinmm','-lws2_32','-o',d/'chat94.exe'],check=True)
 subprocess.run([d/'chat94.exe'],check=True,cwd=d)
 cc('race/race17.c',d/'FR2Race21.dll','-DFR2_PUBLIC','-lws2_32','-lwinmm')
 check(b'Voices10' not in (d/'FR2Race21.dll').read_bytes())
 cc('mod.c',d/'FR2Mod.dll','-ladvapi32')
 cc('lan25.c',d/'FR2Lan25.asi')
 cc('stock253.c',d/'FR2Stock253.asi','-ladvapi32')
 cc('draft254.c',d/'FR2Draft254.asi','-ladvapi32')
 from verify254 import verify as test_draft
 test_draft(d/'FR2Draft254.asi')
 from verify288 import verify as test_stock_lights
 test_stock_lights(d/'FR2Stock253.asi')
 roads=d/'test253.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-DTEST253','stock253.c','-o',roads],check=True)
 subprocess.run([roads],check=True)
 test=d/'test25.exe'
 subprocess.run([sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','test25.c','-o',test],check=True)
 subprocess.run([test],check=True)
 from buildwma import compile_wma
 compile_wma(d/'FR2WMA.asi')
 u=P('vendor/UAL.zip')
 check(hashlib.sha256(u.read_bytes()).hexdigest()=='5254d17c09fed3082879d63a4fd5e056fb9f597ace5de1eb6ce907e638b2eb67')
 with zipfile.ZipFile(d/'files.zip','w',8) as z:
  z.writestr('dsound.dll',zipfile.ZipFile(u).read('dinput8.dll'))
  z.write('vendor/LICENSE','FR2Mod/UAL-LICENSE.txt')
  z.write(d/'FR2Mod.dll','plugins/FR2Mod21.asi')
  z.write(d/'FR2Race21.dll','FR2Mod/FR2Race21.dll')
  z.write(d/'FR2Lan25.asi','plugins/FR2Lan25.asi')
  z.write(d/'FR2Stock253.asi','plugins/FR2Stock253.asi')
  z.write(d/'FR2Draft254.asi','plugins/FR2Draft254.asi')
  z.write(d/'FR2WMA.asi','plugins/FR2WMA.asi')
  z.write('Config.ini','FR2Mod/Config.ini')
 from release_meta import zip_dates
 zip_dates(d/'files.zip')
 with zipfile.ZipFile(d/'files.zip') as pkg:
  check(pkg.namelist().count('plugins/FR2WMA.asi')==1 and pkg.read('plugins/FR2WMA.asi')==(d/'FR2WMA.asi').read_bytes())
  check('WMAFallback=1' in P('Config.ini').read_text() and 'plugins/FR2WMA.asi' in (root.parent/'Prepara-manuale.py').read_text())
  for key in pkg.namelist():
   if key.startswith('UI/'):continue
   dst=root.parent/'DLL'/key
   dst.parent.mkdir(exist_ok=True,parents=True)
   dst.write_bytes(pkg.read(key))
 out=root.parent/'Installa-FR2-DLL-26.02-Pubblica.exe'
 subprocess.run([P(os.environ['WINDIR'])/'Microsoft.NET/Framework64/v4.0.30319/csc.exe','/nologo','/target:winexe','/optimize+','/platform:x64','/r:System.IO.Compression.dll','/resource:'+str(d/'files.zip')+',files','/out:'+str(out),'Installer.cs','MenuBuilder.cs'],check=True)
 from release_meta import finalize
 finalize(out)
 print(out,hashlib.sha256(out.read_bytes()).hexdigest())
