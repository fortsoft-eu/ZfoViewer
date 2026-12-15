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

ZFO Viewer citește mesajele cehe ISDS și confirmările de comunicare într-o interfață Win32 nativă.

## FIȘIERE ȘI FILE

Alegeți Fișier > Deschide (Ctrl+O) sau Deschide folderul, plasați fișierele ZFO în fereastră sau pe pictograma
aplicației sau transmiteți numele fișierelor pe linia de comandă. Fiecare mesaj are propria filă. Ctrl+Tab și
Ctrl+Shift+Tab schimbă fila. Ctrl+W sau un clic mijlociu închide o filă. Fișier > Închide tot închide toate
filele. Meniul Fișier reține opt fișiere recente. Fișier > Salvați o copie ca salvează ZFO original
neschimbat, inclusiv plicul și atașamentele sale, și menține fila curentă deschisă pe fișierul original.
Alt+F4 iese din aplicație.

## CITIREA MESAJELOR

Vizualizarea mesajului afișează toate metadatele disponibile, inclusiv câmpurile și extensiile goale. Faceți
clic pe numele unui atașament pentru a-l deschide în aplicația asociată sau faceți clic pe Salvare lângă
acesta pentru a salva o copie. Faceți clic dreapta pe text, pe o filă sau pe bara de stare pentru meniul
contextual corespunzător.

Opțiuni > Mărește (Ctrl++), Micșorează (Ctrl+-) și Dimensiunea reală (100%) (Ctrl+0) modifică mărirea pentru
mesaje și sursa XML. Comenzile rapide acceptă atât tastatura principală, cât și tastatura numerică. Fiecare
filă își păstrează propriul zoom.

## SURSA XML ȘI EXPORT

“Evidențiere prin culori” activează sau dezactivează culorile vizualizării active. Setările mesajului și ale
XML sunt independente. Opțiuni > Vizualizați sursa XML (Ctrl+U) deschide XML formatat într-o filă nouă.
Această comandă este dezactivată într-o filă sursă. Repetarea comenzii selectează fila sursă existentă. Fișier
> Exportă (Ctrl+E) oferă ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01
Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT și DOCX nu necesită Office. Exportul XML
utilizează aceeași indentare ca și vizualizarea sursă.

## GĂSIRE

“Găsire” (Ctrl+F) caută în mesajul activ, XML, ajutor sau licență. F3 găsește potrivirea următoare, Shift+F3
pe cea precedentă. Opțiunile stabilesc majusculele, direcția, cuvintele întregi și limitele de linie.
Expresiile regulate folosesc ECMAScript cu potrivire multilinie; opțiunile separate de cuvinte și limite de
linie sunt atunci dezactivate. Alegerea din istoric restaurează și opțiunile căutării.

## IMPRIMARE

“Configurare pagină” stabilește marginile și setările de tipărire. “Imprimare” (Ctrl+P) tipărește mesajul
activ, XML, ajutorul sau textul licenței.

## PREFERINȚE

“Preferințe” (Ctrl+G) oferă 36 de limbi pentru interfață și ajutor. Prima pornire folosește limba de afișare
Windows sau engleza americană dacă aceasta nu este acceptată; alegerea manuală este memorată. Fonturile
mesajului și ale sursei XML se aleg separat. Butoanele pentru valorile implicite restabilesc fontul de mesaje
al sistemului și Consolas 9 pt pentru XML, fără a schimba interfața, ajutorul sau licența. Ambele evidențieri
sunt active inițial; în mesaje se colorează doar titlurile secțiunilor. Lungimile implicite sunt 80 de
caractere în file și 40 în titlu; sunt permise valori între 8 și 255. Închiderea prin dublu clic, instanțele
multiple și derularea lină sunt dezactivate inițial. Și “Reține ultimele fișiere deschise” este dezactivată.
Activarea restaurează mesajele deschise la ieșire la următoarea pornire fără argumente de fișier; fișierele
lipsă sunt omise. Lista fișierelor recente este independentă de această opțiune. Butonul «Șterge» golește
lista imediat. OK și “Aplică” salvează modificările; “Anulare” le anulează pe cele de după ultima aplicare.

