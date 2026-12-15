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

ZFO Viewer lukee tšekkiläisiä ISDS-viestejä ja tiedoksiantokuittauksia Win32-käyttöliittymässä.

## TIEDOSTOT JA VÄLILEHTEET

Valitse Tiedosto > Avaa (Ctrl+O) tai Avaa kansio, pudota ZFO-tiedostot ikkunaan tai sovelluskuvakkeeseen tai
välitä tiedostonimet komentoriville. Jokaisella viestillä on oma välilehti. Ctrl+Tab ja Ctrl+Shift+Tab
vaihtavat välilehteä. Ctrl+W tai keskinapsautus sulkee välilehden. Tiedosto > Sulje kaikki sulkee kaikki
välilehdet. Tiedosto-valikko muistaa kahdeksan viimeisintä tiedostoa. Tiedosto > Tallenna kopio nimellä
tallentaa alkuperäisen ZFO:n muuttumattomana, mukaan lukien sen kirjekuoren ja liitteet, ja pitää nykyisen
välilehden auki alkuperäisessä tiedostossa. Alt+F4 sulkee sovelluksen.

## VIESTIEN LUKEMINEN

Viestinäkymässä näkyvät kaikki saatavilla olevat metatiedot, mukaan lukien tyhjät kentät ja laajennukset.
Napsauta liitteen nimeä avataksesi sen siihen liittyvässä sovelluksessa tai napsauta sen vieressä Tallenna
tallentaaksesi kopion. Napsauta hiiren kakkospainikkeella tekstiä, välilehteä tai tilapalkkia vastaavan
kontekstivalikon kohdalla.

Asetukset > Lähennä (Ctrl++), Loitonna (Ctrl+-) ja Todellinen koko (100 %) (Ctrl+0) muuttavat viestien ja
XML-lähteen zoomausta. Pikanäppäimet tukevat sekä päänäppäimistöä että numeronäppäimistöä. Jokainen välilehti
säilyttää oman zoomauksensa.

## XML-LÄHDE JA VIENTI

“Värikorostus” ottaa nykyisen näkymän värit käyttöön tai pois käytöstä. Viestin ja XML:n asetukset ovat
erilliset. Asetukset > Näytä XML-lähde (Ctrl+U) avaa muotoillun XML:n uuteen välilehteen. Tämä komento on
poistettu käytöstä lähdevälilehdellä. Komennon toistaminen valitsee olemassa olevan lähdevälilehden. Tiedosto
> Vie (Ctrl+E) tarjoaa ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict,
XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT ja DOCX eivät vaadi Officea. XML-vienti käyttää samaa
sisennystä kuin lähdenäkymä.

## ETSI

“Etsi” (Ctrl+F) etsii aktiivisesta viestistä, XML:stä, ohjeesta tai lisenssistä. F3 etsii seuraavan osuman,
Shift+F3 edellisen. Asetukset määräävät kirjainkoon, suunnan, kokonaiset sanat ja rivirajat. Säännölliset
lausekkeet käyttävät ECMAScriptiä monirivisellä vastaavuudella; erilliset sana- ja riviraja-asetukset eivät
silloin ole käytettävissä. Historiasta tehty valinta palauttaa myös hakuasetukset.

## TULOSTA

“Sivun asetukset” määrittää reunukset ja tulostusasetukset. “Tulosta” (Ctrl+P) tulostaa aktiivisen viestin,
XML:n, ohjeen tai lisenssitekstin.

## ASETUKSET

“Asetukset” (Ctrl+G) tarjoaa 36 käyttöliittymän ja ohjeen kieltä. Ensimmäinen käynnistys käyttää Windowsin
näyttökieltä tai tarvittaessa amerikanenglantia; oma kielivalinta tallennetaan. Viestin ja XML-lähteen fontit
valitaan erikseen. Oletuspainikkeet palauttavat järjestelmän viestifontin ja XML:n Consolas 9 pt -fontin
muuttamatta käyttöliittymän, ohjeen tai lisenssin fontteja. Molemmat värikorostukset ovat oletuksena käytössä;
viesteissä väritetään vain osioiden otsikot. Nimien oletuspituudet ovat välilehdillä 80 ja ikkunan otsikossa
40 merkkiä; sallittu alue on 8–255. Sulkeminen kaksoisnapsautuksella, useat esiintymät ja tasainen vieritys
ovat oletuksena poissa käytöstä. Myös “Muista viimeksi avatut tiedostot” on poissa käytöstä. Kun se otetaan
käyttöön, seuraava käynnistys ilman tiedostoargumentteja palauttaa suljettaessa avoinna olleet viestit;
puuttuvat tiedostot ohitetaan. Viimeisimpien tiedostojen luettelo toimii erikseen, ja sen tyhjentäminen
vaikuttaa heti. OK ja “Käytä” tallentavat muutokset; “Peruuta” hylkää viimeisen käyttöönoton jälkeiset
muutokset.

