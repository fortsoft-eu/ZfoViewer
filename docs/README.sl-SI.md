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

ZFO Viewer odpira sporočila češkega sistema ISDS in potrdila o vročitvi v obliki ZFO.

## DATOTEKE IN ZAVIHKI

Datoteke odprite z Datoteka > Odpri (Ctrl+O), z ukazom Odpri mapo, s povlekom v okno ali na ikono programa
oziroma s potmi v ukazni vrstici. Vsako sporočilo ima svoj zavihek. Ponovno odpiranje iste datoteke izbere že
odprti zavihek. Ctrl+Tab in Ctrl+Shift+Tab preklapljata zavihke; Ctrl+W ali klik s srednjo tipko miške zapre
zavihek. Zapri vse zapre vse zavihke. Meni Datoteka hrani osem nedavnih datotek. Shrani kopijo kot shrani
izvirni ZFO brez sprememb, skupaj z ovojnico in prilogami. Trenutni zavihek ostane povezan z izvirno datoteko.

## BRANJE SPOROČIL

Prikaz vključuje metapodatke XML, tudi prazna polja, atribute in razširitve. Datumi in časi sledijo izbranemu
jeziku. Čas je srednjeevropski z upoštevanjem poletnega časa (CET/CEST). Izvorna koda XML in izvoz XML
ohranita izvirne sekunde, dele sekunde in odmik časovnega pasu. Kliknite ime priloge, da jo odprete s
povezanim programom, ali povezavo Shrani, da shranite kopijo. Priročni meni zavihka omogoča kopiranje imena
ali celotne poti, prikaz datoteke v mapi in zapiranje zavihka. Vrstica stanja kaže trenutno pot; njeno
besedilo lahko kopirate iz priročnega menija.

Možnosti vsebujejo Povečaj (Ctrl++), Pomanjšaj (Ctrl+-) in Dejanska velikost (100%) (Ctrl+0). Delujeta glavna
in številska tipkovnica. Vsak zavihek ohrani svojo povečavo. Barvno označevanje vklopi ali izklopi barve
trenutnega sporočila ali izvorne kode XML. Nastavitvi sta neodvisni. Izvorna koda XML (Ctrl+U) odpre oblikovan
XML v novem zavihku. Ponovitev ukaza izbere že odprti izvorni zavihek. V samem zavihku XML ta ukaz ni na
voljo.

## ISKANJE, IZVOZ IN TISKANJE

Urejanje > Najdi (Ctrl+F) išče v trenutnem sporočilu, XML, pomoči ali besedilu licence. F3 najde naslednji
zadetek, Shift+F3 pa prejšnjega. Iskanje lahko razlikuje velike in male črke, poteka nazaj, išče samo cele
besede ali zadetke na začetku in koncu vrstice. Regularni izrazi uporabljajo skladnjo ECMAScript z
večvrstičnim ujemanjem. V tem načinu so ločene možnosti za cele besede in robove vrstic onemogočene. Izbira
preteklega iskanja obnovi tudi njegove možnosti. Zgodovina se hrani samo do izhoda iz programa.

Datoteka > Izvozi (Ctrl+E) ponuja ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML
4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT in DOCX ne potrebujeta nameščenega Officea.
Izvoz upošteva izbrane pisave in barvno označevanje. Izvoz XML uporablja enako oblikovanje kot prikaz izvorne
kode XML. Priprava strani določa robove in nastavitve tiskanja. Natisni (Ctrl+P) natisne trenutno besedilo,
tudi pomoč ali licenco. Windows 11 uporablja sodobno pogovorno okno za tiskanje, starejši sistemi pa klasično.
Dolge vrstice se prelomijo, vsebina pa se razdeli na strani.

## NASTAVITVE

Možnosti > Nastavitve (Ctrl+G) ponujajo 36 jezikov vmesnika in pomoči. Prvi zagon sledi jeziku vmesnika
Windows; če ni podprt, se uporabi ameriška angleščina. Ročna izbira jezika se shrani. Pisavi sporočila in
izvorne kode XML se izbirata ločeno. Privzeti vrednosti sta sistemska pisava sporočil in Consolas 9 pt za XML.
Ti izbiri ne spreminjata pisave vmesnika, pomoči ali licence. Obe barvni označevanji sta privzeto vključeni.

Privzeta dolžina imena zavihka je 80, imena v naslovu okna pa 40; dovoljen razpon je 8–255. Dolga imena
zavihkov in naslova se skrajšajo s tropičjem na sredini, pri čemer se ohrani končnica. Vključite lahko
zapiranje zavihkov z dvoklikom, več primerkov programa in gladko drsenje. Te tri možnosti so privzeto
izključene. Če deluje en primerek, mu poznejši zagoni predajo datoteke. Čiščenje seznama nedavnih datotek
začne veljati takoj, tudi če pozneje prekličete nastavitve.

