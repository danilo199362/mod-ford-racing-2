# FR2 - Patch DLL 25.1 pubblica

[English installation guide for both packages](INSTALL_EN.txt) · [Play online with Tailscale (English)](TAILSCALE_EN.md) · [License](LICENSE.txt)

Edizione pubblica senza le clip personalizzate. Per installarla serve Ford Racing 2 PC 2004.

L'installer è in inglese. La lingua del gioco, le DLL e la generazione locale dei dati restano invariate. Se hai già installato questa versione, puoi continuare a usarla. L'impronta dell'installer cambia rispetto al pacchetto precedente.

L'installer pronto all'uso è `Installa-FR2-DLL-25.1-Pubblica.exe`. Per installazione, rimozione e aggiornamento leggi [LEGGIMI.txt](LEGGIMI.txt). Per la compilazione non servono i giochi. La procedura non installa nulla nelle loro cartelle e lascia intatto `fr2.exe`.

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
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Installa-FR2-DLL-25.1-Pubblica.exe', '.\dist\Installa-FR2-DLL-25.1-Pubblica.exe'
```

SHA-256 dell'installer di riferimento

```text
f65a3a88d0a2ce97bca10a5f296dbc7fc9f9f1f2cce233e06134162f1b351ab0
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
