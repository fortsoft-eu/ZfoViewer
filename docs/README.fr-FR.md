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

ZFO Viewer lit les messages tchèques ISDS et les preuves de notification dans une interface Win32 native.

## FICHIERS ET ONGLETS

Choisissez Fichier > Ouvrir (Ctrl+O) ou Ouvrir un dossier, déposez les fichiers ZFO dans la fenêtre ou sur
l'icône de l'application, ou transmettez les noms de fichiers sur la ligne de commande. Chaque message a son
propre onglet. Ctrl+Tab et Ctrl+Shift+Tab permettent de changer d’onglet. Ctrl+W ou un clic central ferme un
onglet. Fichier > Tout fermer ferme tous les onglets. Le menu Fichier mémorise huit fichiers récents. Fichier
> Enregistrer une copie sous enregistre le ZFO d'origine inchangé, y compris son enveloppe et ses pièces
jointes, et conserve l'onglet actuel ouvert sur le fichier d'origine. Alt+F4 quitte l'application.

## LECTURE DES MESSAGES

La vue des messages affiche toutes les métadonnées disponibles, y compris les champs vides et les extensions.
Cliquez sur le nom d'une pièce jointe pour l'ouvrir dans son application associée, ou cliquez sur Enregistrer
à côté de celle-ci pour enregistrer une copie. Cliquez avec le bouton droit sur le texte, un onglet ou la
barre d'état pour le menu contextuel correspondant.

Options > Zoom avant (Ctrl++), Zoom arrière (Ctrl+-) et Taille réelle (100%) (Ctrl+0) modifient le zoom pour
les messages et la source XML. Les raccourcis prennent en charge à la fois le clavier principal et le pavé
numérique. Chaque onglet conserve son propre zoom.

## SOURCE ET EXPORTATION XML

“Coloration” active ou désactive les couleurs de la vue active. Les réglages du message et du XML sont
indépendants. Options > Afficher la source XML (Ctrl+U) ouvre le XML formaté dans un nouvel onglet. Cette
commande est désactivée sur un onglet source. La répétition de la commande sélectionne l’onglet source
existant. Fichier > Exporter (Ctrl+E) propose ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT,
DOCX, HTML 4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT et DOCX ne nécessitent pas
Office. L'exportation XML utilise la même indentation que la vue source.

## RECHERCHER

“Rechercher” (Ctrl+F) recherche dans le message actif, le XML, l’aide ou la licence. F3 passe au résultat
suivant, Shift+F3 au précédent. Les options règlent la casse, le sens, les mots entiers et les limites de
ligne. Les expressions régulières utilisent ECMAScript avec correspondance multiligne ; les options distinctes
de mots entiers et de limites de ligne sont alors désactivées. Un choix dans l’historique restaure aussi ses
options.

## IMPRIMER

“Mise en page” règle les marges et les paramètres d’impression. “Imprimer” (Ctrl+P) imprime le message actif,
le XML, l’aide ou le texte de la licence.

## PRÉFÉRENCES

“Préférences” (Ctrl+G) propose 36 langues pour l’interface et l’aide. Au premier lancement, la langue
d’affichage de Windows est utilisée, ou l’anglais américain si elle n’est pas prise en charge. Le choix manuel
est mémorisé. Les polices du message et du XML sont indépendantes. Les boutons de réinitialisation
rétablissent la police système des messages et Consolas 9 pt pour le XML, sans modifier l’interface, l’aide ni
la licence. Les deux colorations sont activées par défaut ; celle des messages ne colore que les titres de
section. Les longueurs par défaut sont de 80 caractères pour les onglets et de 40 pour le titre, dans une
plage de 8 à 255. La fermeture par double-clic, les instances multiples et le défilement fluide sont
désactivés par défaut. “Mémoriser les derniers fichiers ouverts” est également désactivé. Son activation
permet de restaurer les messages ouverts au prochain lancement sans fichiers en argument ; les fichiers
absents sont ignorés. La liste des fichiers récents reste indépendante et son effacement est immédiat. OK et
“Appliquer” enregistrent les modifications ; “Annuler” annule celles qui suivent la dernière application.

