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

ZFO Viewer les tékknesk ISDS skilaboð og kvittanir fyrir birtingu með Win32-viðmóti.

## SKRÁR OG FLIPAR

Veldu Skrá > Opna (Ctrl+O) eða Opna möppu, slepptu ZFO skrám í gluggann eða á forritatáknið eða sendu
skráarnöfn á skipanalínuna. Hver skilaboðafærsla fær eigin flipa. Ctrl+Tab og Ctrl+Shift+Tab skipta á milli
flipa. Ctrl+W eða miðsmellur lokar flipa. Skrá > Loka öllu lokar hverjum flipa. Skráarvalmyndin man eftir átta
nýlegum skrám. Skrá > Vista afrit sem vistar upprunalega ZFO óbreytt, þar á meðal umslag þess og viðhengi, og
heldur núverandi flipa opnum á upprunalegu skránni. Alt+F4 hættir forritinu.

## LESTUR SKILABOÐA

Skilaboðaskjárinn sýnir öll tiltæk lýsigögn, þar á meðal tóma reiti og viðbætur. Smelltu á nafn viðhengis til
að opna það í tengdu forriti þess, eða smelltu á Vista við hliðina á því til að vista afrit. Hægrismelltu á
texta, flipa eða stöðustikuna fyrir samsvarandi samhengisvalmynd.

Valkostir > Aðdráttur inn (Ctrl++), Aðdráttur út (Ctrl+-) og Raunveruleg stærð (100%) (Ctrl+0) breyta aðdrætti
fyrir skilaboð og XML-kóða. Flýtivísar styðja bæði aðallyklaborðið og tölutakkaborðið. Hver flipi heldur sínum
aðdrætti.

## XML-KÓÐI OG ÚTFLUTNINGUR

“Litaauðkenning” kveikir eða slekkur á litum virkrar sýnar. Stillingar skilaboða og XML eru óháðar. Valkostir
> Skoða XML-kóða (Ctrl+U) opnar sniðið XML í nýjum flipa. Þessi skipun er óvirk á XML-flipa. Endurtaka
skipunina velur fyrirliggjandi XML-flipa. Skrá > Flytja út (Ctrl+E) býður upp á ANSI, UTF-8, UTF-8 BOM, UTF-16
BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT
og DOCX krefjast ekki Office. XML-útflutningur notar sömu inndráttarstillingu og XML-flipinn.

## FINNA

“Finna” (Ctrl+F) leitar í virkum skilaboðum, XML, hjálp eða leyfi. F3 finnur næstu samsvörun, Shift+F3 þá
fyrri. Valkostir stýra há- og lágstöfum, stefnu, heilum orðum og línujöðrum. Reglulegar segðir nota ECMAScript
með marglínusamsvörun; þá eru sérvalkostir orða og línujaðra óvirkir. Val úr ferli endurheimtir einnig
leitarvalkosti.

## PRENTA

“Síðuuppsetning” stillir spássíur og prentun. “Prenta” (Ctrl+P) prentar virk skilaboð, XML, hjálp eða
leyfistexta.

## KJÖRSTILLINGAR

“Kjörstillingar” (Ctrl+G) býður 36 tungumál fyrir viðmót og hjálp. Við fyrstu ræsingu er tungumáli Windows
fylgt, annars er bandarísk enska notuð; handvirkt val er vistað. Letur skilaboða og XML-kóða er valið sitt í
hvoru lagi. Sjálfgefnu hnapparnir endurheimta kerfisletur skilaboða og Consolas 9 pt fyrir XML án þess að
breyta viðmóti, hjálp eða leyfi. Báðar litaauðkenningar eru virkar í upphafi; í skilaboðum eru aðeins
kaflafyrirsagnir litaðar. Sjálfgefnar lengdir heita eru 80 stafir á flipum og 40 í titli; leyfilegt bil er
8–255. Lokun með tvísmelli, mörg eintök og mjúk skrunun eru óvirk í upphafi. “Mundu síðast opnuðu skrár” er
einnig óvirkt. Ef það er virkjað endurheimtir næsta ræsing án skráarviðfanga skilaboðin sem voru opin þegar
hætt var; skrám sem vantar er sleppt. Nýlegar skrár eru skráðar óháð þessu og hreinsun listans tekur strax
gildi. Í lagi og “Nota” vista breytingar; “Hætta við” afturkallar breytingar frá síðustu staðfestingu.

