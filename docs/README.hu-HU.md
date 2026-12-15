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

A ZFO Viewer natív Win32 felületen olvassa be a cseh ISDS üzeneteket és kézbesítési bizonylatokat.

## FÁJLOK ÉS FÜLEK

Válassza a Fájl > Megnyitás (Ctrl+O) vagy a Mappa megnyitása lehetőséget, dobja a ZFO fájlokat az ablakba vagy
az alkalmazás ikonjára, vagy adja meg a fájlneveket a parancssorban. Minden üzenetnek saját lapja van. A
Ctrl+Tab és Ctrl+Shift+Tab vált a fülek között. Ctrl+W vagy a középső kattintás bezárja a lapot. Fájl > Összes
bezárása bezár minden lapot. A Fájl menü nyolc legutóbbi fájlt tárol. A Fájl > Másolat mentése másként parancs
az eredeti ZFO-t változatlanul menti, beleértve a borítékot és a mellékleteket, és nyitva tartja az eredeti
fájl aktuális lapját. Az Alt+F4 kilép az alkalmazásból.

## ÜZENETEK OLVASÁSA

Az üzenetnézet megjeleníti az összes elérhető metaadatot, beleértve az üres mezőket és a bővítményeket is.
Kattintson egy melléklet nevére, hogy megnyissa a kapcsolódó alkalmazásban, vagy kattintson a mellette lévő
Mentés gombra egy másolat mentéséhez. A megfelelő helyi menü megnyitásához kattintson a jobb gombbal a
szövegre, egy fülre vagy az állapotsorra.

Beállítások > Nagyítás (Ctrl++), Kicsinyítés (Ctrl+-) és Tényleges méret (100%) (Ctrl+0) módosítja az üzenetek
és az XML-forrás nagyítását. A gyorsbillentyűk a fő billentyűzetet és a numerikus billentyűzetet is
támogatják. Mindegyik lap megtartja a saját nagyítását.

## XML FORRÁS ÉS EXPORT

A “Színes kiemelés” az aktív nézet színeit kapcsolja. Az üzenet és az XML beállításai függetlenek. Beállítások
> XML-forrás megtekintése (Ctrl+U) új lapon nyitja meg a formázott XML-t. Ez a parancs le van tiltva a forrás
lapon. A parancs megismétlése a meglévő forráslapot választja ki. Fájl > Exportálás (Ctrl+E) ANSI, UTF-8,
UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG,
PNG, TIFF, WebP. Az ODT és a DOCX nem igényel Office-t. Az XML-exportálás ugyanazt a behúzást használja, mint
a forrásnézet.

## KERESÉS

A “Keresés” (Ctrl+F) az aktív üzenetben, XML-ben, súgóban vagy licencben keres. Az F3 a következő, a Shift+F3
az előző találatot keresi. A beállítások a kis- és nagybetűt, irányt, teljes szavakat és sorhatárokat
szabályozzák. A reguláris kifejezések többsoros ECMAScript-illesztést használnak; ilyenkor a külön szó- és
sorhatárbeállítások tiltottak. Az előzmény kiválasztása a keresési beállításait is visszaállítja.

## NYOMTATÁS

Az “Oldalbeállítás” a margókat és nyomtatási beállításokat adja meg. A “Nyomtatás” (Ctrl+P) az aktív üzenetet,
XML-t, súgót vagy licencszöveget nyomtatja.

## BEÁLLÍTÁSOK

A “Beállítások” (Ctrl+G) 36 nyelvet kínál a felülethez és a súgóhoz. Az első indítás a Windows megjelenítési
nyelvét használja, ennek hiányában az amerikai angolt; a kézi választást megjegyzi. Az üzenet és az XML
betűtípusa külön választható. Az alapérték gombok visszaállítják a rendszer üzenet-betűtípusát és az XML-hez a
Consolas 9 pt betűtípust, a felület, a súgó és a licenc módosítása nélkül. Mindkét színezés kezdetben
bekapcsolt; az üzenetben csak a szakaszcímek színesek. Az alapértelmezett névhossz a füleken 80, az
ablakcímben 40 karakter; 8–255 engedélyezett. A dupla kattintásos bezárás, több példány és finom görgetés
kezdetben kikapcsolt. A “Legutóbb megnyitott fájlok megjegyzése” is kikapcsolt. Bekapcsolva a következő,
fájlargumentum nélküli indítás visszaállítja a kilépéskor nyitott üzeneteket; a hiányzó fájlokat kihagyja. A
legutóbbi fájlok listája ettől a beállítástól független. A «Törlés» gomb azonnal törli a listát. Az OK és az
“Alkalmaz” menti a változtatásokat; a “Mégse” elveti az utolsó alkalmazás óta végzett módosításokat.