## OUTILS

“Outils” > “Renommer et supprimer les doublons” ouvre l’outil. Choisissez un dossier, puis utilisez les
flèches ou un double-clic pour placer les éléments dans la liste de droite ; les flèches haut et bas changent
leur ordre. Éléments disponibles : Date de notification (YYYYMMDD); Date de notification (YYYY-MM-DD); Heure
de notification (HHMM); Heure de notification (HH.MM); Identifiant du message; Reçu / envoyé (R/E); ID de ma
boîte de données; Objet (ASCII). Sélection initiale : Date de notification (YYYY-MM-DD); Identifiant du
message; Reçu / envoyé; Objet (ASCII) ; l’heure n’est pas sélectionnée. Séparateurs : Espace; Trait d’union;
Trait de soulignement. L’aperçu montre le nom.

Toutes les données proviennent du XML, jamais de l’ancien nom. Votre boîte est celle du destinataire pour un
message reçu et celle de l’expéditeur pour un message envoyé. La date et l’heure utilisent dmAcceptanceTime en
CET/CEST, et non le dépôt dans la boîte. Les données requises manquantes empêchent le renommage. L’objet est
d’abord converti en ASCII, puis seul l’objet est tronqué sans points de suspension pour que le nom complet,
séparateurs, numéro et extension compris, respecte la longueur des noms d’onglet. Les collisions ajoutent [1],
[2], etc.

“Convertir” traite aussi les sous-dossiers et renomme progressivement les ZFO sur place. La barre d’état
affiche le chemin courant, puis le résultat. Les réglages et la fermeture sont bloqués pendant le traitement ;
le formulaire reste ensuite ouvert. La sélection, l’ordre et le séparateur sont mémorisés. Le dossier n’est
enregistré que si son texte a changé et s’il existe.

Les doublons doivent avoir les mêmes ID, sens et contenu complet, pièces jointes comprises. Les anciens
doublons seront supprimés définitivement ; la copie portant le dernier horodatage de signature ou d’archive de
l’enveloppe CMS sera conservée. Le contenu complet est comparé de nouveau sous verrou avant suppression.
L’outil ne vérifie pas les signatures et ne décode pas les pièces jointes. Un horodatage illisible empêche la
suppression automatique. Les fichiers disparus, modifiés ou impossibles à verrouiller sont ignorés ; un
avertissement suit le traitement des autres fichiers.

## SIGNATURE

Le visualiseur vérifie hors ligne les signatures cryptographiques de l’enveloppe CMS et des jetons
d’horodatage. L’outil de renommage compare le contenu et lit les horodatages sans vérifier les signatures. La
confiance dans les certificats, leur révocation, la liaison de l’horodatage au message et la validité à long
terme de la signature ne sont pas vérifiées.

## Compilation

Ouvrez ZfoViewer.slnx dans Visual Studio 2026 ou utilisez une invite de commande du développeur :

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

Le projet cible Windows Vista et versions ultérieures, en utilisant v145, Windows SDK 10.0, Unicode Win32,
C++20 et un runtime C++ lié statiquement dans Release. Les avertissements du compilateur utilisent le niveau 4
(`/W4`) dans les deux configurations. Windows XP n'est pas pris en charge. Les sorties de build vont à la
racine de la solution, sous le nom de configuration sélectionné.

L’étape de préparation des ressources compresse la DLL WebP fournie. PackageRelease.ps1 est basé sur le flux
de travail de signature et de packaging existant et fonctionne sur un exécutable Release déjà construit.
L'empaquetage et la signature sont des actions utilisateur distinctes ; une compilation normale ne crée pas de
fichier ZIP.

L'application est sous licence MIT. La bibliothèque libwebp fournie utilise sa propre licence ; voir
[license.txt](../license.txt).
