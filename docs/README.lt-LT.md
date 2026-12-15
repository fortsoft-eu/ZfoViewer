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

ZFO Viewer nuskaito Čekijos ISDS pranešimus ir įteikimo patvirtinimus savojoje Win32 sąsajoje.

## FAILAI IR SKIRTUKAI

Pasirinkite Failas > Atidaryti (Ctrl+O) arba Atidaryti aplanką, numeskite ZFO failus į langą arba ant
programos piktogramos arba komandų eilutėje nurodykite failų pavadinimus. Kiekvienas pranešimas turi savo
skirtuką. Ctrl+Tab ir Ctrl+Shift+Tab perjungia skirtukus. Ctrl+W arba vidurinis spustelėjimas uždaro skirtuką.
Failas > Uždaryti viską uždaro kiekvieną skirtuką. Meniu Failas prisimena aštuonis naujausius failus. Failas >
Išsaugoti kopiją kaip išsaugo originalų ZFO nepakeistą, įskaitant jo voką ir priedus, ir palieka atidarytą
pradinio failo skirtuką. Alt+F4 išeina iš programos.

## PRANEŠIMŲ SKAITYMAS

Pranešimo rodinyje rodomi visi galimi metaduomenys, įskaitant tuščius laukus ir plėtinius. Spustelėkite priedo
pavadinimą, kad atidarytumėte jį su juo susijusioje programoje, arba spustelėkite šalia jo Išsaugoti, kad
išsaugotumėte kopiją. Kontekstinį meniu atversite dešiniuoju pelės mygtuku spustelėję tekstą, skirtuką arba
būsenos juostą.

Parinktys > Priartinti (Ctrl++), Sumažinti (Ctrl+-) ir Faktinis dydis (100 %) (Ctrl+0) pakeičia pranešimų ir
XML šaltinio mastelį. Spartieji klavišai palaiko ir pagrindinę klaviatūrą, ir skaičių klaviatūrą. Kiekvienas
skirtukas išlaiko savo mastelio keitimą.

## XML ŠALTINIS IR EKSPORTAS

“Spalvinis paryškinimas” įjungia arba išjungia aktyvaus rodinio spalvas. Pranešimo ir XML nustatymai yra
nepriklausomi. Parinktys > Peržiūrėti XML kodą (Ctrl+U) atidaro formatuotą XML naujame skirtuke. Ši komanda
išjungta šaltinio skirtuke. Kartojant komandą pasirenkamas esamas šaltinio skirtukas. Failas > Eksportuoti
(Ctrl+E) siūlo ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML
1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT ir DOCX nereikia „Office“. XML eksportui naudojama ta pati
įtrauka kaip ir šaltinio rodinyje.

## RASTI

“Rasti” (Ctrl+F) ieško aktyviame pranešime, XML, žinyne ar licencijoje. F3 randa kitą atitikmenį, Shift+F3
ankstesnį. Parinktys nustato raidžių registrą, kryptį, ištisus žodžius ir eilučių ribas. Reguliarieji
reiškiniai naudoja ECMAScript su kelių eilučių atitiktimi; atskiros žodžių ir eilučių ribų parinktys tuomet
išjungiamos. Pasirinkus istorijos įrašą atkuriamos ir jo paieškos parinktys.

## SPAUSDINTI

“Puslapio sąranka” nustato paraštes ir spausdinimo parinktis. “Spausdinti” (Ctrl+P) spausdina aktyvų
pranešimą, XML, žinyną ar licencijos tekstą.

## NUOSTATOS

“Nuostatos” (Ctrl+G) siūlo 36 sąsajos ir žinyno kalbas. Pirmą kartą naudojama Windows rodymo kalba arba JAV
anglų kalba, jei ji nepalaikoma; rankinis pasirinkimas išsaugomas. Pranešimo ir XML šriftai pasirenkami
atskirai. Numatytųjų reikšmių mygtukai atkuria sistemos pranešimų šriftą ir Consolas 9 pt XML kodui,
nekeisdami sąsajos, žinyno ar licencijos šriftų. Abu spalviniai paryškinimai iš pradžių įjungti; pranešime
spalvinamos tik skyrių antraštės. Numatytieji vardų ilgiai yra 80 ženklų skirtukuose ir 40 pavadinimo
juostoje; leistina 8–255. Uždarymas dukart spustelėjus, keli egzemplioriai ir sklandus slinkimas iš pradžių
išjungti. “Įsiminti paskutinius atidarytus failus” taip pat išjungta. Įjungus, kitą kartą paleidžiant be failų
argumentų atkuriami prieš išeinant atidaryti pranešimai; trūkstami failai praleidžiami. Paskiausių failų
sąrašas nepriklauso nuo šios parinkties. Mygtukas «Išvalyti» iš karto išvalo sąrašą. Gerai ir “Taikyti”
išsaugo pakeitimus; “Atšaukti” atmeta pakeitimus po paskutinio pritaikymo.