## ESZKÖZÖK

A “Eszközök” > “Fájlok átnevezése és másodpéldányok eltávolítása” megnyitja az eszközt. Válasszon mappát, és
nyilakkal vagy dupla kattintással tegye a névrészeket a jobb listába; a fel és le nyíl a sorrendet módosítja.
Részek: Kézbesítés dátuma (YYYYMMDD); Kézbesítés dátuma (YYYY-MM-DD); Kézbesítés időpontja (HHMM); Kézbesítés
időpontja (HH.MM); Üzenetazonosító; Fogadva / elküldve (F/E); Saját adatpostafiók ID-je; Tárgy (ASCII).
Kezdeti választás: Kézbesítés dátuma (YYYY-MM-DD); Üzenetazonosító; Fogadva / elküldve; Tárgy (ASCII); az idő
nincs kiválasztva. Elválasztók: Szóköz; Kötőjel; Aláhúzásjel. Az előnézet mutatja a nevet.

Az adatok az XML-ből származnak, nem a régi névből. Saját postafiók a beérkezett üzenetnél a címzetté,
elküldöttnél a feladóé. A dátum és idő a dmAcceptanceTime mezőt használja CET/CEST időben, nem a postafiókba
érkezést. Hiányzó szükséges adat esetén nincs átnevezés. Először a tárgy ASCII-vá alakul; utána csak a tárgy
rövidül három pont nélkül, hogy a teljes név elválasztókkal, számmal és kiterjesztéssel beleférjen a fülnevek
hosszkorlátjába. Névütközéskor [1], [2] stb. kerül hozzá.

Az “Átalakítás” az almappákat is feldolgozza, és folyamatosan átnevezi a ZFO-fájlokat eredeti helyükön. Az
állapotsor az aktuális utat, majd az eredményt mutatja. Munka közben a beállítás és a bezárás tiltott; az
űrlap utána nyitva marad. A választás, sorrend és elválasztó megmarad. A mappa csak megváltozott szöveg és
létező mappa esetén mentődik.

A másolatok ID-jének, irányának és teljes tartalmának a mellékletekkel együtt egyeznie kell. A régebbiek
végleg törlődnek; a CMS-boríték legújabb aláírási vagy archiválási időbélyegzőjét tartalmazó példány marad
meg. Törlés előtt zárolt fájlokon ismét összehasonlítja a teljes tartalmat. Nem ellenőriz aláírásokat és nem
dekódol mellékleteket. Olvashatatlan időbélyegző esetén nincs automatikus törlés. Az eltűnt, módosult vagy nem
zárolható fájlokat kihagyja; a többi után figyelmeztet.

## ALÁÍRÁSOK

A program offline ellenőrzi a CMS-boríték és az időbélyegtokenek kriptográfiai aláírásait. Az átnevező eszköz
összehasonlítja a tartalmat és beolvassa az időbélyegeket, de nem ellenőrzi az aláírásokat. A tanúsítványok
megbízhatóságát, visszavonását, az időbélyeg üzenethez kötését és az aláírás hosszú távú érvényességét nem
vizsgálja.

## Fordítás

Nyissa meg a ZfoViewer.slnx fájlt a Visual Studio 2026-ban, vagy használja a fejlesztői parancssort:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

A projekt a Windows Vista és újabb verzióit célozza meg, v145, Windows SDK 10.0, Unicode Win32, C++20,
valamint statikusan csatolt C++ futtatókörnyezettel a Release konfigurációban. A fordítói figyelmeztetések
mindkét konfigurációban a 4-es (`/W4`) szintet használják. A Windows XP nem támogatott. A fordítás eredményei
a megoldás gyökérkönyvtárába kerülnek, a kiválasztott konfigurációnév alatt.

Az erőforrás-előkészítési lépés a mellékelt WebP DLL-t csomagolja. A PackageRelease.ps1 a meglévő aláírási és
csomagolási munkafolyamaton alapul, és egy már lefordított Release végrehajtható fájlon működik. A csomagolás
és az aláírás külön felhasználói műveletek; egy szokásos fordítás nem hoz létre ZIP-et.

Az alkalmazás MIT-licenccel rendelkezik. A mellékelt libwebp saját licencet használ; lásd:
[license.txt](../license.txt).
