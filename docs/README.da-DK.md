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

ZFO Viewer læser tjekkiske ISDS-meddelelser og forkyndelseskvitteringer med en Win32-brugerflade.

## FILER OG FANER

Vælg Filer > Åbn (Ctrl+O) eller Åbn mappe, slip ZFO-filer i vinduet eller på programikonet, eller send
filnavne på kommandolinjen. Hver besked har sin egen fane. Ctrl+Tab og Ctrl+Shift+Tab skifter mellem faner.
Ctrl+W eller et midterklik lukker en fane. Filer > Luk alle lukker hver fane. Menuen Filer husker otte seneste
filer. Filer > Gem en kopi som gemmer den originale ZFO uændret, inklusive dens konvolut og vedhæftede filer,
og holder den aktuelle fane åben på den originale fil. Alt+F4 afslutter applikationen.

## LÆSE MEDDELELSER

Meddelelsesvisningen viser alle tilgængelige metadata, inklusive tomme felter og udvidelser. Klik på navnet på
en vedhæftet fil for at åbne den i dens tilknyttede applikation, eller klik på Gem ved siden af ​​den for at
gemme en kopi. Højreklik på tekst, en fane eller statuslinjen for den tilsvarende kontekstmenu.

Indstillinger > Zoom ind (Ctrl++), Zoom ud (Ctrl+-) og Faktisk størrelse (100 %) (Ctrl+0) ændrer zoom for
meddelelser og XML-kilde. Genveje understøtter både hovedtastaturet og det numeriske tastatur. Hver fane
beholder sin egen zoom.

## XML-KILDE OG EKSPORT

“Farvefremhævning” slår farver i den aktive visning til eller fra. Indstillingerne for meddelelser og XML er
uafhængige. Indstillinger > Se XML-kilde (Ctrl+U) åbner formateret XML i en ny fane. Denne kommando er
deaktiveret på en kildefane. Gentagelse af kommandoen vælger den eksisterende kildefane. Filer > Eksportér
(Ctrl+E) tilbyder ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict,
XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT og DOCX kræver ikke Office. XML-eksport bruger samme
indrykning som kildevisningen.

## SØG

“Søg” (Ctrl+F) søger i den aktive meddelelse, XML, hjælp eller licens. F3 finder næste forekomst, Shift+F3 den
forrige. Indstillingerne styrer store og små bogstaver, retning, hele ord og linjegrænser. Regulære udtryk
bruger ECMAScript med flerlinjet sammenligning; de særskilte ord- og linjegrænsevalg er da deaktiveret. Et
valg fra historikken gendanner også søgeindstillingerne.

## UDSKRIV

“Sideopsætning” angiver margener og udskriftsindstillinger. “Udskriv” (Ctrl+P) udskriver den aktive
meddelelse, XML, hjælp eller licenstekst.

## PRÆFERENCER

“Præferencer” (Ctrl+G) tilbyder 36 sprog til brugerfladen og hjælpen. Første start følger Windows’
visningssprog, ellers bruges amerikansk engelsk; et manuelt valg gemmes. Meddelelsens og XML-kildens
skrifttyper vælges hver for sig. Standardknapperne gendanner systemets meddelelsesskrifttype og Consolas 9
pkt. til XML uden at ændre brugerfladen, hjælpen eller licensen. Begge farvefremhævninger er slået til fra
starten; i meddelelser farves kun afsnitsoverskrifterne. Navnelængderne er som standard 80 tegn på faner og 40
i titlen; 8–255 er tilladt. Lukning ved dobbeltklik, flere instanser og jævn rulning er slået fra. “Husk sidst
åbnede filer” er også slået fra. Hvis det slås til, gendanner næste start uden filargumenter de meddelelser,
der var åbne ved afslutning; manglende filer springes over. Listen over seneste filer er uafhængig af denne
indstilling. Knappen «Ryd» tømmer listen med det samme. OK og “Anvend” gemmer ændringer; “Annuller” kasserer
ændringer siden sidste anvendelse.

