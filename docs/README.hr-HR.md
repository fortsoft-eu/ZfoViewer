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

ZFO Viewer otvara poruke češkog sustava ISDS i potvrde o dostavi u formatu ZFO.

## DATOTEKE I KARTICE

Datoteke otvorite naredbom Datoteka > Otvori (Ctrl+O), naredbom Otvori mapu, prevlačenjem u prozor ili na
ikonu aplikacije ili navođenjem putanja u naredbenom retku. Svaka poruka ima zasebnu karticu. Ponovno
otvaranje iste datoteke bira već otvorenu karticu. Ctrl+Tab i Ctrl+Shift+Tab mijenjaju kartice; Ctrl+W i klik
srednjom tipkom miša zatvaraju karticu. Zatvori sve zatvara sve kartice. Izbornik Datoteka pamti osam
posljednjih datoteka. Spremi kopiju kao sprema izvorni ZFO bez promjena, uključujući omotnicu i privitke.
Trenutačna kartica ostaje povezana s izvornom datotekom.

## ČITANJE PORUKA

Prikazuju se XML metapodaci, uključujući prazna polja, atribute i proširenja. Datumi i vremena prate odabrani
jezik. Vrijeme je srednjoeuropsko, uz ljetno računanje vremena (CET/CEST). XML izvor i XML izvoz čuvaju
izvorne sekunde, dijelove sekunde i pomak vremenske zone. Kliknite naziv privitka da ga otvorite pridruženom
aplikacijom ili vezu Spremi da spremite kopiju. Kontekstni izbornik kartice omogućuje kopiranje naziva ili
pune putanje, prikaz datoteke u mapi i zatvaranje kartice. Statusna traka prikazuje trenutačnu putanju; njen
tekst može se kopirati iz kontekstnog izbornika.

U opcijama su dostupne naredbe Povećaj (Ctrl++), Smanji (Ctrl+-) i Stvarna veličina (100%) (Ctrl+0). Rade
glavna i numerička tipkovnica. Svaka kartica zadržava vlastito povećanje. Isticanje bojama uključuje ili
isključuje boje u trenutačnoj poruci ili XML izvoru. Te dvije postavke su neovisne. XML izvor (Ctrl+U) otvara
formatirani XML u zasebnoj kartici. Ponovljena naredba bira već otvorenu izvornu karticu; na samoj XML kartici
naredba nije dostupna.

## PRETRAGA, IZVOZ I ISPIS

Uređivanje > Pronađi (Ctrl+F) pretražuje trenutačnu poruku, XML, pomoć ili tekst licence. F3 pronalazi
sljedeće podudaranje, a Shift+F3 prethodno. Moguće je razlikovati velika i mala slova, tražiti unazad, samo
cijele riječi ili podudaranja na početku i kraju reda. Regularni izrazi koriste ECMAScript sintaksu s
višerednim podudaranjem. U tom režimu isključene su zasebne opcije za cijele riječi i granice redova. Izbor
ranije pretrage vraća i njene opcije. Povijest se sprema samo do izlaska.

Datoteka > Izvezi (Ctrl+E) nudi ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML
4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT i DOCX ne zahtijevaju instalirani Office.
Izvoz poštuje odabrane fontove i isticanje. XML izvoz koristi isto formatiranje kao XML prikaz. Postavljanje
stranice određuje margine i postavke ispisa. Ispiši (Ctrl+P) ispisuje trenutačni tekst, uključujući pomoć i
licencu. Windows 11 koristi suvremeni dijalog za ispis, a stariji sustavi klasični dijalog. Dugi redovi se
prelamaju i sadržaj se dijeli na stranice.

## POSTAVKE

Mogućnosti > Postavke (Ctrl+G) nude 36 jezika sučelja i pomoći. Prvo pokretanje prati jezik Windows sučelja;
ako nije podržan, koristi se američki engleski. Ručni izbor jezika se pamti. Fontovi poruke i XML izvora
biraju se odvojeno. Gumbi za zadane vrijednosti vraćaju sistemski font poruke i Consolas 9 pt za XML. Ne
mijenjaju font sučelja, pomoći ni licence. Oba isticanja bojama zadano su uključena.

Zadana dužina naziva kartice je 80, a naziva u naslovu prozora 40; raspon je 8–255. Dugi nazivi kartica i
naslova skraćuju se trotačkom u sredini, uz očuvani nastavak. Moguće je uključiti zatvaranje kartica
dvoklikom, više instanci i glatko pomicanje. Te tri opcije zadano su isključene. Kada radi jedna instanca,
sljedeća pokretanja prosljeđuju joj datoteke. Brisanje popisa posljednjih datoteka djeluje odmah, čak i ako se
postavke kasnije ponište.

