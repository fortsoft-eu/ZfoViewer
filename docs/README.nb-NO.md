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

ZFO Viewer leser tsjekkiske ISDS-meldinger og forkynnelseskvitteringer med et Win32-grensesnitt.

## FILER OG FANER

Velg Fil > Åpne (Ctrl+O) eller Åpne mappe, slipp ZFO-filer i vinduet eller på programikonet, eller send
filnavn på kommandolinjen. Hver melding har sin egen fane. Ctrl+Tab og Ctrl+Shift+Tab bytter fane. Ctrl+W
eller et midtklikk lukker en fane. Fil > Lukk alle lukker hver fane. Fil-menyen husker åtte nylige filer. Fil
> Lagre en kopi som lagrer den originale ZFO-en uendret, inkludert konvolutten og vedleggene, og holder den
gjeldende fanen åpen på originalfilen. Alt+F4 avslutter applikasjonen.

## LES MELDINGER

Meldingsvisningen viser alle tilgjengelige metadata, inkludert tomme felt og utvidelser. Klikk på et
vedleggsnavn for å åpne det i det tilhørende programmet, eller klikk på Lagre ved siden av det for å lagre en
kopi. Høyreklikk på tekst, en fane eller statuslinjen for den tilsvarende kontekstmenyen.

Alternativer > Zoom inn (Ctrl++), Zoom ut (Ctrl+-) og Faktisk størrelse (100 %) (Ctrl+0) endrer zoomen for
meldinger og XML-kilde. Snarveier støtter både hovedtastaturet og det numeriske tastaturet. Hver fane beholder
sin egen zoom.

## XML-KILDE OG EKSPORT

“Fargeutheving” slår fargene i den aktive visningen av eller på. Innstillingene for meldinger og XML er
uavhengige. Alternativer > Se XML-kilde (Ctrl+U) åpner formatert XML i en ny fane. Denne kommandoen er
deaktivert på en kildefane. Ved å gjenta kommandoen velges den eksisterende kildefanen. Fil > Eksporter
(Ctrl+E) tilbyr ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML
1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT og DOCX krever ikke Office. XML-eksport bruker samme innrykk
som kildevisningen.

## SØK

“Søk” (Ctrl+F) søker i aktiv melding, XML, hjelp eller lisens. F3 finner neste treff, Shift+F3 det forrige.
Valgene styrer store og små bokstaver, retning, hele ord og linjegrenser. Regulære uttrykk bruker ECMAScript
med flerlinjet samsvar; egne ord- og linjegrensevalg er da deaktivert. Et historikkvalg gjenoppretter også
søkevalgene.

## SKRIV UT

“Utskriftsformat” angir marger og utskriftsinnstillinger. “Skriv ut” (Ctrl+P) skriver ut aktiv melding, XML,
hjelp eller lisenstekst.

## PREFERANSER

“Preferanser” (Ctrl+G) tilbyr 36 språk for grensesnitt og hjelp. Første oppstart følger visningsspråket i
Windows, med amerikansk engelsk som reserve; manuelt valg lagres. Skrifttypene for meldinger og XML velges
hver for seg. Standardknappene gjenoppretter systemets meldingsskrift og Consolas 9 pkt. for XML uten å endre
grensesnitt, hjelp eller lisens. Begge fargeuthevingene er på fra starten; i meldinger farges bare
avsnittsoverskrifter. Standard navnelengder er 80 tegn i faner og 40 i tittelen; 8–255 er tillatt. Lukking med
dobbeltklikk, flere instanser og jevn rulling er av som standard. “Husk sist åpnede filer” er også av. Hvis
det slås på, gjenoppretter neste oppstart uten filargumenter meldingene som var åpne ved avslutning; manglende
filer hoppes over. Listen over nylige filer er uavhengig av dette valget. Knappen «Tøm» tømmer listen med en
gang. OK og “Bruk” lagrer endringer; “Avbryt” forkaster endringer siden siste bruk.

## VERKTØY

“Verktøy” > “Gi nytt navn og fjern duplikater” åpner verktøyet. Velg en mappe og flytt navnedeler til høyre
liste med pilene eller dobbeltklikk; opp og ned endrer rekkefølgen. Deler: Forkynnelsesdato (YYYYMMDD);
Forkynnelsesdato (YYYY-MM-DD); Forkynnelsestidspunkt (HHMM); Forkynnelsestidspunkt (HH.MM); Meldings-ID;
Mottatt / sendt (M/S); ID for min databoks; Emne (ASCII). Standardvalg: Forkynnelsesdato (YYYY-MM-DD);
Meldings-ID; Mottatt / sendt; Emne (ASCII); klokkeslett er ikke valgt. Skilletegn: Mellomrom; Bindestrek;
Understrek. Eksemplet viser navnet.

Alle data kommer fra XML, aldri fra det gamle navnet. Egen databoks er mottakerens ved mottatte meldinger og
avsenderens ved sendte. Dato og tid bruker dmAcceptanceTime i CET/CEST, ikke ankomst til boksen. Manglende
nødvendige data hindrer navneendring. Først konverteres emnet til ASCII; deretter forkortes bare emnet uten
utelatelsestegn, slik at hele navnet med skilletegn, nummer og filtype holder seg innenfor lengden på
fanenavn. Navnekonflikter får [1], [2] osv.

“Konverter” behandler også undermapper og endrer navn på ZFO-filer fortløpende der de ligger. Statuslinjen
viser gjeldende bane og deretter resultatet. Innstillinger og lukking er låst under arbeidet; skjemaet forblir
åpent etterpå. Valg, rekkefølge og skilletegn huskes. Mappen lagres bare når teksten endres og mappen finnes.

Duplikater må ha samme ID, retning og hele innholdet, inkludert vedlegg. Eldre duplikater slettes permanent;
kopien med det nyeste signatur- eller arkivtidsstemplet i CMS-konvolutten beholdes. Hele innholdet
sammenlignes på nytt med filene låst før sletting. Verktøyet kontrollerer ikke signaturer og dekoder ikke
vedlegg. Uleselige tidsstempler hindrer automatisk sletting. Filer som forsvinner, endres eller ikke kan
låses, hoppes over; en advarsel vises etter resten.

## SIGNATURER

Programmet kontrollerer kryptografiske signaturer i CMS-konvolutten og tidsstempeltokener uten nettilgang.
Verktøyet for å gi nytt navn sammenligner innhold og leser tidsstempler uten å kontrollere signaturer.
Sertifikattillit, tilbakekalling, tidsstemplets tilknytning til meldingen og signaturens langsiktige gyldighet
kontrolleres ikke.

## Kompilering

Åpne ZfoViewer.slnx i Visual Studio 2026, eller bruk en utviklerkommandoprompt:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Prosjektet retter seg mot Windows Vista og nyere, ved å bruke v145, Windows SDK 10.0, Unicode Win32, C++20 og
en statisk koblet C++-kjøretidsmiljø i Release-konfigurasjonen. Kompilatoradvarsler bruker nivå 4 (`/W4`) i
begge konfigurasjonene. Windows XP støttes ikke. Kompilerte filer går til løsningsroten, under det valgte
konfigurasjonsnavnet.

Ressursforberedelsestrinnet pakker den medfølgende WebP DLL-filen. PackageRelease.ps1 er basert på den
eksisterende signerings- og pakkearbeidsflyten og opererer på en allerede kompilert kjørbar fil fra
Release-konfigurasjonen. Pakking og signering er separate brukerhandlinger; en normal build lager ikke en ZIP.

Programmet er MIT-lisensiert. Den medfølgende libwebp bruker sin egen lisens; se
[license.txt](../license.txt).