## ĮRANKIAI

“Įrankiai” > “Pervardyti ir pašalinti dublikatus” atveria įrankį. Pasirinkite aplanką ir rodyklėmis arba
dukart spustelėdami perkelkite vardo dalis į dešinįjį sąrašą; aukštyn ir žemyn keičia tvarką. Dalys: Įteikimo
data (YYYYMMDD); Įteikimo data (YYYY-MM-DD); Įteikimo laikas (HHMM); Įteikimo laikas (HH.MM); Pranešimo ID;
Gauta / išsiųsta (G/I); Mano duomenų dėžutės ID; Tema (ASCII). Pradinis pasirinkimas: Įteikimo data
(YYYY-MM-DD); Pranešimo ID; Gauta / išsiųsta; Tema (ASCII); laikas nepasirinktas. Skirtukai: Tarpas;
Brūkšnelis; Žemutinis brūkšnys. Peržiūra rodo vardą.

Duomenys imami iš XML, ne iš seno vardo. Savo dėžutė yra gavėjo dėžutė gautiems pranešimams ir siuntėjo dėžutė
išsiųstiems. Data ir laikas naudoja dmAcceptanceTime CET/CEST laiku, ne gavimą dėžutėje. Jei trūksta būtinų
duomenų, failas nepervadinamas. Pirmiausia tema konvertuojama į ASCII; paskui trumpinama tik tema be
daugtaškio, kad visas vardas su skirtukais, numeriu ir plėtiniu tilptų į skirtuko pavadinimo ilgio ribą.
Vardams sutapus pridedama [1], [2] ir t. t.

“Konvertuoti” apdoroja ir poaplankius, palaipsniui pervadina ZFO jų pradinėje vietoje. Būsenos juosta rodo
dabartinį kelią, paskui rezultatą. Darbo metu nustatymai ir uždarymas užblokuoti; forma po darbo lieka
atverta. Pasirinkimas, tvarka ir skirtukas įsimenami. Aplankas išsaugomas tik pakeitus tekstą ir jei aplankas
yra.

Dublikatų ID, kryptis ir visas turinys su priedais turi sutapti. Senesni bus visam laikui ištrinti; liks
kopija su naujausia parašo arba archyvo laiko žyma CMS voke. Prieš trinant visas turinys dar kartą lyginamas
užrakinus failus. Įrankis netikrina parašų ir nedekoduoja priedų. Neįskaitomos žymos neleidžia trinti
automatiškai. Dingę, pasikeitę ar neužrakinami failai praleidžiami; įspėjimas rodomas apdorojus likusius.

## PARAŠAI

Programa neprisijungusi prie tinklo tikrina CMS voko ir laiko žymos žetonų kriptografinius parašus.
Pervadinimo įrankis lygina turinį ir skaito laiko žymas, bet netikrina parašų. Sertifikatų patikimumas,
atšaukimas, laiko žymos susiejimas su pranešimu ir ilgalaikis parašo galiojimas netikrinami.

## Kompiliavimas

Atidarykite ZfoViewer.slnx programoje Visual Studio 2026 arba naudokite kūrėjo komandų eilutę:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projektas naudoja v145, Windows SDK 10.0, Unicode Win32 ir C++20. Palaikoma Windows Vista ir naujesnės
versijos, bet ne Windows XP. Release konfigūracijoje C++ vykdymo biblioteka susiejama statiškai. Abiejose
konfigūracijose naudojamas 4 kompiliatoriaus įspėjimų lygis (`/W4`). Kompiliavimo rezultatai saugomi
sprendinio šakniniame aplanke, pasirinktos konfigūracijos poaplankyje.

Ruošiant išteklius suglaudinama pateikta WebP DLL biblioteka. PackageRelease.ps1 remiasi esama pasirašymo ir
pakavimo darbo eiga ir apdoroja jau sukompiliuotą Release vykdomąjį failą. Pakavimas ir pasirašymas yra
atskiri veiksmai; įprastas kompiliavimas ZIP archyvo nesukuria.

Programa platinama pagal MIT licenciją. Pridėta libwebp biblioteka turi savo licenciją; žr.
[license.txt](../license.txt).