Zapomni si nazadnje odprte datoteke je privzeto izključeno. Če možnost vključite, se ob izhodu shranijo poti
odprtih sporočil. Naslednji zagon brez navedenih datotek obnovi te zavihke; manjkajoče datoteke se preskočijo.
Seznam nedavnih datotek se vodi neodvisno od te možnosti. V redu in Uporabi shranita spremembe; Prekliči
zavrže spremembe od zadnje uporabe.

## PREIMENOVANJE IN ODSTRANJEVANJE DVOJNIKOV

V meniju orodij odprite Preimenuj in odstrani dvojnike. Izberite mapo ter s puščicami ali dvoklikom prenesite
želene dele imena na desni seznam. Puščici gor in dol spreminjata njihov vrstni red. Na voljo so datum
vročitve YYYYMMDD ali YYYY-MM-DD, čas HHMM ali HH.MM, ID sporočila, oznaka prejetega ali poslanega sporočila,
ID vašega podatkovnega predala in zadeva v ASCII. Privzeto so izbrani datum z vezaji, ID, smer in zadeva; čas
ni izbran. P označuje prejeto, O pa poslano sporočilo. Dele lahko ločuje presledek, vezaj ali podčrtaj.
Predogled kaže končno ime.

Vsi podatki izvirajo iz XML in ne iz starega imena. Vaš predal je predal prejemnika pri prejetih sporočilih in
pošiljatelja pri poslanih. Datum in čas izhajata iz dmAcceptanceTime, pretvorjenega v CET/CEST. Čas dostave v
predal dmDeliveryTime ne nadomesti časa vročitve. Če podatek za izbrani del manjka, se datoteka ne preimenuje.
Najprej se celotna zadeva pretvori v ASCII. Nato se samo zadeva skrajša brez tropičja, tako da celotno ime z
ločili, številko ob podvajanju in končnico ustreza dolžini imena zavihka v nastavitvah (privzeto 80). Ob
enakih imenih se pred končnico doda [1], [2] in tako naprej. Obstoječe datoteke se ne prepišejo.

Pretvori obdela datoteke ZFO v izbrani mapi in vseh podmapah. Datoteke se preimenujejo sproti in ostanejo v
svojih mapah. Vrstica stanja med delom kaže trenutno pot, na koncu pa rezultat. Nastavitve in zapiranje
obrazca so med obdelavo onemogočeni; obrazec nato ostane odprt. Izbrani deli, vrstni red in ločilo se
shranijo. Mapa se shrani samo, če se njeno besedilo spremeni in mapa obstaja. Nespremenjena shranjena pot
ostane ohranjena tudi, če je bila mapa že izbrisana.

Dvojniki morajo imeti isti ID, smer in celotno vsebino sporočila, vključno s prilogami. Starejši dvojniki bodo
trajno izbrisani; ostane kopija z najnovejšim časovnim žigom podpisa ali arhiva v ovojnici. Pred brisanjem se
celotna vsebina znova primerja ob zaklenjenih datotekah. Orodje ne preverja podpisov in ne dekodira prilog.
Neberljivi časovni žigi preprečijo samodejno brisanje. Isti ID ob različni vsebini ne pomeni dvojnika.
Datoteke, ki izginejo, se spremenijo ali jih ni mogoče zakleniti, se preskočijo. Po obdelavi preostalih
datotek se prikaže opozorilo z napakami. Vsebina ohranjenih datotek ZFO ostane nespremenjena.

## PODPISI IN OMEJITVE

Pregledovalnik brez omrežja preverja kriptografske podpise ovojnice in žetonov časovnih žigov. Zaupanja v
potrdila, preklica, vezave žiga na sporočilo in dolgoročne veljavnosti podpisa ne preverja. Orodje za
preimenovanje ne preverja podpisov. Zunanje priloge in stari obrazci Software602 niso podprti.

## Gradnja in licenca

Odprite ZfoViewer.slnx v Visual Studio 2026 ali zaženite v Developer Command Prompt:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Uporabljajo se v145, Windows SDK 10.0, Unicode Win32 in C++20. Podprti so Windows Vista in novejši sistemi.
Release uporablja statično povezano izvajalno okolje; rezultat je v mapi Release. Običajna gradnja ne ustvari
ZIP in ne podpiše programa. Program uporablja licenco MIT; libwebp ima svojo licenco. Glejte
[license.txt](../license.txt).
