Ford Racing 2 - DLL 26.02 pubblica

Bilanciamento bot

In Opzioni > Gioco, sopra Tenuta di strada, seleziona Bilanciamento bot.
Usa le frecce per scegliere Originale, Dinamico o Adattivo.
La modifica si salva subito e vale per tutti i piloti di questa copia.
In LAN decide l'host.

Originale disattiva la regolazione dinamica del ritmo e dei distacchi.
Le altre correzioni, comprese le frenate sui circuiti inversi, restano
attive. Dinamico mantiene il bilanciamento della 26.0 a Medio e Difficile.
La patch conserva la scelta precedente e usa Dinamico se manca la voce.

Adattivo regola i bot a Medio e Difficile su tutti i percorsi nelle
gare standard, a Eliminazione, in Duello, Inseguimento, Staffetta e Turbo.
In Turbo si regola solo la potenza ordinaria. Facile e Super difficile
rimangono invariate.

Ogni 0,4 secondi di guida il gioco valuta quanto terreno recuperi su ciascun
avversario. Se recuperi abbastanza, il bot torna gradualmente al ritmo
originale. Se il distacco aumenta o resta fermo, l'aiuto può arrivare
a quello di Dinamico. In Duello ed Eliminazione conta anche la strada
prima del traguardo. In Inseguimento conta il tempo rimasto. La regolazione
tiene conto anche del fuoristrada e dei salti.

Dietro di te il bot mantiene la protezione dai contatti entro 5 metri.
La correzione cala fino ad annullarsi a 30 metri. La patch non aggiunge
potenza oltre il valore originale. La stima riparte a ogni gara e non
viene salvata nel profilo.

Dinamico in fuoristrada e nei sorpassi

In fuoristrada a Medio e Difficile, quando insegui un bot, la patch
confronta il distacco ogni mezzo secondo. Se stai spingendo e recuperi
troppo poco, il bot riduce la spinta e rallenta gradualmente a terra.
La correzione inizia anche a pochi metri di distanza, cresce con il
vantaggio e pesa di più in Eliminazione. Il riferimento tiene conto del
tuo ritmo recente anche dopo brevi salti. Quando lo superi, torna la
regolazione precedente per chi ti segue. Il Turbo resta invariato.

Resta attiva la riduzione per i grandi distacchi, da 150 a 350 metri
(da 100 in Eliminazione fuoristrada). I bot in volo non vengono frenati.
Nelle gare di gruppo vengono seguiti anche i distacchi oltre mezzo giro.

A pieno gas, se un bot arriva da dietro, la differenza di velocità
consentita cala progressivamente. A 50 metri il riferimento è di 5,5 km/h
in più, a 20 metri di 2,5 km/h e a 5 metri di 1 km/h. In scia il margine
si riduce ulteriormente. Sono obiettivi graduali e l'inerzia può causare
scostamenti. Se freni, il bot può passare. Il Turbo resta indipendente.

Ritmo dei bot nella 26.02

Il nuovo bilanciamento entra in funzione a Medio e Difficile nelle gare
standard, a Eliminazione, in Duello e in Inseguimento. Vale anche per
Staffetta. In Turbo agisce sulla potenza ordinaria e lascia libera la spinta
del turbo. Le distanze iniziali e il numero di avversari restano invariati.

Dopo il sorpasso il bot può tornare gradualmente al 100% della potenza
nominale quando è almeno 5 metri dietro. La distanza è misurata lungo
il tracciato tra i punti di riferimento delle auto. Se il bot si avvicina
troppo in scia, riduce la spinta. Davanti al giocatore il margine di
recupero aumenta con il distacco. Il riferimento usa la velocità a pieno
gas, l'accelerazione e i tratti già percorsi con la stessa auto. Inerzia,
curve, frenate e cambi di marcia possono produrre differenze temporanee.
In LAN decide l'host. In presenza di più giocatori il bot si regola
sul pilota più vicino lungo il tracciato.