## TYÖKALUT

“Työkalut” > “Nimeä uudelleen ja poista kaksoiskappaleet” avaa työkalun. Valitse kansio ja siirrä nimiosat
oikealle nuolilla tai kaksoisnapsautuksella; ylös ja alas muuttavat järjestystä. Osat: Tiedoksiantopäivä
(YYYYMMDD); Tiedoksiantopäivä (YYYY-MM-DD); Tiedoksiantoaika (HHMM); Tiedoksiantoaika (HH.MM); Viestin tunnus;
Vastaanotettu / lähetetty (V/L); Oman tietolaatikon ID; Aihe (ASCII). Oletusvalinta: Tiedoksiantopäivä
(YYYY-MM-DD); Viestin tunnus; Vastaanotettu / lähetetty; Aihe (ASCII); kellonaikaa ei ole valittu. Erottimet:
Välilyönti; Yhdysmerkki; Alaviiva. Esikatselu näyttää nimen.

Tiedot tulevat XML:stä, eivät vanhasta nimestä. Oma tietolaatikko on vastaanottajan laatikko saapuneissa
viesteissä ja lähettäjän laatikko lähetetyissä. Päivä ja aika perustuvat kenttään dmAcceptanceTime
CET/CEST-ajassa, eivät saapumiseen laatikkoon. Tarvittavan tiedon puuttuessa nimeä ei muuteta. Ensin aihe
muunnetaan ASCII-muotoon; sitten vain aihe katkaistaan ilman kolmea pistettä, jotta koko nimi erottimineen,
numeroineen ja päätteineen mahtuu välilehtinimen pituusrajaan. Nimiristiriidat lisäävät [1], [2] jne.

“Muunna” käsittelee myös alikansiot ja muuttaa ZFO-tiedostojen nimet vaiheittain alkuperäisissä kansioissa.
Tilarivi näyttää nykyisen polun ja lopuksi tuloksen. Asetuksia ja sulkemista ei voi käyttää työn aikana;
lomake jää sen jälkeen auki. Valinta, järjestys ja erotin muistetaan. Kansio tallennetaan vain, jos teksti
muuttuu ja kansio on olemassa.

Kaksoiskappaleilla on oltava sama ID, suunta ja koko sisältö liitteineen. Vanhat kaksoiskappaleet poistetaan
pysyvästi; CMS-kuoren uusimman allekirjoitus- tai arkistoaikaleiman sisältävä kopio säilyy. Koko sisältöä
verrataan uudelleen lukituista tiedostoista ennen poistoa. Työkalu ei tarkista allekirjoituksia eikä pura
liitteitä. Lukukelvottomat aikaleimat estävät automaattisen poiston. Kadonneet tai muuttuneet tiedostot sekä
tiedostot, joita ei voi lukita, ohitetaan; varoitus näytetään muiden käsittelyn jälkeen.

## ALLEKIRJOITUKSET

Katseluohjelma tarkistaa CMS-kuoren ja aikaleimatunnisteiden kryptografiset allekirjoitukset ilman
verkkoyhteyttä. Uudelleennimeämistyökalu vertaa sisältöä ja lukee aikaleimoja tarkistamatta allekirjoituksia.
Varmenteiden luotettavuutta, peruuttamista, aikaleiman sidontaa viestiin ja allekirjoituksen pitkäaikaista
kelvollisuutta ei tarkisteta.

## Kääntäminen

Avaa ZfoViewer.slnx Visual Studio 2026:ssa tai käytä kehittäjän komentokehotetta:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projektin kohteena on Windows Vista ja uudemmat, joissa käytetään v145:tä, Windows SDK 10.0:aa, Unicode
Win32:ta, C++20:tä ja staattisesti linkitettyä C++-ajoympäristöä Release-kokoonpanossa. Kääntäjän varoitukset
käyttävät tasoa 4 (`/W4`) molemmissa kokoonpanoissa. Windows XP:tä ei tueta. Käännöstulokset tallennetaan
ratkaisun juurihakemistoon valitun kokoonpanon mukaiseen alihakemistoon.

Resurssien valmisteluvaihe pakkaa mukana toimitetun WebP DLL:n. PackageRelease.ps1 perustuu olemassa olevaan
allekirjoitus- ja pakkaustyönkulkuun ja toimii jo käännetylle Release-suoritustiedostolle. Pakkaaminen ja
allekirjoittaminen ovat erillisiä käyttäjän toimia; tavallinen kääntäminen ei luo ZIP-tiedostoa.

Sovellus on MIT-lisensoitu. Mukana toimitettava libwebp käyttää omaa lisenssiään; katso
[license.txt](../license.txt).
