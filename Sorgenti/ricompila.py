"""Build in a fresh directory, without copying any distributed executable."""
import hashlib
import importlib.metadata
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
def main():
    if len(sys.argv)!=2 or sys.argv[1] not in ('release','dev'):
        raise SystemExit('Usa Compila.ps1')
    strict = sys.argv[1]=='release'
    if not __debug__ or sys.version_info[:2]!=(3,12) or sys.maxsize < 2**32:
        raise SystemExit('Serve Python 3.12 x64 con i controlli abilitati.')
    for line in (root/'Sorgenti/requirements.txt').read_text().splitlines():
        if line.strip():
            key,version = line.strip().split('==')
            if importlib.metadata.version(key)!=version:
                raise SystemExit('Dipendenza richiesta: '+line)
    dest = root/('dist' if strict else 'dist-dev')
    env = dict(os.environ, PYTHONHASHSEED='0')
    for key in ('FR2_PATCH251_SRC','PYTHONOPTIMIZE','PYTHONPATH','PYTHONHOME'):
        env.pop(key,None)
    with tempfile.TemporaryDirectory(prefix='FR2-build-') as tmp:
        stage = Path(tmp)
        shutil.copytree(root/'Sorgenti', stage/'Sorgenti',
                        ignore=shutil.ignore_patterns('__pycache__','*.pyc','*.log','.git'))
        shutil.copyfile(root/'Prepara-manuale.py',stage/'Prepara-manuale.py')
        subprocess.run([sys.executable,'-B',stage/'Sorgenti/build.py'],cwd=stage,env=env,check=True)
        files = [*stage.glob('*.exe'),*(p for p in (stage/'DLL').rglob('*') if p.is_file())]
        actual = {f.relative_to(stage).as_posix():hashlib.sha256(f.read_bytes()).hexdigest() for f in sorted(files)}
        expected = {}
        for line in (root/'Riferimento.sha256').read_text(encoding='utf-8').splitlines():
            digest, name = line.split('  ',1)
            expected[name] = digest
        if not actual or not any(name.startswith('Installa-') for name in actual):
            raise SystemExit('Installer assente.')
        if actual!=expected:
            for name in sorted(actual.keys()|expected.keys()):
                if actual.get(name)!=expected.get(name):
                    print(name, 'atteso',expected.get(name),'ottenuto',actual.get(name))
            if strict:
                raise SystemExit('Verifica SHA-256 fallita. Per una build modificata usa -Sviluppo.')
        if dest.is_symlink() or dest.is_junction() or dest.resolve().parent!=root:
            raise SystemExit('Destinazione non valida.')
        if dest.exists():
            for old in dest.rglob('*'):
                if old.is_symlink() or old.is_junction() or (old.is_file() and old.name!='SHA256.txt' and old.relative_to(dest).as_posix() not in actual):
                    raise SystemExit('Controlla il file estraneo in '+str(old))
        for name in actual:
            target = dest/name
            target.parent.mkdir(exist_ok=True,parents=True)
            shutil.copyfile(stage/name,target)
            if hashlib.sha256(target.read_bytes()).hexdigest()!=actual[name]:
                raise SystemExit('Copia non riuscita: '+name)
        (dest/'SHA256.txt').write_text(''.join(f'{v}  {k}\n' for k,v in actual.items()),encoding='utf-8',newline='\n')
        print('SHA-256 identici alla release' if actual==expected else 'Build di sviluppo diversa dalla release',len(files),'file in',dest)
if __name__=='__main__':
    main()