La scelta usa BalancedBots nella sezione [Patch] di FR2Mod/Config.ini
(0 Originale, 1 Dinamico, 2 Adattivo). Se la cartella è protetta, la preferenza
viene salvata per questa copia in %LOCALAPPDATA%\FR2Mod\Bots-*.ini.
Se entrambi i percorsi sono protetti, la barra di aiuto indica che
la scelta vale solo per la sessione corrente.
Per confrontare le prove usa la stessa pista, auto, difficoltà e verso.
Con l'espansione 3.1.97 e Telemetry=1, F9 segna un istante nel registro.

race/pace98.h contiene la logica. build.py compila ed esegue testPace98.c.

Patch 25.8

variety258.h e draft254.c gestiscono la scelta dei modelli dei bot.
La cronologia è locale alla sessione e separata per classe e per host.
Il modulo FR2Draft254.asi aggiorna in memoria solo il sorteggio di
roster in race/flow15.h per le due build note di FR2Race21.dll. Verifica
hash e istruzioni prima di attivarsi. Il modulo di rete sul disco resta
compatibile con l'installer dell'espansione 2.9.7.
verify254.py esegue il codice del modulo su griglie simulate, incluse
quelle dell'host con classi da uno a venti modelli.

Patch 25.7

In draft254.c position257 e la visualizzazione del distacco usano
lead256 per confrontare i due piloti attivi nel Duello libero.
La direzione segue la tangente interpolata della pista. Entro 6 cm
si conserva il lato precedente per la stessa coppia e lo stesso giro.
verify254.py verifica posizione e distacco, anche nei giri con rivali
riutilizzati. Rimangono invariati il traguardo e le altre modalità.

Patch 25.6

draft254.c gestisce il sorteggio, il colore dei modelli uguali a quello
del giocatore, i posti riutilizzati e il riepilogo di Duello. Il distacco
usa la tangente della pista durante i sorpassi ravvicinati. verify254.py
controlla risultati parziali, distacchi e assegnazioni nella griglia.

Patch 25.5

Il modulo FR2Draft254.asi mantiene il nome per gli aggiornamenti.
draft254.c gestisce sia VERSUS (Duello) sia CATCH (Inseguimento).
In Duello il conteggio dei giri viene calcolato al ridisegno del menu
e alla conferma. La gara usa il numero logico di rivali per il quadro
e il passaggio sul traguardo. Il limite fisico resta di sette rivali.
Il gioco seleziona i modelli in base alla voce Uguali o Diversi.
verify254.py verifica anche Duello, il riavvio e i limiti dei contatori.

Patch 25.4

draft254.c aggiunge plugins/FR2Draft254.asi. La DLL verifica la versione
del gioco e i punti di intervento. Le opzioni sono locali a CATCH.
Il limite di sette rivali fisici resta invariato. La sequenza arriva
a nove con la riattivazione di due vetture. Il risultato usa il totale
di gioco separato dai sei dettagli. Il passaggio sul traguardo usa il
contatore nativo, con scadenza alla fine del nono giro.
verify254.py prova il modulo compilato senza richiedere i giochi.
Per includere le istruzioni della copia del 2004 nella verifica, esegui
da questa cartella dopo la build

    python -B verify254.py ../DLL/plugins/FR2Draft254.asi "D:\Giochi\Ford Racing 2\fr2.exe"

Da questa cartella, Windows x64 con Python 3.12 e .NET Framework 4.8

    python -m pip install -r requirements.txt
    python -B build.py

La build crea nella cartella superiore l'installer e i componenti in DLL.
Non richiede fr2.exe. I menu finali sono generati sul PC di destinazione.
Il file Prepara-manuale.py accanto all'installer contiene il sorgente della
procedura manuale. Usa Python 3.12 e il compilatore C# di .NET Framework 4.8.

mod.c inizializza il plugin e verifica l'impronta del gioco. race contiene
il modulo di gara. Installer.cs gestisce installazione e rimozione.
MenuBuilder.cs genera i menu. edits.txt deriva dalla 20.1. race04.map
elenca i 56 riferimenti della base 2004. build.py evita le modifiche alle
intestazioni PE e calcola i riferimenti per il blocco di gara. Questi dati
valgono unicamente per la versione specificata. I sorgenti del gioco
originale non sono inclusi. Per la verifica SHA-256 usa Compila.ps1 -Verifica.

