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

ZFO Viewer liest tschechische ISDS-Nachrichten und Zustellnachweise in einer nativen Win32-Schnittstelle.

## DATEIEN UND REGISTERKARTEN

Wählen Sie „Datei“ > „Öffnen“ (Ctrl+O) oder „Ordner öffnen“, legen Sie ZFO-Dateien im Fenster oder auf dem
Anwendungssymbol ab oder übergeben Sie Dateinamen in der Befehlszeile. Jede Nachricht hat eine eigene
Registerkarte. Ctrl+Tab und Ctrl+Shift+Tab wechseln zwischen den Registerkarten. Ctrl+W oder ein Mittelklick
schließt eine Registerkarte. Mit „Datei“ > „Alle schließen“ werden alle Registerkarten geschlossen. Das Menü
„Datei“ speichert acht zuletzt verwendete Dateien. Mit „Datei“ > „Kopie speichern unter“ wird das
ursprüngliche ZFO einschließlich seines Umschlags und der Anhänge unverändert gespeichert und die aktuelle
Registerkarte der Originaldatei bleibt geöffnet. Alt+F4 beendet die Anwendung.

## NACHRICHTEN LESEN

In der Nachrichtenansicht werden alle verfügbaren Metadaten angezeigt, einschließlich leerer Felder und
Erweiterungen. Klicken Sie auf den Namen eines Anhangs, um ihn in der zugehörigen Anwendung zu öffnen, oder
klicken Sie daneben auf Speichern, um eine Kopie zu speichern. Klicken Sie mit der rechten Maustaste auf Text,
eine Registerkarte oder die Statusleiste für das entsprechende Kontextmenü.

Optionen > Vergrößern (Ctrl++), Verkleinern (Ctrl+-) und Tatsächliche Größe (100 %) (Ctrl+0) ändern den Zoom
für Nachrichten und XML-Quelle. Tastenkombinationen unterstützen sowohl die Haupttastatur als auch den
Ziffernblock. Jede Registerkarte behält ihren eigenen Zoom.

## XML-QUELLE UND EXPORT

“Farbhervorhebung” schaltet die Farben der aktiven Ansicht um. Die Einstellungen für Nachrichten und XML sind
unabhängig. Optionen > XML-Quelle anzeigen (Ctrl+U) öffnet formatiertes XML in einer neuen Registerkarte.
Dieser Befehl ist auf einer Quellenregisterkarte deaktiviert. Durch Wiederholen des Befehls wird die
vorhandene Quellenregisterkarte ausgewählt. Datei > Exportieren (Ctrl+E) bietet ANSI, UTF-8, UTF-8 BOM, UTF-16
BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT
und DOCX erfordern kein Office. Der XML-Export verwendet dieselbe Einrückung wie die Quellansicht.

## SUCHEN

“Suchen” (Ctrl+F) durchsucht die aktive Nachricht, XML, Hilfe oder den Lizenztext. F3 sucht weiter, Shift+F3
rückwärts. Suchoptionen steuern Groß-/Kleinschreibung, Richtung, ganze Wörter und Zeilenränder. Reguläre
Ausdrücke verwenden ECMAScript mit mehrzeiligem Abgleich; dabei sind die gesonderten Wort- und
Zeilenrandoptionen deaktiviert. Ein Verlaufseintrag stellt auch seine Suchoptionen wieder her.

## DRUCKEN

“Seite einrichten” legt Seitenränder und Druckeinstellungen fest. “Drucken” (Ctrl+P) druckt die aktive
Nachricht, XML, Hilfe oder den Lizenztext.

## VOREINSTELLUNGEN

“Voreinstellungen” (Ctrl+G) bietet 36 Sprachen für Oberfläche und Hilfe. Beim ersten Start gilt die
Windows-Anzeigesprache, ersatzweise US-Englisch; die manuelle Auswahl wird gespeichert. Die Schriftarten für
Nachricht und XML werden getrennt gewählt. Die Standard-Schaltflächen stellen die Systemschrift für
Nachrichten und Consolas 9 pt für XML wieder her; Oberfläche, Hilfe und Lizenz bleiben unverändert. Beide
Farbhervorhebungen sind anfangs eingeschaltet; bei Nachrichten werden nur die Abschnittsüberschriften
eingefärbt. Die Namenslängen betragen anfangs 80 Zeichen für Registerkarten und 40 für den Fenstertitel;
zulässig sind 8–255. Doppelklick zum Schließen, mehrere Instanzen und weiches Scrollen sind anfangs
ausgeschaltet. “Zuletzt geöffnete Dateien merken” ist ebenfalls ausgeschaltet. Eingeschaltet speichert es beim
Beenden die geöffneten Nachrichten und stellt sie beim nächsten Start ohne Dateiangaben wieder her; fehlende
Dateien werden übersprungen. Die Liste zuletzt verwendeter Dateien ist davon unabhängig. Das Leeren dieser
Liste wirkt sofort. OK und “Übernehmen” speichern Änderungen; “Abbrechen” verwirft Änderungen seit der letzten
Übernahme.

