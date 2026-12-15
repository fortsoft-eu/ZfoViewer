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

ZFO Viewer leest Tsjechische ISDS-berichten en betekeningsbewijzen in een native Win32-interface.

## BESTANDEN EN TABS

Kies Bestand > Openen (Ctrl+O) of Map openen, plaats ZFO-bestanden in het venster of op het
toepassingspictogram, of geef bestandsnamen door op de opdrachtregel. Elk bericht heeft een eigen tabblad.
Ctrl+Tab en Ctrl+Shift+Tab wisselen van tabblad. Ctrl+W of een middelste klik sluit een tabblad. Bestand >
Alles sluiten sluit elk tabblad. Het menu Bestand onthoudt acht recente bestanden. Bestand > Een kopie opslaan
als slaat de originele ZFO ongewijzigd op, inclusief de envelop en bijlagen, en houdt het huidige tabblad open
in het originele bestand. Alt+F4 sluit de toepassing af.

## BERICHTEN LEZEN

In de berichtweergave worden alle beschikbare metagegevens weergegeven, inclusief lege velden en extensies.
Klik op de naam van een bijlage om deze in de bijbehorende toepassing te openen, of klik op Opslaan ernaast om
een kopie op te slaan. Klik met de rechtermuisknop op tekst, een tabblad of de statusbalk voor het
overeenkomstige contextmenu.

Opties > Inzoomen (Ctrl++), Uitzoomen (Ctrl+-) en Ware grootte (100%) (Ctrl+0) wijzigen de zoom voor berichten
en XML-bron. Snelkoppelingen ondersteunen zowel het hoofdtoetsenbord als het numerieke toetsenblok. Elk
tabblad behoudt zijn eigen zoomniveau.

## XML-BRON EN EXPORT

“Kleurmarkering” schakelt de kleuren van de actieve weergave in of uit. De instellingen voor berichten en XML
zijn onafhankelijk. Opties > Bekijk XML-bron (Ctrl+U) opent opgemaakte XML in een nieuw tabblad. Deze opdracht
is uitgeschakeld op een brontabblad. Als u de opdracht herhaalt, wordt het bestaande brontabblad geselecteerd.
Bestand > Exporteren (Ctrl+E) biedt ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML
4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT en DOCX vereisen geen Office. XML-export
gebruikt dezelfde inspringing als de bronweergave.

## ZOEKEN

“Zoeken” (Ctrl+F) zoekt in actief bericht, XML, Help of licentie. F3 zoekt de volgende overeenkomst, Shift+F3
de vorige. Opties bepalen hoofdletters, richting, hele woorden en regelgrenzen. Reguliere expressies gebruiken
ECMAScript met meerregelige vergelijking; aparte woord- en regelgrensopties zijn dan uitgeschakeld. Een keuze
uit de geschiedenis herstelt ook de zoekopties.

## AFDRUKKEN

“Pagina-instelling” stelt marges en afdrukinstellingen in. “Afdrukken” (Ctrl+P) drukt actief bericht, XML,
Help of licentietekst af.

## VOORKEUREN

“Voorkeuren” (Ctrl+G) biedt 36 talen voor interface en Help. De eerste start volgt de weergavetaal van
Windows, met Amerikaans Engels als terugval; een handmatige keuze wordt opgeslagen. De lettertypen voor
bericht en XML worden apart gekozen. De standaardknoppen herstellen het systeemlettertype voor berichten en
Consolas 9 pt voor XML zonder interface, Help of licentie te wijzigen. Beide kleurmarkeringen staan
aanvankelijk aan; in berichten worden alleen de sectiekoppen gekleurd. De standaard naamlengten zijn 80 tekens
op tabbladen en 40 in de titel; 8–255 is toegestaan. Sluiten met dubbelklikken, meerdere instanties en
vloeiend schuiven staan aanvankelijk uit. Ook “Onthoud de laatst geopende bestanden” staat uit. Ingeschakeld
herstelt het bij de volgende start zonder bestandsargumenten de bij afsluiten geopende berichten; ontbrekende
bestanden worden overgeslagen. De lijst met recente bestanden staat los van deze optie. De knop «Wissen» wist
de lijst onmiddellijk. OK en “Toepassen” slaan wijzigingen op; “Annuleren” verwerpt wijzigingen sinds de
laatste toepassing.

