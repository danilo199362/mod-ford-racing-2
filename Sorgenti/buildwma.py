from pathlib import Path
import sys,subprocess,tempfile,shutil
root=Path(__file__).resolve().parent
def compile_wma(out):
 cmd=[sys.executable,'-m','ziglang','cc','-target','x86-windows-gnu','-O2','-mstackrealign','-s']
 libs=['-lole32','-lstrmiids','-luser32']
 with tempfile.TemporaryDirectory() as work:
  dll=Path(work)/'FR2WMA.asi'
  subprocess.run(cmd+['-shared','FR2WMA.c','-ladvapi32',*libs,'-o',dll],cwd=root,check=True)
  shutil.copyfile(dll,out)
 subprocess.run(cmd+['diagnosi.c','-municode',*libs,'-o',root.parent/'Diagnosi-WMA.exe'],cwd=root,check=True)
