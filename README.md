# FR2 - Patch DLL 25.3 pubblica

**[Download the latest public patch](https://github.com/danilo199362/mod-ford-racing-2/releases/latest)** · [All releases](https://github.com/danilo199362/mod-ford-racing-2/releases)

For a new installation, download the latest [public patch](https://github.com/danilo199362/mod-ford-racing-2/releases/latest) first. If you want the extra cars, tracks and modes, also download the latest [expansion](https://github.com/danilo199362/espansione-ford-racing-2/releases/latest). Use the same versions on every LAN PC.

**[Read the changelog and upgrade instructions](RELEASE_NOTES.md)**

**Upgrading an existing installation?** You need the installers for the versions already installed. Close the game and back up your saves and settings. Use the [old expansion installer](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v2.1) first and the [old patch installer](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v25.1) second to uninstall the previous pair. These links are for 2.1 and 25.1. For other versions, use their matching installers. Then install the new public patch first and the optional expansion second.

Each release includes an English installer under **Assets**. To rebuild that exact version, extract its **Source code (zip)** and run `.\Compila.ps1 -Verifica` from the extracted folder in PowerShell. See [the build requirements](INSTALL_EN.txt) and [reference checksums](Riferimento.sha256). For a modified build, use `-Sviluppo`.

[English installation guide for both packages](INSTALL_EN.txt) · [Play online with Tailscale (English)](TAILSCALE_EN.md) · [License](LICENSE.txt)

Edizione pubblica senza le clip personalizzate. Per installarla serve Ford Racing 2 PC 2004.

La 25.3 permette di scegliere le Stock Car sui sei circuiti stradali
originali di Bay e Florida e sui quattro ovali. Deserto e Giungla
restano esclusi. Le regole di sblocco e le altre classi restano invariate.
La selezione delle piste importate resta gestita dall'espansione.

Il file plugins/FR2Stock253.asi applica la regola in memoria. Per
ripristinare i soli ovali aggiungi StockRoads=0 in [Patch] nel file
FR2Mod/Config.ini a gioco chiuso. La voce assente equivale a 1.
In LAN usa le stesse versioni e impostazioni su tutti i PC.

L'installer pronto all'uso è `Installa-FR2-DLL-25.3-Pubblica.exe`. Per installazione, rimozione e aggiornamento leggi [LEGGIMI.txt](LEGGIMI.txt). Per la compilazione non servono i giochi. La procedura non installa nulla nelle loro cartelle e lascia intatto `fr2.exe`.

## Ricompilare e confrontare

Usa Windows x64, PowerShell 5.1 o successivo, .NET Framework 4.8 e Python 3.12 x64 con il launcher `py`. Estrai la cartella completa, apri PowerShell al suo interno ed esegui

```powershell
.\Compila.ps1 -Verifica
```

Al primo avvio lo script crea un ambiente Python in `%LOCALAPPDATA%\FR2-Build\DLL251-Python312`. Usa pip per installare le versioni elencate in `Sorgenti/requirements.txt`, incluso Zig. Occorre accesso a Internet per scaricare le dipendenze. Con un ambiente Python già preparato puoi saltare pip e lavorare offline

```powershell
.\Compila.ps1 -Python "C:\Percorso\python.exe" -Verifica
```

La procedura compila in una cartella temporanea usando `Sorgenti` e `Prepara-manuale.py`, esegue i test e confronta tutti i risultati con [Riferimento.sha256](Riferimento.sha256). Solo dopo la verifica scrive gli eseguibili e la cartella DLL in `dist`. I file già distribuiti restano intatti. Una verifica fallita può lasciare visibili i risultati di un'esecuzione precedente. Per provare modifiche locali usa `.\Compila.ps1 -Sviluppo`, che scrive in `dist-dev` e segnala le differenze.

Per confrontare gli installer anche manualmente

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Installa-FR2-DLL-25.3-Pubblica.exe', '.\dist\Installa-FR2-DLL-25.3-Pubblica.exe'
```

SHA-256 dell'installer di riferimento

```text
7debbc40ae83570b79c7cc36b840fd69a2a0dfd355f24a7f3b2a8d0307fa5fdc
```

## Riproducibilità

Ambiente di riferimento con Python 3.12.8 x64, Zig 0.17.1 e csc.exe 14.8.10001.0 di .NET Framework. Versioni diverse possono dare impronte diverse. Mantieni `.gitattributes` nel repository per conservare i byte originali anche nei file di testo.

Il compilatore genera ogni volta una data e un identificativo del modulo. Lo script release_meta.py azzera la data e calcola l'identificativo dai contenuti appena compilati. Le date dei file compressi sono fisse. La verifica confronta l'intero risultato con le impronte di questa revisione.

## Sorgenti e dati di partenza

- `Sorgenti/Installer.cs` contiene installazione e rimozione. I sorgenti C e Python generano i moduli della patch e lo strumento di diagnosi WMA.
- MenuBuilder.cs crea i tre menu dai modelli GAMEF.UI e ROPT.UI presenti in FR2 e verifica le impronte del risultato. edits.txt e race04.map descrivono gli interventi del plugin sul gioco in memoria.
- `Sorgenti/vendor/UAL.zip` è una dipendenza binaria verificata tramite SHA-256. Contiene [Ultimate ASI Loader v10.1.3](https://github.com/ThirteenAG/Ultimate-ASI-Loader/tree/v10.1.3). Licenza MIT in `Sorgenti/vendor/LICENSE`. La compilazione usa il loader incluso.

[Note tecniche e test](Sorgenti/README.txt) · [Impronte del pacchetto](SHA256.txt)

## Licenza del progetto

La [licenza](LICENSE.txt) permette di usare, modificare e ridistribuire il codice del progetto e le relative build. Conserva licenza e crediti. Se distribuisci una versione modificata, indica chiaramente che è una versione modificata non ufficiale sia nella pagina di distribuzione sia nel pacchetto e descrivi brevemente le modifiche.

Le autorizzazioni riguardano i contributi originali del progetto. I diritti sui giochi e sui materiali di terzi restano ai rispettivi titolari.
