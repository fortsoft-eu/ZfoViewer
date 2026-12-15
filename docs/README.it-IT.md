# ZFO Viewer

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

ZFO Viewer legge i messaggi cechi ISDS e le ricevute di notificazione in un'interfaccia Win32 nativa.

## FILE E SCHEDE

Scegli File > Apri (Ctrl+O) o Apri cartella, rilascia i file ZFO nella finestra o sull'icona dell'applicazione
oppure passa i nomi dei file sulla riga di comando. Ogni messaggio ha la propria scheda. Ctrl+Tab e
Ctrl+Shift+Tab cambiano scheda. Ctrl+W o un clic con il pulsante centrale chiudono una scheda. File > Chiudi
tutto chiude ogni scheda. Il menu File ricorda otto file recenti. File > Salva una copia con nome salva lo ZFO
originale invariato, inclusi la busta e gli allegati, e mantiene aperta la scheda corrente sul file originale.
Alt+F4 esce dall'applicazione.

## LEGGERE I MESSAGGI

La visualizzazione del messaggio mostra tutti i metadati disponibili, inclusi i campi vuoti e le estensioni.
Fare clic sul nome di un allegato per aprirlo nell'applicazione associata oppure fare clic su Salva accanto ad
esso per salvarne una copia. Fare clic con il pulsante destro del mouse su testo, una scheda o sulla barra di
stato per il menu contestuale corrispondente.

Opzioni > Ingrandisci (Ctrl++), Riduci (Ctrl+-) e Dimensioni effettive (100%) (Ctrl+0) modificano lo zoom per
i messaggi e l'origine XML. Le scorciatoie supportano sia la tastiera principale che il tastierino numerico.
Ciascuna scheda mantiene il proprio zoom.

## ORIGINE ED ESPORTAZIONE XML

“Evidenziazione a colori” attiva o disattiva i colori della vista corrente. Le impostazioni del messaggio e
del codice XML sono indipendenti. Opzioni > Visualizza origine XML (Ctrl+U) apre l'XML formattato in una nuova
scheda. Questo comando è disabilitato in una scheda di origine. Ripetendo il comando si seleziona la scheda di
origine esistente. File > Esporta (Ctrl+E) offre ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF,
ODT, DOCX, HTML 4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT e DOCX non richiedono
Office. L'esportazione XML utilizza lo stesso rientro della vista di origine.

## TROVA

“Trova” (Ctrl+F) cerca nel messaggio attivo, XML, guida o licenza. F3 cerca la corrispondenza successiva,
Shift+F3 la precedente. Le opzioni regolano maiuscole, direzione, parole intere e limiti di riga. Le
espressioni regolari usano ECMAScript con corrispondenza multilinea; in questo modo le opzioni separate per
parole e limiti di riga sono disattivate. La cronologia ripristina anche le opzioni della ricerca scelta.

## STAMPA

“Imposta pagina” imposta margini e opzioni di stampa. “Stampa” (Ctrl+P) stampa il messaggio attivo, XML, guida
o testo della licenza.

## PREFERENZE

“Preferenze” (Ctrl+G) offre 36 lingue per l’interfaccia e la guida. Al primo avvio viene usata la lingua di
Windows, oppure l’inglese americano se non è disponibile; la scelta manuale viene memorizzata. I caratteri del
messaggio e del codice XML si scelgono separatamente. I pulsanti dei valori predefiniti ripristinano il
carattere di sistema per i messaggi e Consolas 9 pt per XML, senza cambiare interfaccia, guida o licenza.
Entrambe le evidenziazioni sono inizialmente attive; nei messaggi vengono colorati solo i titoli delle
sezioni. I limiti iniziali dei nomi sono 80 caratteri nelle schede e 40 nel titolo, con valori ammessi da 8 a
255. Chiusura con doppio clic, istanze multiple e scorrimento fluido sono inizialmente disattivati. Anche
“Ricorda gli ultimi file aperti” è disattivato. Se attivato, all’avvio successivo senza file come argomenti
ripristina i messaggi aperti all’uscita, ignorando i file mancanti. L’elenco dei file recenti non dipende da
questa opzione. «Cancella» lo svuota immediatamente. OK e “Applica” salvano le modifiche; “Annulla” scarta
quelle successive all’ultima applicazione.

