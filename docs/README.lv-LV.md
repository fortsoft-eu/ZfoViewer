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

ZFO Viewer nolasa čehu ISDS ziņojumus un izsniegšanas apliecinājumus vietējā Win32 saskarnē.

## FAILI UN CILNES

Izvēlieties Fails > Atvērt (Ctrl+O) vai Atvērt mapi, nometiet ZFO failus logā vai uz lietojumprogrammas ikonas
vai nosūtiet failu nosaukumus komandrindā. Katram ziņojumam ir sava cilne. Ctrl+Tab un Ctrl+Shift+Tab pārslēdz
cilnes. Ctrl+W vai ar vidējo klikšķi tiek aizvērta cilne. Fails > Aizvērt visu aizver visas cilnes. Izvēlne
Fails atceras astoņus nesenos failus. Fails > Saglabāt kopiju kā saglabā oriģinālo ZFO nemainītu, tostarp tā
aploksni un pielikumus, un saglabā oriģinālā faila pašreizējo cilni atvērtu. Alt+F4 aizver lietojumprogrammu.

## ZIŅU LASĪŠANA

Ziņojuma skatā tiek parādīti visi pieejamie metadati, tostarp tukši lauki un paplašinājumi. Noklikšķiniet uz
pielikuma nosaukuma, lai to atvērtu ar to saistītajā lietojumprogrammā, vai noklikšķiniet uz Saglabāt blakus,
lai saglabātu kopiju. Lai atvērtu atbilstošo kontekstizvēlni, ar peles labo pogu noklikšķiniet uz teksta,
cilnes vai statusa joslas.

Opcijas > Pietuvināt (Ctrl++), Tālināt (Ctrl+-) un Faktiskais izmērs (100%) (Ctrl+0) maina ziņojumu un XML
avota tālummaiņu. Īsceļi atbalsta gan galveno tastatūru, gan ciparu tastatūru. Katrai cilnei ir sava
tālummaiņa.

## XML AVOTS UN EKSPORTS

“Iekrāsošana” ieslēdz vai izslēdz aktīvā skata krāsas. Ziņojuma un XML iestatījumi ir neatkarīgi. Opcijas >
Skatīt XML avotu (Ctrl+U) jaunā cilnē atver formatētu XML. Šī komanda ir atspējota avota cilnē. Atkārtojot
komandu, tiek atlasīta esošā avota cilne. Fails > Eksportēt (Ctrl+E) piedāvā ANSI, UTF-8, UTF-8 BOM, UTF-16 BE
BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT un
DOCX nav nepieciešams Office. XML eksportam tiek izmantota tāda pati atkāpe kā avota skatam.

## ATRAST

“Atrast” (Ctrl+F) meklē aktīvajā ziņojumā, XML, palīdzībā vai licencē. F3 atrod nākamo atbilstību, Shift+F3
iepriekšējo. Opcijas nosaka burtu reģistru, virzienu, veselus vārdus un rindu robežas. Regulārās izteiksmes
izmanto ECMAScript ar vairākrindu atbilstību; atsevišķās vārdu un rindu robežu opcijas tad ir izslēgtas.
Vēstures ieraksta izvēle atjauno arī meklēšanas opcijas.

## DRUKĀT

“Lappuses iestatīšana” nosaka piemales un drukāšanas iestatījumus. “Drukāt” (Ctrl+P) drukā aktīvo ziņojumu,
XML, palīdzību vai licences tekstu.

## IESTATĪJUMI

“Iestatījumi” (Ctrl+G) piedāvā 36 saskarnes un palīdzības valodas. Pirmajā palaišanā izmanto Windows displeja
valodu vai ASV angļu valodu, ja tā netiek atbalstīta; manuālo izvēli saglabā. Ziņojuma un XML fontus izvēlas
atsevišķi. Noklusējuma pogas atjauno sistēmas ziņojumu fontu un Consolas 9 pt XML avotam, nemainot saskarnes,
palīdzības vai licences fontus. Abi iekrāsošanas veidi sākumā ir ieslēgti; ziņojumā iekrāso tikai sadaļu
virsrakstus. Noklusējuma nosaukumu garumi ir 80 rakstzīmes cilnēs un 40 loga virsrakstā; atļauts 8–255.
Aizvēršana ar dubultklikšķi, vairāki eksemplāri un vienmērīga ritināšana sākumā ir izslēgta. Arī “Atcerieties
pēdējos atvērtos failus” ir izslēgta. Ieslēdzot, nākamā palaišana bez failu argumentiem atjauno izejot
atvērtos ziņojumus; trūkstošos failus izlaiž. Nesen lietoto failu saraksts nav atkarīgs no šīs opcijas. Poga
«Notīrīt» uzreiz notīra sarakstu. “Labi” un “Lietot” saglabā izmaiņas; “Atcelt” atceļ izmaiņas kopš pēdējās
lietošanas.