## EXTRAS

“Extras” > “Dateien umbenennen und Duplikate entfernen” öffnet das Werkzeug. Wählen Sie einen Ordner. Mit den
Pfeilen oder einem Doppelklick übernehmen Sie Namensbestandteile in die rechte Liste; Auf und Ab ändern die
Reihenfolge. Verfügbar: Zustelldatum (YYYYMMDD); Zustelldatum (YYYY-MM-DD); Uhrzeit der Zustellung (HHMM);
Uhrzeit der Zustellung (HH.MM); Nachrichten-ID; Empfangen / gesendet (E/G); ID meiner Datenbox; Betreff
(ASCII). Voreingestellt: Zustelldatum (YYYY-MM-DD); Nachrichten-ID; Empfangen / gesendet; Betreff (ASCII); die
Uhrzeit ist nicht ausgewählt. Trennzeichen: Leerzeichen; Bindestrich; Unterstrich. Die Vorschau zeigt den
Namen.

Alle Angaben stammen aus XML, nie aus dem bisherigen Dateinamen. Die eigene Datenbox ist bei empfangenen
Nachrichten die des Empfängers, bei gesendeten die des Absenders. Datum und Uhrzeit verwenden dmAcceptanceTime
in CET/CEST, nicht die Ankunft in der Datenbox. Fehlende erforderliche Angaben verhindern die Umbenennung.
Zuerst wird der Betreff in ASCII umgewandelt; anschließend wird nur der Betreff ohne Auslassungszeichen
gekürzt, damit der vollständige Name samt Trennzeichen, Nummer und Erweiterung die Registerkartenlänge
einhält. Namenskollisionen erhalten [1], [2] usw.

“Konvertieren” verarbeitet ZFO auch in Unterordnern und benennt die Dateien fortlaufend an ihrem bisherigen
Ort um. Die Statusleiste zeigt den aktuellen Pfad und danach das Ergebnis. Währenddessen sind Einstellungen
und Schließen gesperrt; anschließend bleibt das Formular offen. Auswahl, Reihenfolge und Trennzeichen werden
gespeichert. Der Ordner wird nur bei geändertem Text und vorhandenem Verzeichnis gespeichert.

Duplikate müssen in ID, Richtung und vollständigem Inhalt einschließlich Anhängen übereinstimmen. Ältere
Duplikate werden endgültig gelöscht; die Kopie mit dem neuesten Signatur- oder Archivzeitstempel der CMS-Hülle
bleibt erhalten. Vor dem Löschen wird der vollständige Inhalt unter Dateisperren erneut verglichen. Signaturen
werden dabei nicht geprüft und Anhänge nicht dekodiert. Unlesbare Zeitstempel verhindern das automatische
Löschen. Verschwundene, veränderte oder nicht sperrbare Dateien werden übersprungen; eine Warnung folgt nach
den übrigen Dateien.

## SIGNATUREN

Das Programm prüft die kryptografischen Signaturen der CMS-Hülle und der Zeitstempeltoken offline. Das
Umbenennungswerkzeug vergleicht Inhalte und liest Zeitstempel, ohne Signaturen zu prüfen.
Zertifikatsvertrauen, Sperrstatus, die Bindung des Zeitstempels an die Nachricht und die langfristige
Signaturgültigkeit werden nicht geprüft.

## Erstellen

Öffnen Sie ZfoViewer.slnx in Visual Studio 2026 oder verwenden Sie eine Entwickler-Eingabeaufforderung:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Das Projekt zielt auf Windows Vista und höher ab und verwendet v145, Windows SDK 10.0, Unicode Win32, C++20
und eine statisch verknüpfte C++-Laufzeit in der Konfiguration Release. Compiler-Warnungen verwenden in beiden
Konfigurationen Stufe 4 (`/W4`). Windows XP wird nicht unterstützt. Die erstellten Dateien liegen im
Stammverzeichnis der Projektmappe in einem Unterordner mit dem Namen der gewählten Konfiguration.

Der Ressourcenvorbereitungsschritt packt die bereitgestellte WebP-DLL. PackageRelease.ps1 basiert auf dem
bestehenden Signatur- und Paketierungsablauf und arbeitet mit einer bereits erstellten ausführbaren
Release-Datei. Paketieren und Signieren sind separate Benutzeraktionen; ein normaler Build erstellt keine
ZIP-Datei.

Die Anwendung ist MIT-lizenziert. Das mitgelieferte libwebp verwendet eine eigene Lizenz; siehe
[license.txt](../license.txt).
