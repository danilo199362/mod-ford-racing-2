# FR2 - Patch DLL 25.97 pubblica

**[Download v25.97](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v25.97)** · [Release notes](RELEASE_NOTES.md) · [Source code](Sorgenti) · [Guida italiana](LEGGIMI.txt) · [English guide](INSTALL_EN.txt) · [License](LICENSE.txt)

Install the packages in this order, with Ford Racing 2 (PC 2004) closed.

[Public Patch 25.97](https://github.com/danilo199362/mod-ford-racing-2/releases/tag/v25.97) → [Expansion 3.1.95](https://github.com/danilo199362/espansione-ford-racing-2/releases/tag/v3.1.95) → [Ford Challenge 0.8.32](https://github.com/danilo199362/ford-challenge-ford-racing-2/releases/tag/v0.8.32)

The public patch works on its own. Ford Challenge requires both the patch and the expansion. Choose the installer under **Assets** to play. The full ZIP includes the sources. Run `.\Compila.ps1 -Verifica` from the extracted folder in PowerShell. See the included build instructions for the required tools.

## Lingue dei testi in gioco

Il gioco usa la lingua già selezionata in Ford Racing 2. Sono disponibili
inglese (britannico e americano), tedesco, francese, italiano, spagnolo,
portoghese, ceco, polacco e russo. Le due varianti inglesi condividono
i testi aggiunti. I nomi propri dei modelli e dei circuiti importati restano
quelli del catalogo. Non cambiano voci, regole di gara e salvataggi.

Per il supporto completo installa, a gioco chiuso, la patch 25.97 della tua
edizione e l'espansione 3.1.95. Se usi Ford Challenge aggiorna poi alla
0.8.32. La patch base funziona anche da sola. Per ceco, polacco e russo
servono i file originali del gioco in LANGUAGE e la coppia fontdata e
fontbase in FONTS con estensione cz, po o ru. Se manca un file di questi
tre pacchetti viene usato l'inglese. Nessuna modifica al registro.

Correzione dell'avvio con Drift

Lo stato della gara e le posizioni del menu ora usano la memoria
riservata ai dati. Corretto il crash all'avvio della 3.1.6 e lo stesso
problema nella selezione LAN. Aggiorna entrambi i pacchetti prima di giocare.

Drift in LAN e a schermo suddiviso

A gioco chiuso installa prima la patch 25.97 della tua edizione e poi
l'espansione 3.1.95 nella stessa cartella. In LAN aggiorna tutti i PC.
L'host sceglie Drift dopo Staffetta, imposta giri e difficoltà. I bot
partecipano al punteggio. Il cronometro riparte a ogni giro. Se sfori,
perdi i punti del giro in corso e puoi proseguire. Vince chi totalizza
più punti. A parità prevale il tempo totale più basso, poi il numero
di giocatore più basso. I bot ancora in gara 30 secondi dopo l'ultimo
giocatore umano vengono classificati come ritirati.

In Collezione Ford scegli uno o due giri. Con due giri il punteggio
richiesto raddoppia e ogni giro va completato entro il proprio limite.
I record in singolo restano condivisi tra le due distanze.

[English installation guide for both packages](INSTALL_EN.txt) · [Play online with Tailscale (English)](TAILSCALE_EN.md) · [License](LICENSE.txt)

Edizione pubblica senza le clip personalizzate. Per installarla serve Ford Racing 2 PC 2004.

Aggiornamento diretto alla 25.97

Chiudi il gioco, apri il nuovo installer della stessa edizione e scegli
la cartella di fr2.exe. Premi Install / Update per aggiornare la patch, anche
dalla 25.3. Non serve disinstallare la patch precedente né usare il
vecchio installer. Le impostazioni e i salvataggi vengono conservati.

Chat nella lobby LAN della 25.94

Il testo inviato appare sotto il nome anche con il solo host in stanza.

Installa la 25.97 su tutti i PC. La lobby ritrasmette i messaggi in attesa
di conferma anche con gli aggiornamenti dell'elenco piloti. Le copie con
lo stesso identificativo vengono mostrate una sola volta. Dopo l'invio,
un secondo evento dello stesso Invio viene ignorato per 350 ms.

Premi T per scrivere fino a 120 caratteri, Invio per inviare ed Esc per
annullare. Pag Su e Pag Giu scorrono gli ultimi 32 messaggi. Il nome
dell'host appare in giallo. I messaggi sono visibili nella lobby a tutti
i piloti presenti e restano in memoria tra le gare fino alla disconnessione.
Aggiorna tutti i PC alla 25.97 per usare la chat.

Stock Car in LAN

La classe scelta dall'host è l'unica disponibile per gli altri piloti.
Le altre tre rimangono visibili ma oscurate. Ogni pilota può scegliere
il proprio colore. Aggiorna tutti i PC alla 25.97 prima della gara.

Lobby LAN

La chiusura della stanza usa la finestra originale di Ford Racing 2.
Il suono viene riprodotto una sola volta quando cambi scelta. OK
chiude la stanza e riporta al menu principale. Il gioco resta aperto.

Nella selezione della modalità di gara, l'host può premere Esc per
tornare alla lobby con i piloti collegati. In lobby, Esc apre la
conferma di chiusura. Annulla è già selezionato. Per chiudere la
stanza seleziona OK con la freccia sinistra e premi Invio. Per
restare nella stanza premi Esc oppure conferma Annulla.

Luci delle Stock Car dalla 25.88

Le Taurus delle classi A, B, C e D hanno fari anteriori e luci di
posizione legati alla luminosità della pista. Gli stop rossi e le luci
bianche di retromarcia funzionano anche di giorno e in Staffetta.
Per disattivare solo questi effetti imposta StockLights=0 nella sezione
[Patch] di FR2Mod\Config.ini. Il valore predefinito è 1.

Classifica LAN dalla 25.87

Aggiorna tutti i PC alla patch 25.97 prima della partita. L'host invia
la classifica durante la gara e conferma gli arrivi al traguardo.
In Staffetta il cambio di auto mantiene il posto del pilota in rete.
Il client usa il risultato dell'host anche nel ritorno alla stanza.
L'espansione 3.1.95 può restare installata.

Stanza LAN

Durante la ricerca dell'host, il client mostra di nuovo Verifica e
Aggiorna nel menu originale. Alla connessione si apre la lobby.
I controlli di compatibilità tra i PC restano invariati.
Quando l'host conferma l'auto, una tabella con lo
stile della lobby indica chi ha già scelto. L'host vede anche il modello.
La tabella è di sola lettura. Il giallo è quello del titolo originale.

Usa la 25.97 su tutti i PC. Potete giocare tutti senza espansione
oppure tutti con la stessa espansione. Usa l'installer della 3.1.95
per installare o rimuovere questa versione dell'espansione.

Riserva da 2 a 8 posti umani, incluso l'host. Ogni bot occupa uno
degli altri posti. Puoi partire da solo con almeno un bot, oppure con
un altro pilota senza bot. Eliminazione richiede almeno tre vetture.

Nella stanza, seleziona un ospite con le frecce e premi Canc due
volte entro 4,5 secondi per espellerlo. Solo l'host può farlo, prima
di Avanti o al ritorno dai risultati. L'host blocca il rientro per
30 secondi usando l'indirizzo LAN o l'identificativo della sessione.
Premi Invio per proseguire.

Quando l'host conferma l'auto, i nuovi arrivati devono aspettare la
gara successiva. Dopo la scelta vedi chi ha confermato l'auto. Durante
la scelta sul client puoi aprire e chiudere la lista con F8. La lista
è di sola lettura. Attendi che l'host completi le impostazioni.
In LAN premi Invio sui risultati per tornare alla stanza. Il gioco
salta Record, Replay e Riprova. Le altre modalità restano invariate.

Novità della 25.8

Nelle griglie con veicoli Diversi i bot pescano dalla classe disponibile
senza ripetere modelli finché restano alternative. La patch tiene conto
anche delle griglie precedenti nella sessione e cambia l'ordine dei bot.
Se i modelli sono pochi, le ripetizioni rimangono possibili.
In LAN l'host sorteggia la griglia quando conferma una nuova gara e la
comunica ai client.
Restano invariate le scelte dei piloti, le livree Stock Car, i veicoli
Uguali e i cambi della Staffetta. L'espansione 3.1.95 può restare installata.

Novità della 25.7

In Duello la posizione e il distacco in metri usano lo stesso confronto
con l'avversario attivo, anche all'ottavo e al nono giro. Nei testa a
testa la posizione resta stabile entro sei centimetri di parità.
L'ordine di arrivo resta quello del gioco.

Novità della 25.6

In Inseguimento e Duello, Diversi mescola i modelli disponibili nella
classe prima di riutilizzarli. Può uscire anche la tua auto se dispone
di una vernice diversa dalla tua. Le Stock Car mantengono le livree
del gioco. Con più di sette rivali il motore deve riutilizzare due
posti della griglia. La selezione privilegia i modelli meno usati ed
evita due avversari consecutivi identici quando possibile.

In Duello il riepilogo mostra i duelli vinti rispetto ai giri impostati,
anche oltre il sesto. Nei sorpassi ravvicinati il distacco tiene conto
della posizione dei due veicoli lungo la direzione del tracciato.

Duello nella Collezione Ford per giocatore singolo

Scegli da 2 a 9 avversari e imposta i veicoli su Uguali o Diversi.
Ogni avversario corrisponde a un giro. Se scegli 5 avversari, ad esempio,
la voce Giri mostra 5 e rimane bloccata. Per vincere devi precedere
il rivale di turno sul traguardo a ogni giro. Se passa prima lui, perdi.

Il gioco conta tutti i duelli e conserva i primi sei dettagli
individuali. Le sfide predefinite restano invariate.

Per tornare alle regole originali di Duello aggiungi DuelOptions=0
nella sezione [Patch] di FR2Mod/Config.ini a gioco chiuso. Se la voce
manca, la funzione è attiva. Inseguimento ha un'impostazione separata.

Inseguimento nella Collezione Ford per giocatore singolo

Scegli da 2 a 9 avversari e imposta i veicoli su Diversi o Uguali.
Il numero di giri è fisso a 9. Rimane il cronometro originale. Vinci
se elimini tutti gli avversari prendendo la loro scia prima della
scadenza del tempo e del limite di giri. La prova finisce appena
elimini l'ultimo avversario. Le sfide predefinite restano invariate.

Il gioco presenta un avversario alla volta. Il totale considera tutte
le catture. Il registro interno conserva i primi sei dettagli individuali.

Puoi mantenere l'espansione 3.1.95 installata. Per tornare
alle regole originali di Inseguimento aggiungi DraftOptions=0 nella
sezione [Patch] di FR2Mod/Config.ini. Il valore predefinito è 1.

Dalla 25.3 puoi scegliere le Stock Car sui sei circuiti stradali
originali di Bay e Florida e sui quattro ovali. Deserto e Giungla
restano esclusi. Le regole di sblocco e le altre classi restano invariate.
La selezione delle piste importate resta gestita dall'espansione.

Il file plugins/FR2Stock253.asi applica la regola in memoria. Per
ripristinare i soli ovali aggiungi StockRoads=0 in [Patch] nel file
FR2Mod/Config.ini a gioco chiuso. La voce assente equivale a 1.
In LAN usa le stesse versioni e impostazioni su tutti i PC.

L'installer pronto all'uso è `Installa-FR2-DLL-25.97-Pubblica.exe`. Per installazione, rimozione e aggiornamento leggi [LEGGIMI.txt](LEGGIMI.txt). Per la compilazione non servono i giochi. La procedura non installa nulla nelle loro cartelle e lascia intatto `fr2.exe`.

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
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Installa-FR2-DLL-25.97-Pubblica.exe', '.\dist\Installa-FR2-DLL-25.97-Pubblica.exe'
```

SHA-256 dell'installer di riferimento

```text
d91cfe8310591c8bd59886e1285c978e1516f69c2b48d10b48b2970bded8335f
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
