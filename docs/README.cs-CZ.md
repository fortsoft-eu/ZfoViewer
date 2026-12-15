# Prohlížeč datových zpráv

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

Nativní aplikace Win32 pro zprávy a doručenky ISDS ve formátu ZFO.

## SOUBORY A KARTY

Zvolte Soubor > Otevřít (Ctrl+O) nebo Otevřít složku, přetáhněte ZFO do okna či na ikonu aplikace nebo
předejte názvy souborů na příkazovém řádku. Každá zpráva má vlastní kartu. Ctrl+Tab a Ctrl+Shift+Tab přepínají
karty. Ctrl+W nebo prostřední tlačítko kartu zavře. Soubor > Zavřít vše zavře všechny karty. Nabídka Soubor
obsahuje osm posledních souborů. Soubor > Uložit kopii jako uloží původní ZFO beze změn včetně obálky a
příloh. Aktuální karta zůstane u původního souboru. Alt+F4 ukončí aplikaci.

## ČTENÍ ZPRÁV

Přehled zobrazuje všechna dostupná metadata, včetně prázdných polí a rozšíření. Kliknutí na název přílohy ji
otevře v přidružené aplikaci; sousední odkaz Uložit uloží její kopii. Pravé tlačítko nad textem, kartou nebo
stavovým řádkem otevře příslušnou kontextovou nabídku.

Možnosti > Zvětšit (Ctrl++), Zmenšit (Ctrl+-) a Skutečná velikost (100 %) (Ctrl+0) mění měřítko zprávy i XML
zdroje. Zkratky fungují na hlavní i numerické klávesnici. Každá karta si pamatuje vlastní měřítko.

## ZDROJOVÉ XML A EXPORT

Možnosti > Barevné zvýraznění přepíná zvýraznění aktivní zprávy nebo XML zdroje. Volba je propojená s
Předvolbami a zapamatuje se. Možnosti > Zobrazit zdroj XML (Ctrl+U) otevře odsazené XML v nové kartě. Na
zdrojové kartě je tento příkaz neaktivní. Opakovaný příkaz vybere existující zdrojovou kartu. Soubor >
Exportovat (Ctrl+E) nabízí ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01
Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT a DOCX nevyžadují instalaci Office. Export XML
používá stejné odsazení jako zdrojová karta.

## HLEDÁNÍ

Úpravy > Najít (Ctrl+F) hledá ve zprávě, zdrojovém XML, nápovědě nebo licenci v okně O programu. F3 najde
další výskyt, Shift+F3 předchozí. Volby zahrnují rozlišování velikosti písmen, hledání pozpátku, celá slova,
hranice řádků a regulární výrazy ECMAScript s víceřádkovým hledáním. Volba Pouze celá slova vyloučí shody
uvnitř delších slov. Při zapnutém regulárním výrazu nejsou dostupné volby Pouze celá slova, Začátek řádku a
Konec řádku. Výběr z historie obnoví i uložené volby hledání.

## TISK

Soubor > Vzhled stránky mění okraje a nastavení tiskárny. Soubor > Tisk (Ctrl+P) tiskne text aktivní zprávy,
zdrojového XML, nápovědy nebo okna O programu. Okno O programu tiskne licenci. Windows 11 používá moderní
systémové tiskové rozhraní, starší systémy klasický tiskový dialog.

## PŘEDVOLBY

Pamatovat poslední otevřené je ve výchozím stavu vypnuté. Po zapnutí se při příštím spuštění bez zadaných
souborů obnoví zprávy otevřené při posledním ukončení.

První dva řádky nastavují písmo zprávy a XML zdroje. Výchozí obnoví systémové písmo zprávy a Consolas pro
zdroj. Písmo rozhraní, nápovědy ani licence se nemění. Obě zvýraznění jsou ve výchozím stavu zapnutá a
přenášejí se i do exportů. U zprávy mění pouze barvu nadpisů sekcí; ve zdrojovém XML jsou názvy značek a
atributů tučné. Možnosti > Předvolby (Ctrl+G) nabízejí 36 jazyků rozhraní včetně úplné nápovědy. První
spuštění vybere jazyk rozhraní Windows, pro ostatní jazyky americkou angličtinu. Ručně vybraný jazyk se
zapamatuje. Další volby jsou délka názvu karty (výchozí 80), délka názvu v záhlaví (výchozí 40), zavírání
dvojklikem a povolení více instancí. Plynulé posouvání je ve výchozím stavu vypnuté; běžné kolečko myši posune
zprávu či zdrojové XML ihned podle systémové volby řádků nebo stránek. Vymazat odstraní poslední soubory
ihned. OK a Použít ukládají změny, Zrušit zahodí změny od posledního Použít. Výchozí je jediná instance. Volba
pamatování otevřených zpráv neovlivňuje seznam posledních souborů. Při obnovování se chybějící soubory
přeskočí.