Zapamti posljednje otvorene datoteke zadano je isključeno. Ako se uključi, pri izlasku se spremaju putanje
otvorenih poruka. Sljedeće pokretanje bez navedenih datoteka vraća te kartice; nedostajuće datoteke se
preskaču. Popis posljednjih datoteka vodi se neovisno od ove opcije. OK i Primijeni spremaju promjene;
Odustani odbacuje promjene od posljednje primjene.

## PREIMENOVANJE I UKLANJANJE DUPLIKATA

U izborniku alata otvorite Preimenuj i ukloni duplikate. Odaberite mapu i strelicama ili dvoklikom prebacite
potrebne dijelove naziva u desni popis. Strelice gore i dolje mijenjaju njihov redoslijed. Dostupni su datum
dostave YYYYMMDD ili YYYY-MM-DD, vrijeme HHMM ili HH.MM, ID poruke, oznaka primljene ili poslane poruke, ID
vašeg podatkovnog pretinca i predmet u ASCII obliku. Zadani izbor je datum sa spojnicama, ID, smjer i predmet;
vrijeme nije odabrano. Oznake smjera su P za primljenu i S za poslanu poruku. Dijelove mogu razdvajati razmak,
spojnica ili podvlaka. Pregled prikazuje konačni naziv.

Svi podaci dolaze iz XML-a, a ne iz starog naziva. Vaš pretinac je pretinac primatelja za primljene poruke,
odnosno pošiljatelja za poslane. Datum i vrijeme koriste dmAcceptanceTime, pretvoren u CET/CEST. Vrijeme
dostave u pretinac dmDeliveryTime ne zamjenjuje vrijeme dostave primatelju. Ako nedostaje podatak potreban za
odabrani dio naziva, datoteka se ne preimenuje. Prvo se cijeli predmet pretvara u ASCII. Zatim se samo predmet
skraćuje bez trotačke tako da puni naziv, uključujući razdjelnike, broj pri podudaranju i nastavak, stane u
dužinu naziva kartice iz postavki (zadano 80). Pri podudaranju naziva dodaju se [1], [2] i dalje ispred
nastavka. Postojeće datoteke se ne prepisuju.

Pretvori obrađuje ZFO datoteke u odabranoj mapi i svim podmapama. Datoteke se preimenuju postupno i ostaju u
svojim mapama. Statusna traka tijekom rada prikazuje trenutačnu putanju, a na kraju rezultat. Postavke i
zatvaranje obrasca onemogućeni su tijekom obrade; obrazac nakon toga ostaje otvoren. Odabrani dijelovi,
redoslijed i razdjelnik se pamte. Mapa se sprema samo ako je njen tekst promijenjen i mapa postoji.
Nepromijenjena spremljena putanja ostaje spremljena čak i ako je mapa u međuvremenu izbrisana.

Duplikati moraju imati isti ID, smjer i cjelokupan sadržaj poruke, uključujući privitke. Stariji duplikati bit
će trajno izbrisani; ostaje kopija s najnovijim vremenskim žigom potpisa ili arhive u omotnici. Prije brisanja
cijeli sadržaj se ponovno uspoređuje uz zaključane datoteke. Alat ne provjerava potpise i ne dekodira
privitke. Nečitljivi vremenski žigovi sprječavaju automatsko brisanje. Isti ID uz različit sadržaj ne znači
duplikat. Datoteke koje nestanu, promijene se ili se ne mogu zaključati preskaču se. Nakon obrade preostalih
datoteka prikazuje se upozorenje s pogreškama. Sadržaj zadržanih ZFO datoteka ostaje nepromijenjen.

## POTPISI I OGRANIČENJA

Preglednik provjerava kriptografske potpise omotnice i tokena vremenskih žigova bez mrežnog pristupa.
Pouzdanost certifikata, opoziv, vezivanje žiga za poruku i dugoročna valjanost potpisa ne provjeravaju se.
Alat za preimenovanje ne provjerava potpise. Vanjski privitci i stari Software602 obrasci nisu podržani.

## Prevođenje i licenca

Otvorite ZfoViewer.slnx u Visual Studio 2026 ili pokrenite u Developer Command Prompt:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Koriste se v145, Windows SDK 10.0, Unicode Win32 i C++20. Podržani su Windows Vista i noviji sustavi. Release
koristi statički povezano izvršno okruženje; izlaz je u mapi Release. Obična izgradnja ne stvara ZIP i ne
potpisuje aplikaciju. Aplikacija koristi MIT licencu; libwebp ima vlastitu licencu. Pogledajte
[license.txt](../license.txt).
