# Prehliadač dátových správ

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

Natívna aplikácia Win32 pre správy a doručenky ISDS vo formáte ZFO.

## SÚBORY A KARTY

Zvoľte Súbor > Otvoriť (Ctrl+O) alebo Otvoriť priečinok, presuňte ZFO do okna či na ikonu aplikácie alebo
zadajte názvy súborov na príkazovom riadku. Každá správa má vlastnú kartu. Ctrl+Tab a Ctrl+Shift+Tab prepínajú
karty. Ctrl+W alebo prostredné tlačidlo kartu zatvorí. Súbor > Zavrieť všetko zatvorí všetky karty. Ponuka
Súbor obsahuje osem posledných súborov. Súbor > Uložiť kópiu ako uloží pôvodné ZFO bez zmien vrátane obálky a
príloh. Aktuálna karta zostane pri pôvodnom súbore. Alt+F4 ukončí aplikáciu.

## ČÍTANIE SPRÁV

Prehľad zobrazuje všetky dostupné metadáta vrátane prázdnych polí a rozšírení. Kliknutie na názov prílohy ju
otvorí v priradenej aplikácii; susedný odkaz Uložiť uloží jej kópiu. Pravé tlačidlo nad textom, kartou alebo
stavovým riadkom otvorí príslušnú kontextovú ponuku.

Možnosti > Zväčšiť (Ctrl++), Zmenšiť (Ctrl+-) a Skutočná veľkosť (100 %) (Ctrl+0) menia mierku správy aj XML
zdroja. Skratky fungujú na hlavnej aj numerickej klávesnici. Každá karta si pamätá vlastnú mierku.

## ZDROJOVÉ XML A EXPORT

Možnosti > Farebné zvýraznenie prepína zvýraznenie aktívnej správy alebo XML zdroja. Voľba je prepojená s
Predvoľbami a zapamätá sa. Možnosti > Zobraziť zdroj XML (Ctrl+U) otvorí odsadené XML v novej karte. Na
zdrojovej karte je tento príkaz neaktívny. Opakovaný príkaz vyberie existujúcu zdrojovú kartu. Súbor >
Exportovať (Ctrl+E) ponúka ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01
Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT a DOCX nevyžadujú inštaláciu Office. Export XML
používa rovnaké odsadenie ako zdrojová karta.

## HĽADANIE

Úpravy > Hľadať (Ctrl+F) hľadá v správe, zdrojovom XML, pomocníkovi alebo licencii v okne O programe. F3 nájde
ďalší výskyt, Shift+F3 predchádzajúci. Voľby zahŕňajú rozlišovanie veľkosti písmen, hľadanie dozadu, celé
slová, hranice riadkov a regulárne výrazy ECMAScript s viacriadkovým hľadaním. Voľba Iba celé slová vylúči
zhody vo vnútri dlhších slov. Pri zapnutom regulárnom výraze nie sú dostupné voľby Iba celé slová, Začiatok
riadka a Koniec riadka. Výber z histórie obnoví aj uložené voľby hľadania.

## TLAČ

Súbor > Vzhľad strany mení okraje a nastavenia tlačiarne. Súbor > Tlačiť (Ctrl+P) tlačí text aktívnej správy,
zdrojového XML, pomocníka alebo okna O programe. Okno O programe tlačí licenciu. Windows 11 používa moderné
systémové tlačové rozhranie, staršie systémy klasický tlačový dialóg.

## PREDVOĽBY

Pamätať posledné otvorené je predvolene vypnuté. Po zapnutí sa pri ďalšom spustení bez zadaných súborov
obnovia správy otvorené pri poslednom ukončení.

Prvé dva riadky nastavujú písmo správy a XML zdroja. Predvolené obnoví systémové písmo správy a Consolas pre
zdroj. Písmo rozhrania, pomocníka ani licencie sa nemení. Obe zvýraznenia sú predvolene zapnuté a prenášajú sa
aj do exportov. Pri správe menia iba farbu nadpisov sekcií; v zdrojovom XML sú názvy značiek a atribútov
tučné. Možnosti > Predvoľby (Ctrl+G) ponúkajú 36 jazykov rozhrania vrátane úplného pomocníka. Prvé spustenie
vyberie jazyk rozhrania Windows, pre ostatné jazyky americkú angličtinu. Ručne vybraný jazyk sa zapamätá.
Ďalšie voľby sú dĺžka názvu karty (predvolená 80), dĺžka názvu v záhlaví (predvolená 40), zatváranie
dvojklikom a povolenie viacerých inštancií. Plynulé posúvanie je predvolene vypnuté; bežné koliesko myši
posunie správu či zdrojové XML ihneď podľa systémovej voľby riadkov alebo strán. Vymazať odstráni posledné
súbory ihneď. OK a Použiť ukladajú zmeny, Zrušiť zahodí zmeny od posledného Použiť. Predvolená je jediná
inštancia. Voľba pamätania otvorených správ neovplyvňuje zoznam posledných súborov. Pri obnovovaní sa
chýbajúce súbory preskočia.

