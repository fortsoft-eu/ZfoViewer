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

ZFO Viewer loeb tšehhi ISDS sõnumeid ja kättetoimetamiskinnitusi oma Win32 liideses.

## FAILID JA VAHEKAARDID

Valige Fail > Ava (Ctrl+O) või Ava kaust, pukseerige ZFO-failid aknasse või rakenduse ikoonile või edastage
failinimed käsureale. Igal sõnumil on oma vahekaart. Ctrl+Tab ja Ctrl+Shift+Tab vahetavad vahekaarte. Ctrl+W
või keskmine klõps sulgeb vahekaardi. Fail > Sule kõik sulgeb kõik vahekaardid. Menüü Fail jätab meelde
kaheksa hiljutist faili. Fail > Salvesta koopia nimega salvestab algse ZFO muutmata kujul, sealhulgas selle
ümbriku ja manused, ning jätab esialgse faili aktiivse vahelehe avatuks. Alt+F4 väljub rakendusest.

## SÕNUMITE LUGEMINE

Sõnumivaates kuvatakse kõik saadaolevad metaandmed, sealhulgas tühjad väljad ja laiendid. Klõpsake manuse
nimel, et avada see sellega seotud rakenduses, või klõpsake koopia salvestamiseks selle kõrval nuppu Salvesta.
Vastava kontekstimenüü avamiseks paremklõpsake teksti, vahekaarti või olekuriba.

Suvandid > Suumi sisse (Ctrl++), Suumi välja (Ctrl+-) ja Tegelik suurus (100%) (Ctrl+0) muudavad sõnumite ja
XML-allika suumi. Otseteed toetavad nii põhiklaviatuuri kui ka numbriklaviatuuri. Iga vahekaart säilitab oma
suumi.

## XML-ALLIKAS JA EKSPORT

“Värviline esiletõstmine” lülitab aktiivse vaate värvid sisse või välja. Sõnumi ja XML-i sätted on sõltumatud.
Suvandid > Vaata XML-lähtekoodi (Ctrl+U) avab vormindatud XML-i uuel vahelehel. See käsk on allika vahekaardil
keelatud. Käsu kordamine valib olemasoleva allika vahekaardi. Fail > Ekspordi (Ctrl+E) pakub ANSI, UTF-8,
UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG,
PNG, TIFF, WebP. ODT ja DOCX ei vaja Office'i. XML-i eksport kasutab sama taanet kui lähtevaate puhul.

## OTSI

“Otsi” (Ctrl+F) otsib aktiivsest sõnumist, XML-ist, abist või litsentsist. F3 leiab järgmise vaste, Shift+F3
eelmise. Sätted määravad tõstutundlikkuse, suuna, terved sõnad ja reapiirid. Regulaaravaldised kasutavad
ECMAScripti mitmerealise sobitamisega; eraldi sõna- ja reapiiride valikud on siis välja lülitatud. Ajaloost
valimine taastab ka otsingusätted.

## PRINDI

“Lehekülje häälestus” määrab veerised ja prindisätted. “Prindi” (Ctrl+P) prindib aktiivse sõnumi, XML-i, abi
või litsentsiteksti.

## EELISTUSED

“Eelistused” (Ctrl+G) pakub 36 kasutajaliidese ja abi keelt. Esimesel käivitusel kasutatakse Windowsi
kuvakeelt või selle puudumisel USA inglise keelt; käsitsi valitud keel salvestatakse. Sõnumi ja XML-lähte
fondid valitakse eraldi. Vaikeväärtuse nupud taastavad süsteemi sõnumifondi ja XML-i jaoks Consolas 9 pt,
muutmata kasutajaliidese, abi ega litsentsi fonte. Mõlemad värvilised esiletõstmised on algselt sisse
lülitatud; sõnumis värvitakse ainult jaotiste pealkirju. Nimede vaikepikkus on vahekaartidel 80 ja akna
pealkirjas 40 märki; lubatud on 8–255. Topeltklõpsuga sulgemine, mitu eksemplari ja sujuv kerimine on algselt
välja lülitatud. Ka “Jäta viimati avatud failid meelde” on välja lülitatud. Selle sisselülitamisel taastatakse
järgmisel failiparameetriteta käivitamisel väljumisel avatud sõnumid; puuduvad failid jäetakse vahele.
Viimaste failide loend ei sõltu sellest valikust. Nupp «Tühjenda» tühjendab loendi kohe. OK ja “Rakenda”
salvestavad muudatused; “Loobu” tühistab pärast viimast rakendamist tehtu.