## RĪKI

“Rīki” > “Pārdēvēt un noņemt dublikātus” atver rīku. Izvēlieties mapi un ar bultām vai dubultklikšķi
pārvietojiet nosaukuma daļas uz labo sarakstu; uz augšu un leju maina secību. Daļas: Izsniegšanas datums
(YYYYMMDD); Izsniegšanas datums (YYYY-MM-DD); Izsniegšanas laiks (HHMM); Izsniegšanas laiks (HH.MM); Ziņojuma
ID; Saņemts / nosūtīts (S/N); Manas datu kastītes ID; Temats (ASCII). Sākotnējā izvēle: Izsniegšanas datums
(YYYY-MM-DD); Ziņojuma ID; Saņemts / nosūtīts; Temats (ASCII); laiks nav izvēlēts. Atdalītāji: Atstarpe;
Defise; Pasvītra. Paraugs rāda nosaukumu.

Dati nāk no XML, nevis vecā nosaukuma. Sava datu kastīte saņemtos ziņojumos ir saņēmēja, bet nosūtītos —
sūtītāja kastīte. Datums un laiks izmanto dmAcceptanceTime CET/CEST laikā, nevis saņemšanu kastītē. Ja trūkst
vajadzīgo datu, failu nepārdēvē. Vispirms tēmu pārveido ASCII formā; tad saīsina tikai tēmu bez daudzpunktes,
lai pilns nosaukums ar atdalītājiem, numuru un paplašinājumu ietilptu cilnes nosaukuma garuma robežā.
Sakritībām pievieno [1], [2] utt.

“Konvertēt” apstrādā arī apakšmapes un pakāpeniski pārdēvē ZFO to sākotnējā vietā. Statusa josla rāda
pašreizējo ceļu, pēc tam rezultātu. Darba laikā iestatījumi un aizvēršana ir bloķēti; veidlapa pēc tam paliek
atvērta. Izvēle, secība un atdalītājs tiek saglabāti. Mapi saglabā tikai pēc teksta maiņas un ja tā pastāv.

Dublikātiem jāsakrīt ID, virzienam un visam saturam ar pielikumiem. Vecākie tiks neatgriezeniski dzēsti;
paliks kopija ar jaunāko paraksta vai arhīva laikspiedolu CMS aploksnē. Pirms dzēšanas visu saturu vēlreiz
salīdzina ar bloķētiem failiem. Rīks nepārbauda parakstus un nedekodē pielikumus. Nelasāmi laikspiedoli liedz
automātisku dzēšanu. Pazudušus, mainītus vai nebloķējamus failus izlaiž; brīdinājumu parāda pēc pārējo
apstrādes.

## PARAKSTI

Programma bezsaistē pārbauda CMS aploksnes un laikspiedolu marķieru kriptogrāfiskos parakstus. Pārdēvēšanas
rīks salīdzina saturu un nolasa laikspiedolus, nepārbaudot parakstus. Sertifikātu uzticamība, atsaukšana,
laikspiedola saistība ar ziņojumu un paraksta ilgtermiņa derīgums netiek pārbaudīti.

## Kompilēšana

Atveriet ZfoViewer.slnx programmā Visual Studio 2026 vai izmantojiet izstrādātāja komandu uzvedni:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projekts paredzēts Windows Vista un jaunākām versijām, izmantojot v145, Windows SDK 10.0, Unicode Win32, C++20
un statiski saistītu C++ izpildlaika bibliotēku Release konfigurācijā. Kompilatora brīdinājumi izmanto 4.
līmeni (`/W4`) abās konfigurācijās. Windows XP netiek atbalstīts. Kompilēšanas rezultāti tiek saglabāti
risinājuma saknes mapē izvēlētās konfigurācijas apakšmapē.

Resursu sagatavošanas darbība iesaiņo piegādāto WebP DLL. PackageRelease.ps1 ir balstīta uz esošo
parakstīšanas un iepakošanas darbplūsmu, un tā darbojas ar jau kompilētu Release izpildāmo failu. Iepakošana
un parakstīšana ir atsevišķas lietotāja darbības; parasta kompilēšana ZIP neveido.

Lietojumprogramma ir MIT licencēta. Komplektā iekļautais libwebp izmanto savu licenci; skatiet
[license.txt](../license.txt).