## EXTRA

“Extra” > “Hernoemen en duplicaten verwijderen” opent het hulpmiddel. Kies een map en zet naamdelen met de
pijlen of dubbelklikken in de rechterlijst; omhoog en omlaag wijzigen de volgorde. Delen: Datum van betekening
(YYYYMMDD); Datum van betekening (YYYY-MM-DD); Tijdstip van betekening (HHMM); Tijdstip van betekening
(HH.MM); Bericht-ID; Ontvangen / verzonden (O/V); ID van mijn databox; Onderwerp (ASCII). Standaardselectie:
Datum van betekening (YYYY-MM-DD); Bericht-ID; Ontvangen / verzonden; Onderwerp (ASCII); de tijd is niet
geselecteerd. Scheidingstekens: Spatie; Koppelteken; Onderstrepingsteken. Het voorbeeld toont de naam.

Alle gegevens komen uit XML, nooit uit de oude naam. De eigen databox is bij ontvangen berichten die van de
ontvanger en bij verzonden berichten die van de afzender. Datum en tijd gebruiken dmAcceptanceTime in
CET/CEST, niet de aankomst in de box. Ontbrekende vereiste gegevens verhinderen het hernoemen. Eerst wordt het
onderwerp naar ASCII omgezet; daarna wordt alleen het onderwerp zonder weglatingstekens ingekort, zodat de
volledige naam met scheidingstekens, nummer en extensie binnen de tabbladnaamlengte past. Naamconflicten
krijgen [1], [2], enz.

“Converteren” verwerkt ook submappen en hernoemt ZFO-bestanden geleidelijk op hun oorspronkelijke plaats. De
statusbalk toont het huidige pad en daarna het resultaat. Instellingen en sluiten zijn tijdens het werk
geblokkeerd; het formulier blijft daarna open. Selectie, volgorde en scheidingsteken worden onthouden. De map
wordt alleen opgeslagen als de tekst verandert en de map bestaat.

Duplicaten moeten dezelfde ID, richting en volledige inhoud inclusief bijlagen hebben. Oudere duplicaten
worden definitief verwijderd; de kopie met het nieuwste handtekening- of archieftijdstempel in de CMS-envelop
blijft behouden. Voor verwijdering wordt de volledige inhoud opnieuw met vergrendelde bestanden vergeleken.
Het hulpmiddel controleert geen handtekeningen en decodeert geen bijlagen. Onleesbare tijdstempels verhinderen
automatische verwijdering. Verdwenen, gewijzigde of niet-vergrendelbare bestanden worden overgeslagen; een
waarschuwing volgt na de overige bestanden.

## HANDTEKENINGEN

Het programma controleert de cryptografische handtekeningen van de CMS-envelop en tijdstempeltokens offline.
Het hernoemhulpmiddel vergelijkt de inhoud en leest tijdstempels zonder handtekeningen te controleren. Het
vertrouwen in certificaten, intrekking, de koppeling van het tijdstempel aan het bericht en de geldigheid van
de handtekening op lange termijn worden niet gecontroleerd.

## Compileren

Open ZfoViewer.slnx in Visual Studio 2026 of gebruik een opdrachtprompt voor ontwikkelaars:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Het project is gericht op Windows Vista en hoger, met behulp van v145, Windows SDK 10.0, Unicode Win32, C++20
en een statisch gekoppelde C++-runtime in Release. Compilerwaarschuwingen gebruiken niveau 4 (`/W4`) in beide
configuraties. Windows XP wordt niet ondersteund. Build-uitvoer gaat naar de hoofdmap van de oplossing, onder
de geselecteerde configuratienaam.

Bij de stap voor het voorbereiden van de bronnen wordt de meegeleverde WebP DLL ingepakt. PackageRelease.ps1
is gebaseerd op de bestaande onderteken- en verpakkingsworkflow en werkt op een reeds gecompileerd uitvoerbaar
bestand uit de Release-configuratie. Verpakken en ondertekenen zijn afzonderlijke gebruikersacties; een
normale build creëert geen ZIP.

De applicatie heeft een MIT-licentie. De gebundelde libwebp gebruikt een eigen licentie; zie
[license.txt](../license.txt).