Dipendenza di terzi inclusa in formato binario in vendor/UAL.zip
Ultimate ASI Loader v10.1.3 x86 di ThirteenAG, licenza MIT in vendor/LICENSE.
Sorgenti del loader https://github.com/ThirteenAG/Ultimate-ASI-Loader/tree/v10.1.3
build.py verifica lo SHA-256 dell'archivio. Usare il loader incluso senza
scambiarlo con un altro componente audio. La build pubblica esclude il
codice di riproduzione delle registrazioni personalizzate.

Test da riga di comando su copia isolata
    Installa-FR2-DLL-25.8-Pubblica.exe --install "D:\Giochi\Ford Racing 2"
    Installa-FR2-DLL-25.8-Pubblica.exe --remove "D:\Giochi\Ford Racing 2"
Codice di uscita 0 in caso di successo, 1 per errore.

Patch 25.3

Il modulo aggiuntivo stock253.c mantiene invariati i moduli della 25.2.
Verifica la versione PC 2004 e la riga della classe STOCK. Abilita
BAY e FLORIDA nella maschera dei gruppi pista, da 0x60 a 0x6A. Il gruppo
predefinito TRACK e i requisiti di sblocco restano invariati. Il test
compilato con TEST253 verifica tutti e sei i gruppi e rifiuta una riga
non riconosciuta. Il modulo segue Enabled e StockRoads in [Patch].
La modifica riguarda le piste native, anche con l'espansione 2.9.7.

mod.c inizializza FR2Race21.dll e il modulo FR2Lan25.asi. La patch
mantiene l'unica implementazione del filtro in smooth25.h. visual151.py
prepara la proiezione comune, core251.py genera il layout di base.
L'interfaccia versionata in host251.h permette a FR2X82.dll di registrare
le estensioni tramite RegisterExpansion251. La patch valida la versione,
gestisce gli eventi, raccoglie le richieste e applica il layout in memoria.
I moduli ASI di base restano identici durante l'installazione della 2.9.7.
Per verificare le due versioni confronta gli SHA-256 prima e dopo.

Patch 24

L'installer accetta anche la DLL di gara della 23 della stessa edizione.
In race/tune.h le traiettorie inverse SPRING e SPRING2 sono identificate
dal numero di segmenti e dalle coordinate iniziali. La curva comune usa
una velocità obiettivo di 144 km/h a 1195 m. Solo SPRING2 ha una seconda
zona con obiettivo di 165 km/h a 1595 m. I test sintetici a 30, 60 e
120 Hz sono inclusi nella build. check212.py verifica anche queste zone
su un CSV locale di gare inverse. Il protocollo LAN resta invariato.

Specchietto LAN 22.8

Nel solo canale posteriore LAN, race/mirror222.h legge le coordinate
della cornice dalla telecamera locale prima della conversione in pixel.
La griglia, il campo visivo e la visuale principale restano invariati.
verify222.py verifica anche la posizione e la scala in pixel con i due
layout per due giocatori. Può leggere CAMERAS.DAT e CA_VPORT.DAT
dalla cartella del gioco. Il comando è nella sezione 22.2.

Multigiocatore 22.7

Solo l'host visualizza il conteggio. Sul client la schermata di attesa
e i titoli dei menu conservano i testi senza il conteggio.
race/counter226.h usa il titolo localizzato del menu per mostrare
tx.count e tx.capacity senza sostituire la descrizione della modalità.
Il dato proviene dalla stanza LAN. Non cambia il protocollo di rete.
loop100.py controlla le frecce e il contatore dell'host e verifica
che resti nascosto sul client anche a gara iniziata. verify226.py usa i metodi di testo del gioco
con un menu simulato per verificare aggiornamento e ripristino del titolo.
Controllare anche la resa visiva con una partita LAN fra due PC.

    python -B verify226.py "D:\Giochi\Ford Racing 2\fr2.exe"