## STRUMENTI

“Strumenti” > “Rinomina e rimuovi duplicati” apre lo strumento. Scegli una cartella e trasferisci le parti del
nome nell’elenco destro con le frecce o un doppio clic; le frecce su e giù cambiano l’ordine. Parti
disponibili: Data di notifica (YYYYMMDD); Data di notifica (YYYY-MM-DD); Ora di notifica (HHMM); Ora di
notifica (HH.MM); ID del messaggio; Ricevuto/inviato (R/I); ID della mia casella di dati; Oggetto (ASCII).
Selezione iniziale: Data di notifica (YYYY-MM-DD); ID del messaggio; Ricevuto/inviato; Oggetto (ASCII); l’ora
non è selezionata. Separatori: Spazio; Trattino; Trattino basso. L’anteprima mostra il nome.

I dati provengono dal codice XML, mai dal vecchio nome. La propria casella è quella del destinatario per i
messaggi ricevuti e del mittente per quelli inviati. Data e ora usano dmAcceptanceTime in CET/CEST, non il
deposito nella casella. Se mancano dati necessari, il file non viene rinominato. Prima l’oggetto viene
convertito in ASCII; poi viene troncato solo l’oggetto, senza puntini di sospensione, affinché il nome
completo con separatori, numero ed estensione rispetti la lunghezza dei nomi delle schede. Le collisioni
aggiungono [1], [2] e così via.

“Converti” elabora anche le sottocartelle e rinomina gradualmente i file ZFO sul posto. La barra di stato
mostra il percorso corrente e poi il risultato. Impostazioni e chiusura sono bloccate durante il lavoro; il
modulo rimane aperto alla fine. Selezione, ordine e separatore vengono memorizzati. La cartella si salva solo
se il testo cambia e la cartella esiste.

I duplicati devono avere gli stessi ID, direzione e contenuto completo, inclusi gli allegati. I più vecchi
verranno eliminati definitivamente; resterà la copia con la marca temporale di firma o di archivio più recente
nella busta CMS. Prima dell’eliminazione il contenuto completo viene confrontato di nuovo con i file bloccati.
Lo strumento non verifica firme e non decodifica allegati. Marche illeggibili impediscono l’eliminazione
automatica. File scomparsi, modificati o non bloccabili vengono saltati; un avviso compare dopo l’elaborazione
degli altri file.

## FIRME

Il visualizzatore verifica offline le firme crittografiche della busta CMS e dei token di marca temporale. Lo
strumento di rinomina confronta il contenuto e legge le marche temporali senza verificare le firme. Non
vengono verificati l’attendibilità dei certificati, la loro revoca, il legame della marca temporale con il
messaggio e la validità a lungo termine della firma.

## Compilazione

Apri ZfoViewer.slnx in Visual Studio 2026 o utilizza un prompt dei comandi per gli sviluppatori:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Il progetto è destinato a Windows Vista e versioni successive, utilizzando v145, Windows SDK 10.0, Unicode
Win32, C++20 e un runtime C++ collegato staticamente nella configurazione Release. Gli avvisi del compilatore
utilizzano il livello 4 (`/W4`) in entrambe le configurazioni. Windows XP non è supportato. Gli output della
build vanno alla radice della soluzione, sotto il nome della configurazione selezionata.

Il passaggio di preparazione delle risorse comprime la DLL WebP fornita. PackageRelease.ps1 si basa sul flusso
di lavoro di firma e creazione dei pacchetti esistente e funziona su un eseguibile Release già compilato. La
creazione dei pacchetti e la firma sono operazioni separate eseguite dall'utente; una build normale non crea
uno ZIP.

L'applicazione ha la licenza MIT. La libreria libwebp inclusa utilizza la propria licenza; vedere
[license.txt](../license.txt).
