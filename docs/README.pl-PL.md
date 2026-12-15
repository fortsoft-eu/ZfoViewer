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

ZFO Viewer odczytuje czeskie wiadomości ISDS i potwierdzenia doręczenia w natywnym interfejsie Win32.

## PLIKI I KARTY

Wybierz opcję Plik > Otwórz (Ctrl+O) lub Otwórz folder, upuść pliki ZFO w oknie lub na ikonę aplikacji albo
przekaż nazwy plików w wierszu poleceń. Każda wiadomość ma swoją własną kartę. Ctrl+Tab i Ctrl+Shift+Tab
przełączają karty. Ctrl+W lub kliknięcie środkowym przyciskiem zamyka kartę. Plik > Zamknij wszystkie zamyka
każdą kartę. Menu Plik zapamiętuje osiem ostatnich plików. Plik > Zapisz kopię jako zapisuje oryginalny plik
ZFO w niezmienionej postaci, łącznie z kopertą i załącznikami, i utrzymuje otwartą kartę oryginalnego pliku.
Alt+F4 zamyka aplikację.

## CZYTANIE WIADOMOŚCI

Widok wiadomości wyświetla wszystkie dostępne metadane, w tym puste pola i rozszerzenia. Kliknij nazwę
załącznika, aby otworzyć go w powiązanej z nim aplikacji, lub kliknij przycisk Zapisz obok niego, aby zapisać
kopię. Kliknij prawym przyciskiem myszy tekst, kartę lub pasek stanu, aby wyświetlić odpowiednie menu
kontekstowe.

Opcje > Powiększ (Ctrl++), Pomniejsz (Ctrl+-) i Rzeczywisty rozmiar (100%) (Ctrl+0) zmieniają powiększenie
wiadomości i źródła XML. Skróty obsługują zarówno klawiaturę główną, jak i klawiaturę numeryczną. Każda karta
zachowuje własne powiększenie.

## ŹRÓDŁO XML I EKSPORT

“Kolorowanie” włącza lub wyłącza kolory aktywnego widoku. Ustawienia wiadomości i XML są niezależne. Opcje >
Wyświetl źródło XML (Ctrl+U) otwiera sformatowany plik XML w nowej karcie. To polecenie jest wyłączone na
karcie źródłowej. Powtórzenie polecenia powoduje wybranie istniejącej karty źródłowej. Plik > Eksportuj
(Ctrl+E) oferuje ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML
1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT i DOCX nie wymagają pakietu Office. Eksport XML wykorzystuje to
samo wcięcie co widok źródłowy.

## ZNAJDŹ

“Znajdź” (Ctrl+F) szuka w aktywnej wiadomości, XML, pomocy lub licencji. F3 znajduje następne dopasowanie,
Shift+F3 poprzednie. Opcje określają wielkość liter, kierunek, całe słowa i granice wierszy. Wyrażenia
regularne używają ECMAScript z dopasowaniem wielowierszowym; osobne opcje słów i granic wierszy są wtedy
niedostępne. Wybór z historii przywraca również zapisane opcje wyszukiwania.

## DRUKUJ

“Ustawienia strony” ustawia marginesy i parametry drukowania. “Drukuj” (Ctrl+P) drukuje aktywną wiadomość,
XML, pomoc lub tekst licencji.

## PREFERENCJE

“Preferencje” (Ctrl+G) oferują 36 języków interfejsu i pomocy. Przy pierwszym uruchomieniu używany jest język
Windows lub angielski amerykański, jeśli dany język nie jest obsługiwany. Ręczny wybór jest zapamiętywany.
Czcionki wiadomości i źródła XML ustawia się osobno. Przyciski ustawień domyślnych przywracają systemową
czcionkę wiadomości i Consolas 9 pkt dla XML, bez zmiany interfejsu, pomocy i licencji. Oba rodzaje
kolorowania są domyślnie włączone; w wiadomościach kolorowane są tylko nagłówki sekcji. Domyślne długości nazw
to 80 znaków na karcie i 40 w tytule; dozwolone są wartości 8–255. Zamykanie dwuklikiem, wiele instancji i
płynne przewijanie są domyślnie wyłączone. “Zapamiętaj ostatnio otwarte pliki” również jest wyłączone.
Włączenie przywraca otwarte przy wyjściu wiadomości podczas następnego uruchomienia bez argumentów plikowych;
brakujące pliki są pomijane. Lista ostatnich plików działa niezależnie od tej opcji. Przycisk «Wyczyść» czyści
ją natychmiast. OK i “Zastosuj” zapisują zmiany; “Anuluj” odrzuca zmiany od ostatniego zastosowania.

