# ZFO Viewer

[Čeština](docs/README.cs-CZ.md) · [English (US)](README.md) · [English (UK)](docs/README.en-GB.md) · [English
(Australia)](docs/README.en-AU.md) · [Deutsch](docs/README.de-DE.md) · [Français](docs/README.fr-FR.md) ·
[Español](docs/README.es-ES.md) · [Italiano](docs/README.it-IT.md) · [Português](docs/README.pt-PT.md) ·
[Polski](docs/README.pl-PL.md) · [Slovenčina](docs/README.sk-SK.md) · [Dansk](docs/README.da-DK.md) ·
[Suomi](docs/README.fi-FI.md) · [Íslenska](docs/README.is-IS.md) · [Norsk (bokmål)](docs/README.nb-NO.md) ·
[Svenska](docs/README.sv-SE.md) · [Türkçe](docs/README.tr-TR.md) · [Eesti](docs/README.et-EE.md) ·
[Gaeilge](docs/README.ga-IE.md) · [Lietuvių](docs/README.lt-LT.md) · [Latviešu](docs/README.lv-LV.md) ·
[Magyar](docs/README.hu-HU.md) · [Malti](docs/README.mt-MT.md) · [Nederlands](docs/README.nl-NL.md) ·
[Română](docs/README.ro-RO.md) · [Ελληνικά](docs/README.el-GR.md) · [Bosanski](docs/README.bs-Latn-BA.md) ·
[Hrvatski](docs/README.hr-HR.md) · [Slovenščina](docs/README.sl-SI.md) · [Crnogorski](docs/README.cnr-ME.md) ·
[Беларуская](docs/README.be-BY.md) · [Български](docs/README.bg-BG.md) · [Македонски](docs/README.mk-MK.md) ·
[Српски](docs/README.sr-Cyrl-RS.md) · [Українська](docs/README.uk-UA.md) · [Русский](docs/README.ru-RU.md)

ZFO Viewer reads Czech ISDS messages and delivery receipts in a native Win32 interface.

## FILES AND TABS

Choose File > Open (Ctrl+O) or Open Folder, drop ZFO files into the window or onto the application icon, or
pass filenames on the command line. Each message has its own tab. Ctrl+Tab and Ctrl+Shift+Tab switch tabs.
Ctrl+W or a middle-click closes a tab. File > Close All closes every tab. The File menu remembers eight recent
files. File > Save a Copy As saves the original ZFO unchanged, including its envelope and attachments, and
keeps the current tab open on the original file. Alt+F4 exits the application.

## READING MESSAGES

The message view displays all available metadata, including empty fields and extensions. Click an attachment
name to open it in its associated application, or click Save beside it to save a copy. Right-click text, a
tab, or the status bar for the corresponding context menu.

Options > Zoom In (Ctrl++), Zoom Out (Ctrl+-), and Actual Size (100%) (Ctrl+0) change the zoom for messages
and XML source. Shortcuts support both the main keyboard and numeric keypad. Each tab retains its own zoom.

## XML SOURCE AND EXPORT

Options > Color Highlighting toggles highlighting for the active message or XML source and shares its saved
preference with Preferences. Options > View XML Source (Ctrl+U) opens formatted XML in a new tab. This command
is disabled on a source tab. Repeating the command selects the existing source tab. File > Export (Ctrl+E)
offers ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML 4.01 Strict, XHTML 1.1, XML,
BMP, GIF, JPEG, PNG, TIFF, WebP. ODT and DOCX do not require Office. XML export uses the same indentation as
the source view.

## FIND

Edit > Find (Ctrl+F) searches the message, XML source, Help, or the license in About. F3 finds the next match;
Shift+F3 finds the previous match. Options include case matching, backward searching, whole words, line
boundaries, and ECMAScript regular expressions with multiline matching. Match whole word only excludes matches
within longer words. When regular expressions are enabled, Match whole word only, Beginning of line, and End
of line are unavailable. Selecting a previous search from history also restores its saved search options.