testMenu224.c verifica le due scelte nelle sei lingue, Host e Client,
le schermate precedenti e l'IPv4 della rete privata. build.py lo esegue
prima di creare il pacchetto. Il modulo di gara usa solo UDP LAN.
Il caricatore condiviso con l'espansione 1.3 controlla ancora la presenza
di NET19.UI. Event(35) restituisce sempre zero, così viene usata solo
la schermata LAN10.UI con due pulsanti. Il vecchio comando 6 è inattivo.
Installer.cs riconosce le opzioni obsolete solo per ripulire i vecchi INI.

Prove sulla frenata nelle gare inverse

race/tune.h usa le distanze lungo la traiettoria inversa in metri XZ.
test212.c controlla i limiti e il rilascio del freno. Per ripetere
il controllo su un CSV locale di una gara inversa in singolo, da Sorgenti

    python -m ziglang cc -target x86-windows-gnu -O2 -mstackrealign test212.c -o test212.exe
    .\test212.exe
    python -B check212.py "D:\FR2" "D:\registrazione.csv" test212.exe

Ogni campione viene valutato indipendentemente. Il controllo individua
i tratti interessati, senza prevedere il nuovo percorso dei bot.

Test dei colori in rete dalla cartella Sorgenti

    python -B loop214.py

Il test avvia processi locali x86 con due giocatori, quattro e quattro bot,
poi otto giocatori. Simula lo stesso modello con indici colore distinti
e verifica il ripristino del colore concordato prima del disegno.

Audio 21.5

buildwma.py compila FR2WMA.c e diagnosi.c con music.h per x86.
build.py controlla l'inclusione di FR2WMA.asi nel pacchetto.
Da PowerShell nella cartella del pacchetto, per verificare il caricamento
delle tracce locali con il lettore alternativo

    $brani = (Get-ChildItem 'D:\Giochi\Ford Racing 2\SOUNDS\MUSIC\*.wma').FullName
    .\Diagnosi-WMA.exe --test $brani

Patch 22

race/room100.h distingue posti disponibili, connessioni e partecipanti
alla gara. race/round15.h ricostruisce la griglia solo tra le gare.
room22.py collega blocco input, disegno e collisioni al gioco.
Il vecchio codice 25 rimane per compatibilità con il caricatore.
Con la 0.99 adattata, events.c registra il catalogo con Event(195) e
usa la stessa FR2Race21.dll della patch. Gli indirizzi di rete dei client
restano associati alla sessione dell'host.
Per verificare entrambe le configurazioni dalla cartella Sorgenti

    python -B loop100.py
    python -B loop97.py
    python -B verify22.py "D:\Giochi\Ford Racing 2\fr2.exe"

Il primo test usa processi x86 e UDP locale, con e senza catalogo simulato.
L'ultimo emula i punti modificati nella versione PC 2004.

Patch 22.5

race/room100.h distingue posti prenotati, piloti ammessi e ospiti
in attesa. enoughDrivers225() richiede un ospite confermato in griglia
oltre all'host. La conferma iniziale, la selezione delle auto, le opzioni,
la pubblicazione della griglia e la rivincita usano questo requisito.
Il limite dei bot dipende dai posti umani impostati dall'host.
Una disconnessione dopo l'avvio lascia attiva la gara in corso.

loop100.py copre i menu nelle sei lingue, la partenza bloccata con il
solo host, i duelli con zero bot, la perdita dell'ultimo ospite e due
ingressi tardivi con quattro posti umani e quattro bot. Il test esegue
gli stessi casi con i dati simulati del gioco base e dell'espansione.

Patch 22.2

race/mirror222.h attiva la telecamera posteriore locale e la cornice
dello specchietto in rete con due posti locali interni. Con un posto il
gioco gestisce già lo specchietto. A fine gara si ripristinano i controlli
originali. L'eseguibile su disco resta invariato.

    python -B verify222.py "D:\Giochi\Ford Racing 2\fr2.exe"

testMirror222.c controlla attivazione, protezioni e ripristino in una
copia in memoria. Il test Python emula i percorsi x86 di HUD e telecamera
sulla versione 2004 con risorse grafiche simulate. Per controllare la
resa in pista, provare la visuale interna da host e client, passare
all'esterna e tornare all'interna. Verificare poi lo schermo diviso.