## NARZĘDZIA

“Narzędzia” > “Zmień nazwę i usuń duplikaty” otwiera narzędzie. Wybierz folder i przenieś części nazwy do
prawej listy strzałkami lub dwuklikiem; strzałki w górę i w dół zmieniają kolejność. Dostępne części: Data
doręczenia (YYYYMMDD); Data doręczenia (YYYY-MM-DD); Godzina doręczenia (HHMM); Godzina doręczenia (HH.MM);
Identyfikator wiadomości; Otrzymano / wysłano (O/W); ID mojej skrzynki danych; Temat (ASCII). Wybór
początkowy: Data doręczenia (YYYY-MM-DD); Identyfikator wiadomości; Otrzymano / wysłano; Temat (ASCII); czas
nie jest wybrany. Separatory: Spacja; Łącznik; Podkreślenie. Podgląd pokazuje nazwę.

Dane pochodzą z XML, nigdy z poprzedniej nazwy. Własna skrzynka to skrzynka odbiorcy dla wiadomości
otrzymanych i nadawcy dla wysłanych. Data i czas używają dmAcceptanceTime w CET/CEST, nie czasu wpływu do
skrzynki. Brak potrzebnych danych uniemożliwia zmianę nazwy. Najpierw temat jest konwertowany na ASCII; potem
skracany jest tylko temat, bez wielokropka, aby cała nazwa z separatorami, numerem i rozszerzeniem mieściła
się w długości nazw kart. Kolizje nazw dodają [1], [2] itd.

“Konwertuj” obejmuje także podfoldery i na bieżąco zmienia nazwy ZFO w ich pierwotnych folderach. Pasek stanu
pokazuje aktualną ścieżkę, a potem wynik. Podczas pracy ustawienia i zamknięcie są zablokowane; formularz
pozostaje otwarty po zakończeniu. Wybór, kolejność i separator są zapamiętywane. Folder zapisuje się tylko po
zmianie tekstu i gdy istnieje.

Duplikaty muszą mieć ten sam ID, kierunek i pełną treść wraz z załącznikami. Starsze zostaną trwale usunięte;
pozostanie kopia z najnowszym znacznikiem czasu podpisu lub archiwum w kopercie CMS. Przed usunięciem pełna
treść jest ponownie porównywana przy zablokowanych plikach. Narzędzie nie weryfikuje podpisów ani nie dekoduje
załączników. Nieczytelne znaczniki uniemożliwiają automatyczne usuwanie. Pliki zniknięte, zmienione lub
niemożliwe do zablokowania są pomijane; ostrzeżenie pojawia się po przetworzeniu pozostałych.

## PODPISY

Przeglądarka sprawdza offline podpisy kryptograficzne koperty CMS i tokenów znaczników czasu. Narzędzie do
zmiany nazw porównuje zawartość i odczytuje znaczniki czasu bez weryfikowania podpisów. Zaufanie do
certyfikatów, ich unieważnienie, powiązanie znacznika czasu z wiadomością i długoterminowa ważność podpisu nie
są sprawdzane.

## Kompilacja

Otwórz plik ZfoViewer.slnx w programie Visual Studio 2026 lub użyj wiersza poleceń dla programistów:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Projekt jest przeznaczony dla systemu Windows Vista i nowszych, przy użyciu v145, Windows SDK 10.0, Unicode
Win32, C++20 i statycznie połączonego środowiska wykonawczego C++ w konfiguracji Release. Ostrzeżenia
kompilatora używają poziomu 4 (`/W4`) w obu konfiguracjach. Windows XP nie jest obsługiwany. Dane wyjściowe
kompilacji trafiają do katalogu głównego rozwiązania, pod wybraną nazwą konfiguracji.

Etap przygotowania zasobów kompresuje dostarczoną bibliotekę DLL WebP. PackageRelease.ps1 opiera się na
istniejącym procesie podpisywania i pakowania i działa na już zbudowanym pliku wykonywalnym Release. Pakowanie
i podpisywanie to oddzielne działania użytkownika; normalna kompilacja nie tworzy pliku ZIP.

Aplikacja posiada licencję MIT. Dołączony libwebp korzysta z własnej licencji; zobacz
[license.txt](../license.txt).
