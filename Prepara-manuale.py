"""Prepara una cartella separata per la copia manuale. Nessuna scrittura nel gioco."""
import argparse
import hashlib
from pathlib import Path
import shutil
import struct
import tempfile

ROOT = Path(__file__).resolve().parent
CLEAN = "DE0E88A1BDA9DF8AEBD1EA1D27CE7BAE500645AEA9722E96B385324812E49768"

def build_menus(game):
    import os,subprocess
    csc=Path(os.environ['WINDIR'])/'Microsoft.NET/Framework64/v4.0.30319/csc.exe'
    with tempfile.TemporaryDirectory() as temp:
        exe=Path(temp)/'Menus.exe'
        subprocess.run([csc,'/nologo','/define:MENU_TOOL','/out:'+str(exe),ROOT/'Sorgenti/MenuBuilder.cs'],check=True)
        subprocess.run([exe,game,temp],check=True)
        return {p.stem:p.read_bytes() for p in Path(temp).glob('*.UI')}

def main():
    args = argparse.ArgumentParser(description=__doc__)
    args.add_argument("gioco", type=Path, help="Cartella originale PC 2004")
    args.add_argument("destinazione", type=Path, help="Nuova cartella esterna al gioco")
    opt = args.parse_args()
    game = opt.gioco.resolve(strict=True)
    dest = opt.destinazione.resolve()
    if dest.exists() or dest.is_relative_to(game) or dest.is_relative_to(ROOT / "DLL"):
        args.error("Scegli una nuova cartella fuori dal gioco e da DLL.")
    if hashlib.sha256((game / "fr2.exe").read_bytes()).hexdigest().upper() != CLEAN:
        args.error("Serve fr2.exe originale PC 2004.")
    menus = build_menus(game)
    paths = ["dsound.dll", "FR2Mod/Config.ini", "FR2Mod/FR2Race21.dll",
             "FR2Mod/UAL-LICENSE.txt", "plugins/FR2Mod21.asi", "plugins/FR2WMA.asi", "plugins/FR2Lan25.asi", "plugins/FR2Stock253.asi", "plugins/FR2Draft254.asi"]
    for key in ["plugins","scripts","update","modloader","FR2Mod","dsound.dll",
                "dsound.ini","global.ini","dinput8.dll","winmm.dll","version.dll",
                "Expansion.ini"] + ["UI/"+name+".UI" for name in menus]:
        if (game/key).exists() or any(game.glob("*.asi")):
            args.error("Rilevata una modifica preesistente. Usa una copia pulita.")
    with tempfile.TemporaryDirectory(dir=dest.parent) as tmp:
        stage = Path(tmp) / "FR2"
        for key in paths:
            (stage/key).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT/"DLL"/key, stage/key)
        (stage/"UI").mkdir()
        for name,data in menus.items():
            (stage/"UI"/(name+".UI")).write_bytes(data)
        stage.rename(dest)
    print("Copia il contenuto di questa cartella nel gioco:", dest)

if __name__ == "__main__":
    main()
