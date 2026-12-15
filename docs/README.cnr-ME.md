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

ZFO Viewer otvara poruke češkog sistema ISDS i potvrde o uručenju u formatu ZFO.

## DATOTEKE I KARTICE

Datoteke otvorite naredbom Datoteka > Otvori (Ctrl+O), naredbom Otvori fasciklu, prevlačenjem u prozor ili na
ikonu aplikacije ili navođenjem putanja u komandnoj liniji. Svaka poruka ima zasebnu karticu. Ponovno
otvaranje iste datoteke bira već otvorenu karticu. Ctrl+Tab i Ctrl+Shift+Tab mijenjaju kartice; Ctrl+W i klik
srednjom tipkom miša zatvaraju karticu. Zatvori sve zatvara sve kartice. Meni Datoteka pamti osam posljednjih
datoteka. Sačuvaj kopiju kao čuva izvorni ZFO bez promjena, uključujući omotnicu i priloge. Trenutna kartica
ostaje povezana s izvornom datotekom.

## ČITANJE PORUKA

Prikazuju se XML metapodaci, uključujući prazna polja, atribute i proširenja. Datumi i vremena prate odabrani
jezik. Vrijeme je srednjoevropsko, uz ljetno računanje vremena (CET/CEST). XML izvor i XML izvoz čuvaju
izvorne sekunde, djelove sekunde i pomak vremenske zone. Kliknite naziv priloga da ga otvorite pridruženom
aplikacijom ili vezu Sačuvaj da sačuvate kopiju. Kontekstni meni kartice omogućava kopiranje naziva ili pune
putanje, prikaz datoteke u fascikli i zatvaranje kartice. Statusna traka prikazuje trenutnu putanju; njen
tekst može se kopirati iz kontekstnog menija.

U opcijama su dostupne naredbe Uvećaj (Ctrl++), Umanji (Ctrl+-) i Stvarna veličina (100%) (Ctrl+0). Rade
glavna i numerička tastatura. Svaka kartica zadržava vlastito uvećanje. Isticanje bojama uključuje ili
isključuje boje u trenutnoj poruci ili XML izvoru. Ta dva podešavanja su nezavisna. XML izvor (Ctrl+U) otvara
formatirani XML u zasebnoj kartici. Ponovljena naredba bira već otvorenu izvornu karticu; na samoj XML kartici
naredba nije dostupna.

## PRETRAGA, IZVOZ I ŠTAMPANJE

Uređivanje > Pronađi (Ctrl+F) pretražuje trenutnu poruku, XML, pomoć ili tekst licence. F3 pronalazi sljedeće
podudaranje, a Shift+F3 prethodno. Moguće je razlikovati velika i mala slova, tražiti unazad, samo cijele
riječi ili podudaranja na početku i kraju reda. Regularni izrazi koriste ECMAScript sintaksu s višerednim
podudaranjem. U tom režimu isključene su zasebne opcije za cijele riječi i granice redova. Izbor ranije
pretrage vraća i njene opcije. Istorija se čuva samo do izlaska.

Datoteka > Izvezi (Ctrl+E) nudi ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML
4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT i DOCX ne zahtijevaju instalirani Office.
Izvoz poštuje odabrane fontove i isticanje. XML izvoz koristi isto formatiranje kao XML prikaz. Postavljanje
stranice određuje margine i podešavanja štampanja. Štampaj (Ctrl+P) štampa trenutni tekst, uključujući pomoć i
licencu. Windows 11 koristi savremeni dijalog za štampanje, a stariji sistemi klasični dijalog. Dugi redovi se
prelamaju i sadržaj se dijeli na stranice.

## PODEŠAVANJA

Opcije > Podešavanja (Ctrl+G) nude 36 jezika interfejsa i pomoći. Prvo pokretanje prati jezik Windows
interfejsa; ako nije podržan, koristi se američki engleski. Ručni izbor jezika se pamti. Fontovi poruke i XML
izvora biraju se odvojeno. Dugmad za podrazumijevane vrijednosti vraćaju sistemski font poruke i Consolas 9 pt
za XML. Ne mijenjaju font interfejsa, pomoći ni licence. Oba isticanja bojama podrazumijevano su uključena.

Podrazumijevana dužina naziva kartice je 80, a naziva u naslovu prozora 40; raspon je 8–255. Dugi nazivi
kartica i naslova skraćuju se trotačkom u sredini, uz očuvanu ekstenziju. Moguće je uključiti zatvaranje
kartica dvoklikom, više instanci i glatko pomjeranje. Te tri opcije podrazumijevano su isključene. Kada radi
jedna instanca, sljedeća pokretanja prosljeđuju joj datoteke. Brisanje spiska posljednjih datoteka djeluje
odmah, čak i ako se podešavanja kasnije otkažu.