## PRINT

File > Page Setup changes margins and printer settings. File > Print (Ctrl+P) prints text from the active
message, XML source, Help, or About. About prints its license text. Windows 11 uses the modern system print
interface; older systems use the classic print dialog.

## PREFERENCES

Remember last opened files is off by default. When enabled, starting without file arguments restores message
tabs from the previous exit.

The first two rows choose the message and XML source fonts. Default restores the system message font and
Consolas for source. Interface, Help, and license fonts are unchanged. Both highlighting options are enabled
by default and apply to exports. Message highlighting only colors section headings. XML source displays tag
and attribute names in bold. Options > Preferences (Ctrl+G) offers 36 interface languages with complete Help
translations. The first launch follows the Windows UI language, with US English as the fallback. A manual
language selection is remembered. Other settings include the tab-name length (80 by default), the name length
in the window title (40 by default), closing tabs on double-click, and allowing multiple instances. Smooth
scrolling is off by default; ordinary mouse-wheel scrolling in messages and XML source moves immediately by
the system's line or page setting. The Clear button removes recent files immediately. OK and Apply save
changes; Cancel discards changes since the last Apply. One application instance is the default. Recent files
are recorded whether or not Remember last opened files is enabled. Missing files are skipped when restoring
tabs.

## TOOLS

Tools > Rename and Remove Duplicates opens the naming tool. Choose a folder and use the arrows between the
lists to select filename components; use Up and Down on the right to change their order. Available components
are delivery date YYYYMMDD or YYYY-MM-DD, time HHMM or HH.MM, message ID, received/sent flag, your data box
ID, and the ASCII subject. The default name is YYYY-MM-DD ID R subject.zfo for received messages; sent
messages use S. Time is not selected by default. Choose a space, hyphen, or underscore between components. The
preview shows the resulting name. All metadata comes from XML, never from the original filename. Your data box
ID is the recipient ID for received messages and the sender ID for sent messages. Date and time use the
message delivery timestamp (dmAcceptanceTime), in CET/CEST. A message missing metadata required by a selected
component is not renamed. The subject is converted to ASCII first, then shortened without an ellipsis so the
complete filename, including separators, collision number, and extension, fits the tab-name length in
Preferences. Other components are preserved. Collisions add [1], [2], etc. before the extension. Convert
processes ZFO files in the folder and all subfolders. Files are renamed as processing proceeds and stay in
their original folders. Configuration and closing are disabled during processing; the form stays open
afterward. The selected components, their order, separator, and last valid folder are remembered. Duplicates
require the same ID, direction, and complete message content, including attachments. Older duplicates will be
permanently deleted; the copy with the latest signature or archive timestamp in the envelope will remain.
Complete contents are compared again under file locks before deletion. This tool does not verify signatures or
decode attachments. Unreadable timestamps prevent automatic deletion. The status bar shows the current file
path during processing and a summary afterward. Files that disappear, change, or cannot be locked are skipped;
a warning appears after the remaining files have been processed.

## SIGNATURES

The viewer checks CMS envelope and timestamp-token signatures offline. The naming tool only reads timestamp
times and compares message contents; it does not verify signatures. Certificate trust, revocation, timestamp
binding to the message, and long-term signature validity are not verified.

## Build

Open ZfoViewer.slnx in Visual Studio 2026, or use a Developer Command Prompt:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

The project targets Windows Vista and later, using v145, Windows SDK 10.0, Unicode Win32, C++20, and a
statically linked C++ runtime in Release. Compiler warnings use level 4 (`/W4`) in both configurations.
Windows XP is unsupported. Build outputs go to the solution root, under the selected configuration name.

The resource preparation step packs the supplied WebP DLL. PackageRelease.ps1 is based on the existing signing
and packaging workflow and operates on an already-built Release executable. Packaging and signing are separate
user actions; a normal build does not create a ZIP.

The application is MIT-licensed. The bundled libwebp uses its own license; see [license.txt](license.txt).