## INSTRUMENTE

“Instrumente” > “Redenumiți și eliminați duplicatele” deschide instrumentul. Alegeți un folder și mutați
părțile numelui în lista din dreapta cu săgețile sau prin dublu clic; sus și jos schimbă ordinea. Părți: Data
comunicării (YYYYMMDD); Data comunicării (YYYY-MM-DD); Ora comunicării (HHMM); Ora comunicării (HH.MM); ID
mesaj; Primit/trimis (P/T); ID-ul căsuței mele de date; Subiect (ASCII). Selecție inițială: Data comunicării
(YYYY-MM-DD); ID mesaj; Primit/trimis; Subiect (ASCII); ora nu este selectată. Separatoare: Spațiu; Cratimă;
Linie de subliniere. Previzualizarea arată numele.

Datele provin din XML, niciodată din numele vechi. Căsuța proprie este a destinatarului pentru mesajele
primite și a expeditorului pentru cele trimise. Data și ora folosesc dmAcceptanceTime în CET/CEST, nu
depunerea în căsuță. Lipsa datelor necesare împiedică redenumirea. Mai întâi subiectul se convertește în
ASCII; apoi se scurtează doar subiectul, fără puncte de suspensie, astfel încât numele complet cu separatoare,
număr și extensie să respecte lungimea numelui filei. Coliziunile primesc [1], [2] etc.

“Convertește” prelucrează și subfolderele și redenumește progresiv ZFO în locul inițial. Bara de stare arată
calea curentă și apoi rezultatul. Setările și închiderea sunt blocate în timpul lucrului; formularul rămâne
deschis după aceea. Selecția, ordinea și separatorul sunt memorate. Folderul se salvează numai dacă textul s-a
schimbat și folderul există.

Duplicatele trebuie să aibă același ID, sens și conținut complet, inclusiv atașamentele. Cele vechi vor fi
șterse definitiv; rămâne copia cu cea mai recentă marcă temporală a semnăturii sau arhivei din plicul CMS.
Înainte de ștergere, întregul conținut se compară din nou cu fișierele blocate. Instrumentul nu verifică
semnături și nu decodează atașamente. Mărcile ilizibile împiedică ștergerea automată. Fișierele dispărute,
modificate sau imposibil de blocat sunt omise; avertizarea apare după prelucrarea celorlalte.

## SEMNĂTURI

Programul verifică offline semnăturile criptografice ale plicului CMS și ale tokenurilor de marcă temporală.
Instrumentul de redenumire compară conținutul și citește mărcile temporale fără a verifica semnăturile.
Încrederea în certificate, revocarea lor, legătura mărcii temporale cu mesajul și valabilitatea pe termen lung
a semnăturii nu sunt verificate.

## Compilare

Deschideți ZfoViewer.slnx în Visual Studio 2026 sau utilizați un prompt de comandă pentru dezvoltatori:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Proiectul vizează Windows Vista și versiunile ulterioare, folosind v145, Windows SDK 10.0, Unicode Win32,
C++20 și un runtime C++ legat static în configurația Release. Avertismentele compilatorului folosesc nivelul 4
(`/W4`) în ambele configurații. Windows XP nu este acceptat. Ieșirile build merg la rădăcina soluției, sub
numele configurației selectate.

Pasul de pregătire a resurselor include DLL-ul WebP furnizat. PackageRelease.ps1 se bazează pe fluxul de lucru
existent de semnare și împachetare și funcționează pe un executabil Release deja construit. Împachetarea și
semnarea sunt acțiuni separate ale utilizatorului; o compilare normală nu creează un ZIP.

Aplicația este licențiată MIT. Biblioteca libwebp inclusă folosește propria licență; vezi
[license.txt](../license.txt).