## VÆRKTØJER

“Værktøjer” > “Omdøb og fjern dubletter” åbner værktøjet. Vælg en mappe, og flyt navnedelene til højre liste
med pilene eller dobbeltklik; op og ned ændrer rækkefølgen. Tilgængelige dele: Forkyndelsesdato (YYYYMMDD);
Forkyndelsesdato (YYYY-MM-DD); Forkyndelsestidspunkt (HHMM); Forkyndelsestidspunkt (HH.MM); Meddelelses-id;
Modtaget / sendt (M/S); ID for min databoks; Emne (ASCII). Standardvalg: Forkyndelsesdato (YYYY-MM-DD);
Meddelelses-id; Modtaget / sendt; Emne (ASCII); klokkeslættet er ikke valgt. Skilletegn: Mellemrum;
Bindestreg; Understregningstegn. Eksemplet viser navnet.

Alle oplysninger kommer fra XML, aldrig fra det gamle navn. Egen databoks er modtagerens ved modtagne
meddelelser og afsenderens ved sendte. Dato og klokkeslæt bruger dmAcceptanceTime i CET/CEST, ikke ankomsten
til databoksen. Manglende nødvendige oplysninger forhindrer omdøbning. Først omdannes emnet til ASCII;
derefter forkortes kun emnet uden udeladelsesprikker, så hele navnet med skilletegn, nummer og filendelse
holder sig inden for fanenavnets længde. Navnesammenfald tilføjer [1], [2] osv.

“Konverter” omfatter undermapper og omdøber ZFO-filer løbende på deres oprindelige placering. Statuslinjen
viser den aktuelle sti og derefter resultatet. Indstillinger og lukning er låst under arbejdet; formularen
forbliver åben bagefter. Valg, rækkefølge og skilletegn huskes. Mappen gemmes kun, når teksten ændres, og
mappen findes.

Dubletter skal have samme ID, retning og fulde indhold, inklusive vedhæftninger. Ældre dubletter slettes
permanent; kopien med det nyeste signatur- eller arkivtidsstempel i CMS-konvolutten bevares. Hele indholdet
sammenlignes igen med filerne låst før sletning. Værktøjet kontrollerer ikke signaturer og afkoder ikke
vedhæftninger. Ulæselige tidsstempler forhindrer automatisk sletning. Forsvundne, ændrede eller ikke-låsbare
filer springes over; en advarsel vises efter de øvrige filer.

## UNDERSKRIFTER

Programmet kontrollerer kryptografiske signaturer i CMS-konvolutten og tidsstempeltokens uden netadgang.
Omdøbningsværktøjet sammenligner indhold og læser tidsstempler uden at kontrollere signaturer.
Certifikattillid, tilbagekaldelse, tidsstemplets tilknytning til meddelelsen og signaturens langsigtede
gyldighed kontrolleres ikke.

## Kompilering

Åbn ZfoViewer.slnx i Visual Studio 2026, eller brug en udviklerkommandoprompt:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projektet er rettet mod Windows Vista og nyere ved hjælp af v145, Windows SDK 10.0, Unicode Win32, C++20 og en
statisk linket C++-runtime i Release. Compiler-advarsler bruger niveau 4 (`/W4`) i begge konfigurationer.
Windows XP understøttes ikke. De kompilerede filer går til løsningsroden under det valgte konfigurationsnavn.

Ressourceforberedelsestrinnet pakker den medfølgende WebP DLL. PackageRelease.ps1 er baseret på det
eksisterende signerings- og pakke-workflow og fungerer på en allerede kompileret eksekverbar fil fra
Release-konfigurationen. Pakning og signering er separate brugerhandlinger; en normal build opretter ikke en
ZIP.

Programmet er MIT-licenseret. Den medfølgende libwebp bruger sin egen licens; se
[license.txt](../license.txt).