## VERKFÆRI

“Verkfæri” > “Endurnefna og fjarlægja afrit” opnar tólið. Veldu möppu og færðu nafnshluta í hægri listann með
örvum eða tvísmelli; upp og niður breyta röðinni. Hlutar: Birtingardagur (YYYYMMDD); Birtingardagur
(YYYY-MM-DD); Birtingartími (HHMM); Birtingartími (HH.MM); Skilaboðakenni; Tekið á móti / sent (T/S); ID
gagnahólfsins míns; Efni (ASCII). Upphaflegt val: Birtingardagur (YYYY-MM-DD); Skilaboðakenni; Tekið á móti /
sent; Efni (ASCII); tími er ekki valinn. Aðgreinar: Bil; Bandstrik; Undirstrik. Forskoðun sýnir heitið.

Gögnin koma úr XML, aldrei úr gamla heitinu. Eigið gagnahólf er hólf viðtakanda fyrir móttekin skilaboð og
sendanda fyrir send skilaboð. Dagur og tími nota dmAcceptanceTime í CET/CEST, ekki komu í hólfið. Ef
nauðsynleg gögn vantar er heitinu ekki breytt. Fyrst er efnislínunni breytt í ASCII; síðan er aðeins hún stytt
án úrfellingarpunkta svo allt heitið með aðgreinum, númeri og viðskeyti rúmist innan hámarkslengdar
flipanafns. Við árekstur bætist [1], [2] o.s.frv.

“Umbreyta” fer einnig yfir undirmöppur og endurnefnir ZFO-skrár jafnóðum á upprunalegum stað. Stöðustikan
sýnir núverandi slóð og síðan niðurstöðu. Stillingar og lokun eru læst meðan unnið er; glugginn helst opinn á
eftir. Val, röð og aðgreinir eru vistuð. Mappan vistast aðeins ef textinn breytist og hún er til.

Tvítekningar verða að hafa sama auðkenni, stefnu og allt innihald með viðhengjum. Eldri eintökum verður eytt
varanlega; eintakið með nýjasta undirskriftar- eða safntímastimpli CMS-umslagsins helst. Allt innihaldið er
borið saman aftur með skrárnar læstar áður en eytt er. Tólið staðfestir ekki undirskriftir og afkóðar ekki
viðhengi. Ólæsilegir tímastimplar hindra sjálfvirka eyðingu. Skrám sem hverfa, breytast eða ekki er hægt að
læsa er sleppt; viðvörun birtist eftir vinnslu hinna.

## UNDIRSKRIFTIR

Forritið athugar dulritunarundirskriftir CMS-umslagsins og tímastimpiltákna án nettengingar.
Endurnefningartólið ber saman innihald og les tímastimpla án þess að staðfesta undirskriftir. Traust vottorða,
afturköllun þeirra, tenging tímastimpils við skilaboðin og langtímagildi undirskriftarinnar eru ekki staðfest.

## Smíði

Opnaðu ZfoViewer.slnx í Visual Studio 2026 eða notaðu skipanalínu fyrir forritara:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Verkefnið notar v145, Windows SDK 10.0, Unicode Win32 og C++20. Það styður Windows Vista og nýrri útgáfur, en
ekki Windows XP. Í Release-stillingunni er C++-keyrslusafnið statískt tengt. Viðvaranir þýðandans eru á stigi
4 (`/W4`) í báðum stillingum. Úttak er vistað í undirmöppu í rót lausnarinnar sem ber nafn valinnar
stillingar.

Við undirbúning tilfanga er meðfylgjandi WebP DLL þjappað. PackageRelease.ps1 notar fyrirliggjandi verkferli
fyrir undirritun og pökkun og vinnur með Release-keyrsluskrá sem þegar hefur verið smíðuð. Pökkun og
undirritun eru aðskildar aðgerðir; venjuleg smíði býr ekki til ZIP-skrá.

Forritið er gefið út með MIT-leyfi. Meðfylgjandi libwebp notar eigið leyfi; sjá [license.txt](../license.txt).