## NÁSTROJE

Nástroje > Premenovať a odstrániť duplicity otvorí nástroj na premenovanie. Vyberte priečinok a zostavte názov
pomocou šípok medzi zoznamami; vpravo zmeňte poradie častí šípkami hore a dolu. K dispozícii je dátum
doručenia YYYYMMDD alebo YYYY-MM-DD, čas HHMM alebo HH.MM, ID správy, príznak prijatá/odoslaná, ID vlastnej
dátovej schránky a predmet v ASCII. Predvolený názov je YYYY-MM-DD ID P predmet.zfo pre prijaté správy;
odoslané používajú O. Čas nie je predvolený. Medzi časťami možno zvoliť medzeru, spojovník alebo
podčiarkovník. Náhľad ukazuje zostavený názov. Všetky údaje sa čítajú z XML, nikdy z pôvodného názvu. ID
vlastnej schránky je pri prijatej správe ID príjemcu, pri odoslanej ID odosielateľa. Dátum a čas pochádzajú z
doručenia správy (dmAcceptanceTime), v SEČ/LSEČ. Správa bez údaja potrebného pre vybranú časť názvu sa
nepremenuje. Predmet sa najprv prevedie do ASCII a potom skráti, bez výpustky, aby celý názov vrátane
oddeľovačov, kolízneho čísla a prípony neprekročil dĺžku názvu karty v predvoľbách. Ostatné časti sa nekrátia.
Kolízie pridajú [1], [2] atď. pred príponu. Previesť spracuje ZFO v priečinku aj všetkých podpriečinkoch.
Súbory sa premenúvajú priebežne a zostávajú vo svojich priečinkoch. Počas práce nemožno meniť nastavenia
nástroja ani formulár zatvoriť. Po dokončení zostane otvorený. Výber častí, ich poradie, oddeľovač a posledný
platný priečinok sa pamätajú. Duplicity musia mať zhodné ID, smer a celý vlastný obsah správy vrátane príloh.
Staršie duplicity budú natrvalo odstránené; zostane kópia s najnovšou podpisovou či archívnou pečiatkou v
obálke. Pred zmazaním sa obsah zamknutých súborov znova porovná. Podpisy sa v tomto nástroji neoverujú a
prílohy sa nerozbaľujú. Nečitateľná pečiatka zabráni automatickému zmazaniu. Stavový riadok počas práce
ukazuje aktuálnu cestu a po skončení výsledok. Súbory, ktoré medzitým zmiznú, zmenia sa alebo nejdú zamknúť,
sa preskočia; po spracovaní ostatných sa zobrazí upozornenie.

## PODPISY

Prehliadač miestne kontroluje kryptografický podpis obálky CMS a tokenu časovej pečiatky. Nástroj na
premenovanie iba číta časy pečiatok a porovnáva vlastný obsah správ; podpisy neoveruje. Neoveruje
dôveryhodnosť certifikátov, ich odvolanie, väzbu pečiatky na správu ani dlhodobú platnosť podpisu.

## Zostavenie

Otvorte ZfoViewer.slnx vo Visual Studiu 2026 alebo v jeho vývojárskom príkazovom riadku spustite:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projekt cieli na Windows Vista a novšie, používa v145, Windows SDK 10.0, Unicode Win32, C++20 a staticky
pripojenú behovú knižnicu v Release. Upozornenia prekladača majú v oboch konfiguráciách úroveň 4 (`/W4`).
Windows XP nie je podporovaný. Výstupy sú v koreni riešenia v priečinku zvolenej konfigurácie.

Príprava prostriedkov zabalí dodanú knižnicu WebP. PackageRelease.ps1 vychádza z existujúceho postupu
podpisovania a balenia už zostaveného Release. Bežné zostavenie nevytvára ZIP.

Aplikácia má licenciu MIT. Priložená libwebp má vlastnú licenciu; pozri [license.txt](../license.txt).