## NÁSTROJE

Nástroje > Přejmenovat a odstranit duplicity otevře přejmenovací nástroj. Vyberte složku a sestavte název
pomocí šipek mezi seznamy; vpravo změňte pořadí částí šipkami nahoru a dolů. K dispozici je datum doručení
YYYYMMDD nebo YYYY-MM-DD, čas HHMM nebo HH.MM, ID zprávy, příznak přijatá/odeslaná, ID vlastní datové schránky
a předmět v ASCII. Výchozí název je YYYY-MM-DD ID P predmet.zfo pro přijaté zprávy; odeslané používají O. Čas
není předvolen. Mezi částmi lze zvolit mezeru, spojovník nebo podtržítko. Náhled ukazuje sestavený název.
Všechny údaje se čtou z XML, nikdy z původního názvu. ID vlastní schránky je u přijaté zprávy ID příjemce, u
odeslané ID odesílatele. Datum a čas pocházejí z doručení zprávy (dmAcceptanceTime), v SEČ/SELČ. Zpráva bez
údaje potřebného pro vybranou část názvu se nepřejmenuje. Předmět se nejprve převede do ASCII a potom zkrátí,
bez výpustky, aby celý název včetně oddělovačů, kolizního čísla a přípony nepřekročil délku názvu karty v
předvolbách. Ostatní části se nekrátí. Kolize přidají [1], [2] atd. před příponu. Převést zpracuje ZFO ve
složce i všech podsložkách. Soubory se přejmenovávají průběžně a zůstávají ve svých složkách. Během práce
nelze měnit nastavení nástroje ani formulář zavřít. Po dokončení zůstane otevřený. Výběr částí, jejich pořadí,
oddělovač a poslední platná složka se pamatují. Duplicity musí mít shodné ID, směr a celý vlastní obsah zprávy
včetně příloh. Starší duplicity budou trvale odstraněny; zůstane kopie s nejnovějším podpisovým či archivním
razítkem v obálce. Před smazáním se obsah zamčených souborů znovu porovná. Podpisy se v tomto nástroji
neověřují a přílohy se nerozbalují. Nečitelné razítko zabrání automatickému smazání. Stavový řádek během práce
ukazuje aktuální cestu a po skončení výsledek. Soubory, které mezitím zmizí, změní se nebo nejdou zamknout, se
přeskočí; po zpracování ostatních se zobrazí varování.

## PODPISY

Prohlížeč místně kontroluje kryptografický podpis obálky CMS a tokenu časového razítka. Přejmenovací nástroj
pouze čte časy razítek a porovnává vlastní obsah zpráv; podpisy neověřuje. Neověřuje důvěryhodnost
certifikátů, jejich odvolání, vazbu razítka na zprávu ani dlouhodobou platnost podpisu.

## Sestavení

Otevřete ZfoViewer.slnx ve Visual Studiu 2026 nebo v jeho vývojářském příkazovém řádku spusťte:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projekt cílí na Windows Vista a novější, používá v145, Windows SDK 10.0, Unicode Win32, C++20 a staticky
připojenou běhovou knihovnu v Release. Varování překladače mají v obou konfiguracích úroveň 4 (`/W4`). Windows
XP není podporován. Výstupy jsou v kořeni řešení ve složce zvolené konfigurace.

Příprava prostředků zabalí dodanou knihovnu WebP. PackageRelease.ps1 vychází z existujícího postupu
podepisování a balení již sestaveného Release. Běžné sestavení nevytváří ZIP.

Aplikace má licenci MIT. Přiložená libwebp má vlastní licenci; viz [license.txt](../license.txt).
