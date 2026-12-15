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

ZFO Viewer läser tjeckiska ISDS-meddelanden och delgivningskvitton med ett Win32-gränssnitt.

## FILER OCH FLIKAR

Välj Arkiv > Öppna (Ctrl+O) eller Öppna mapp, släpp ZFO-filer i fönstret eller på programikonen, eller skicka
filnamn på kommandoraden. Varje meddelande har sin egen flik. Ctrl+Tab och Ctrl+Shift+Tab byter flik. Ctrl+W
eller ett mittklick stänger en flik. Arkiv > Stäng alla stänger varje flik. Menyn Arkiv kommer ihåg åtta
senaste filer. Arkiv > Spara en kopia som sparar den ursprungliga ZFO oförändrad, inklusive dess kuvert och
bilagor, och håller den aktuella fliken öppen på originalfilen. Alt+F4 avslutar applikationen.

## LÄSA MEDDELANDEN

Meddelandevyn visar all tillgänglig metadata, inklusive tomma fält och tillägg. Klicka på namnet på en bilaga
för att öppna den i dess associerade program, eller klicka på Spara bredvid den för att spara en kopia.
Högerklicka på text, en flik eller statusfältet för motsvarande snabbmeny.

Alternativ > Zooma in (Ctrl++), Zooma ut (Ctrl+-) och Faktisk storlek (100 %) (Ctrl+0) ändrar zoomningen för
meddelanden och XML-källa. Genvägar stöder både huvudtangentbordet och det numeriska tangentbordet. Varje flik
behåller sin egen zoom.

## XML-KÄLLA OCH EXPORT

“Färgmarkering” slår på eller av färgerna i den aktiva vyn. Inställningarna för meddelanden och XML är
oberoende. Alternativ > Visa XML-källa (Ctrl+U) öppnar formaterad XML på en ny flik. Detta kommando är
inaktiverat på en källflik. Upprepa kommandot väljer den befintliga källfliken. Arkiv > Exportera (Ctrl+E)
erbjuder ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML 1.1,
XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT och DOCX kräver inte Office. XML-export använder samma indrag som
källvyn.

## SÖK

“Sök” (Ctrl+F) söker i aktivt meddelande, XML, hjälp eller licens. F3 hittar nästa träff, Shift+F3 föregående.
Alternativen styr skiftläge, riktning, hela ord och radgränser. Reguljära uttryck använder ECMAScript med
flerradsmatchning; separata ord- och radgränsalternativ är då avaktiverade. Ett val ur historiken återställer
även sökalternativen.

## SKRIV UT

“Utskriftsformat” anger marginaler och utskriftsinställningar. “Skriv ut” (Ctrl+P) skriver ut aktivt
meddelande, XML, hjälp eller licenstext.

## PREFERENSER

“Preferenser” (Ctrl+G) erbjuder 36 språk för gränssnitt och hjälp. Vid första starten används Windows
visningsspråk eller amerikansk engelska om språket inte stöds; manuella val sparas. Teckensnitten för
meddelanden och XML väljs separat. Standardknapparna återställer systemets meddelandeteckensnitt och Consolas
9 pt för XML utan att ändra gränssnitt, hjälp eller licens. Båda färgmarkeringarna är på från början; i
meddelanden färgas bara avsnittsrubrikerna. Standardlängderna för namn är 80 tecken i flikar och 40 i titeln;
tillåtet intervall är 8–255. Stängning med dubbelklick, flera instanser och mjuk rullning är av från början.
“Kom ihåg senast öppnade filer” är också av. Om det aktiveras återställs meddelandena som var öppna vid
avslutning nästa gång programmet startas utan filargument; saknade filer hoppas över. Listan med senaste filer
är oberoende av detta val. Knappen «Rensa» tömmer listan direkt. OK och “Verkställ” sparar ändringar; “Avbryt”
förkastar ändringar sedan senaste tillämpningen.

## VERKTYG

“Verktyg” > “Byt namn och ta bort dubbletter” öppnar verktyget. Välj en mapp och flytta namndelar till höger
lista med pilarna eller dubbelklick; upp och ned ändrar ordningen. Delar: Delgivningsdatum (YYYYMMDD);
Delgivningsdatum (YYYY-MM-DD); Delgivningstidpunkt (HHMM); Delgivningstidpunkt (HH.MM); Meddelande-ID;
Mottaget / skickat (M/S); ID för min databox; Ämne (ASCII). Standardval: Delgivningsdatum (YYYY-MM-DD);
Meddelande-ID; Mottaget / skickat; Ämne (ASCII); klockslaget är inte valt. Avgränsare: Blanksteg; Bindestreck;
Understreck. Exemplet visar namnet.

Alla uppgifter hämtas ur XML, aldrig ur det gamla namnet. Den egna databoxen är mottagarens för mottagna
meddelanden och avsändarens för skickade. Datum och tid använder dmAcceptanceTime i CET/CEST, inte ankomsten
till boxen. Saknade nödvändiga uppgifter hindrar namnbyte. Först omvandlas ämnet till ASCII; sedan kortas bara
ämnet utan uteslutningstecken så att hela namnet med avgränsare, nummer och filändelse ryms inom fliknamnets
längdgräns. Namnkonflikter får [1], [2] osv.

“Konvertera” behandlar även undermappar och byter namn på ZFO-filer löpande där de ligger. Statusfältet visar
aktuell sökväg och sedan resultatet. Inställningar och stängning är låsta under arbetet; formuläret förblir
öppet efteråt. Val, ordning och avgränsare sparas. Mappen sparas bara om texten ändras och mappen finns.

Dubbletter måste ha samma ID, riktning och hela innehållet, inklusive bilagor. Äldre dubbletter raderas
permanent; kopian med den senaste signatur- eller arkivtidsstämpeln i CMS-kuvertet behålls. Hela innehållet
jämförs på nytt med låsta filer före radering. Verktyget verifierar inte signaturer och avkodar inte bilagor.
Oläsbara tidsstämplar hindrar automatisk radering. Filer som försvinner, ändras eller inte kan låsas hoppas
över; en varning visas efter resten.

## SIGNATURER

Programmet kontrollerar kryptografiska signaturer i CMS-kuvertet och tidsstämpeltoken utan nätanslutning.
Verktyget för namnbyte jämför innehåll och läser tidsstämplar utan att verifiera signaturer. Certifikatens
tillförlitlighet, återkallelse, tidsstämpelns koppling till meddelandet och signaturens långsiktiga giltighet
kontrolleras inte.

## Kompilering

Öppna ZfoViewer.slnx i Visual Studio 2026 eller använd en kommandotolk för utvecklare:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projektet riktar sig till Windows Vista och senare, med v145, Windows SDK 10.0, Unicode Win32, C++20 och en
statiskt länkad C++-runtime i Release. Kompilatorvarningar använder nivå 4 (`/W4`) i båda konfigurationerna.
Windows XP stöds inte. Kompilerade filer går till lösningsroten, under det valda konfigurationsnamnet.

Resursförberedelsesteget packar den medföljande WebP DLL-filen. PackageRelease.ps1 är baserad på det
befintliga signerings- och paketeringsarbetsflödet och fungerar på en redan kompilerad körbar fil från
Release-konfigurationen. Paketering och signering är separata användaråtgärder; ett normalt bygge skapar inte
en ZIP.

Applikationen är MIT-licensierad. Den medföljande libwebp använder sin egen licens; se
[license.txt](../license.txt).