Zapamti posljednje otvorene datoteke podrazumijevano je isključeno. Ako se uključi, pri izlasku se čuvaju
putanje otvorenih poruka. Sljedeće pokretanje bez navedenih datoteka vraća te kartice; nedostajuće datoteke se
preskaču. Spisak posljednjih datoteka vodi se nezavisno od ove opcije. OK i Primijeni čuvaju promjene; Otkaži
odbacuje promjene od posljednje primjene.

## PREIMENOVANJE I UKLANJANJE DUPLIKATA

U meniju alata otvorite Preimenuj i ukloni duplikate. Odaberite fasciklu i strelicama ili dvoklikom prebacite
potrebne djelove naziva u desni spisak. Strelice gore i dolje mijenjaju njihov redoslijed. Dostupni su datum
uručenja YYYYMMDD ili YYYY-MM-DD, vrijeme HHMM ili HH.MM, ID poruke, oznaka primljene ili poslate poruke, ID
vašeg sandučeta za podatke i predmet u ASCII obliku. Podrazumijevani izbor je datum s crticama, ID, smjer i
predmet; vrijeme nije odabrano. Oznake smjera su P za primljenu i O za poslatu poruku. Dijelove mogu
razdvajati razmak, crtica ili donja crta. Pregled prikazuje konačni naziv.

Svi podaci dolaze iz XML-a, a ne iz starog naziva. Vaše sanduče je sanduče primaoca za primljene poruke,
odnosno pošiljaoca za poslate. Datum i vrijeme koriste dmAcceptanceTime, pretvoren u CET/CEST. Vrijeme dostave
u sanduče dmDeliveryTime ne zamjenjuje vrijeme uručenja. Ako nedostaje podatak potreban za odabrani dio
naziva, datoteka se ne preimenuje. Prvo se cijeli predmet pretvara u ASCII. Zatim se samo predmet skraćuje bez
trotačke tako da puni naziv, uključujući razdjelnike, broj pri podudaranju i ekstenziju, stane u dužinu naziva
kartice iz podešavanja (podrazumijevano 80). Pri podudaranju naziva dodaju se [1], [2] i dalje ispred
ekstenzije. Postojeće datoteke se ne prepisuju.

Pretvori obrađuje ZFO datoteke u odabranoj fascikli i svim podfasciklama. Datoteke se preimenuju postupno i
ostaju u svojim fasciklama. Statusna traka tokom rada prikazuje trenutnu putanju, a na kraju rezultat.
Podešavanja i zatvaranje obrasca onemogućeni su tokom obrade; obrazac nakon toga ostaje otvoren. Odabrani
djelovi, redoslijed i razdjelnik se pamte. Fascikla se čuva samo ako je njen tekst promijenjen i fascikla
postoji. Nepromijenjena sačuvana putanja ostaje sačuvana čak i ako je fascikla u međuvremenu izbrisana.

Duplikati moraju imati isti ID, smjer i cjelokupan sadržaj poruke, uključujući priloge. Stariji duplikati bit
će trajno izbrisani; ostaje kopija s najnovijim vremenskim žigom potpisa ili arhive u omotnici. Prije brisanja
cijeli sadržaj se ponovo poredi uz zaključane datoteke. Alat ne provjerava potpise i ne dekodira priloge.
Nečitljivi vremenski žigovi sprečavaju automatsko brisanje. Isti ID uz različit sadržaj ne znači duplikat.
Datoteke koje nestanu, promijene se ili se ne mogu zaključati preskaču se. Nakon obrade preostalih datoteka
prikazuje se upozorenje s greškama. Sadržaj zadržanih ZFO datoteka ostaje nepromijenjen.

## POTPISI I OGRANIČENJA

Preglednik provjerava kriptografske potpise omotnice i tokena vremenskih žigova bez mrežnog pristupa.
Pouzdanost certifikata, opoziv, vezivanje žiga za poruku i dugoročna valjanost potpisa ne provjeravaju se.
Alat za preimenovanje ne provjerava potpise. Spoljni prilozi i stari Software602 obrasci nijesu podržani.

## Izgradnja i licenca

Otvorite ZfoViewer.slnx u Visual Studio 2026 ili pokrenite u Developer Command Prompt:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Koriste se v145, Windows SDK 10.0, Unicode Win32 i C++20. Podržani su Windows Vista i noviji sistemi. Release
koristi statički povezano izvršno okruženje; izlaz je u fascikli Release. Obična izgradnja ne pravi ZIP i ne
potpisuje aplikaciju. Aplikacija koristi MIT licencu; libwebp ima vlastitu licencu. Pogledajte
[license.txt](../license.txt).