## TÖÖRIISTAD

“Tööriistad” > “Nimeta ümber ja eemalda duplikaadid” avab tööriista. Vali kaust ja vii nimeosad noolte või
topeltklõpsuga paremasse loendisse; üles ja alla muudavad järjekorda. Osad: Kättetoim. kuupäev (YYYYMMDD);
Kättetoim. kuupäev (YYYY-MM-DD); Kättetoimetamise kellaaeg (HHMM); Kättetoimetamise kellaaeg (HH.MM); Sõnumi
ID; Vastu võetud / saadetud (V/S); Minu andmekasti ID; Teema (ASCII). Vaikevalik: Kättetoim. kuupäev
(YYYY-MM-DD); Sõnumi ID; Vastu võetud / saadetud; Teema (ASCII); kellaaeg pole valitud. Eraldajad: Tühik;
Sidekriips; Alakriips. Eelvaade näitab nime.

Andmed pärinevad XML-ist, mitte vanast nimest. Oma andmekast on saadud sõnumil saaja ja saadetud sõnumil
saatja kast. Kuupäev ja kellaaeg kasutavad dmAcceptanceTime välja CET/CEST-ajas, mitte saabumist kasti.
Vajalike andmete puudumisel faili ümber ei nimetata. Esmalt teisendatakse teema ASCII-kujule; seejärel
kärbitakse ainult teemat ilma mõttepunktideta, et kogu nimi koos eraldajate, numbri ja laiendiga mahuks
vahekaardinime pikkusepiiri. Nimekonfliktid lisavad [1], [2] jne.

“Teisenda” töötleb ka alamkaustu ja nimetab ZFO-faile järk-järgult ümber nende algses asukohas. Olekuriba
näitab praegust teed ja lõpuks tulemust. Seadistus ja sulgemine on töö ajal lukustatud; vorm jääb pärast
avatuks. Valik, järjekord ja eraldaja salvestatakse. Kaust salvestatakse ainult teksti muutumisel ja kausta
olemasolul.

Duplikaatidel peab olema sama ID, suund ja kogu sisu koos manustega. Vanemad kustutatakse jäädavalt; alles
jääb CMS-ümbrise uusima allkirja- või arhiiviajatempliga koopia. Enne kustutamist võrreldakse kogu sisu uuesti
lukustatud failidest. Tööriist ei kontrolli allkirju ega dekodeeri manuseid. Loetamatud ajatemplid välistavad
automaatse kustutamise. Kadunud, muutunud või mittelukustatavad failid jäetakse vahele; hoiatus kuvatakse
pärast ülejäänute töötlemist.

## ALLKIRJAD

Programm kontrollib CMS-ümbrise ja ajatemplimärkide krüptograafilisi allkirju võrguühenduseta. Ümbernimetamise
tööriist võrdleb sisu ja loeb ajatempleid, kuid ei kontrolli allkirju. Sertifikaatide usaldusväärsust,
tühistamist, ajatempli seost sõnumiga ega allkirja pikaajalist kehtivust ei kontrollita.

## Kompileerimine

Avage fail ZfoViewer.slnx Visual Studio 2026-s või kasutage arendaja käsuviipa.

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projekt sihib Windows Vistat ja uuemat versiooni, kasutades tööriistakomplekti v145, Windows SDK 10.0, Unicode
Win32, C++20 ja staatiliselt lingitud C++ käitusaega Release'is. Kompilaatori hoiatused kasutavad mõlemas
konfiguratsioonis 4. taset (`/W4`). Windows XP-d ei toetata. Järguväljundid lähevad valitud
konfiguratsiooninime all lahenduse juurkausta.

Ressursi ettevalmistamise etapp pakib kaasasoleva WebP DLL-i. PackageRelease.ps1 põhineb olemasoleval
allkirjastamise ja pakkimise töövoolul ning töötab juba kompileeritud Release-käivitusfailiga. Pakkimine ja
allkirjastamine on kasutaja eraldi toimingud; tavaline kompileerimine ei loo ZIP-i.

Rakendus on MIT-litsentsiga. Komplekti kuuluv libwebp kasutab oma litsentsi; vt [license.txt](../license.txt).
