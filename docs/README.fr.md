<div align="center">

<img src="../pics/icon.png" width="96" alt="icône de sniplite">

# sniplite

**Un outil de capture d'écran et d'épinglage minuscule et rapide, dont le cœur est écrit en assembleur**

[![English](https://img.shields.io/badge/English-eaeef2?style=flat-square)](README.en.md) [![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](../README.md) [![繁體中文](https://img.shields.io/badge/%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](README.zh-TW.md) [![日本語](https://img.shields.io/badge/%E6%97%A5%E6%9C%AC%E8%AA%9E-eaeef2?style=flat-square)](README.ja.md) [![한국어](https://img.shields.io/badge/%ED%95%9C%EA%B5%AD%EC%96%B4-eaeef2?style=flat-square)](README.ko.md) [![Français](https://img.shields.io/badge/Fran%C3%A7ais-1677e5?style=flat-square)](README.fr.md) [![Deutsch](https://img.shields.io/badge/Deutsch-eaeef2?style=flat-square)](README.de.md) [![Español](https://img.shields.io/badge/Espa%C3%B1ol-eaeef2?style=flat-square)](README.es.md)

[![version](https://img.shields.io/github/v/tag/dark-hxx/sniplite?sort=date&label=version&style=flat-square&color=1677e5)](https://github.com/dark-hxx/sniplite/releases) [![système](https://img.shields.io/badge/syst%C3%A8me-Windows%2010%20%2F%2011-3b82f6?style=flat-square)](#télécharger) [![licence](https://img.shields.io/badge/licence-MIT-3b82f6?style=flat-square)](../LICENSE)

[**Télécharger**](#télécharger) | [Raccourcis par défaut](#raccourcis-par-défaut) | [Questions fréquentes](#questions-fréquentes)

<img src="../pics/demo-edit.png" alt="Sélectionnez une zone et dessinez-y directement des cercles, des flèches, du texte et des numéros" width="66%">
<br>
<img src="../pics/demo-select.png" alt="Avant la capture, la fenêtre ou le contrôle sous la souris est repéré pour vous ; la loupe montre les pixels et les couleurs" width="32.5%"> <img src="../pics/demo-pin.png" alt="Épinglez une capture ou du texte à l'écran ; la molette zoome" width="32.5%">
<br>
<img src="../pics/demo-ocr.png" alt="Lire le texte de la sélection ; un tableau garde ses colonnes" width="66%">
<br>
<img src="../pics/demo-long.png" alt="Faites défiler une page : elle devient une seule longue capture" width="66%">

</div>

## Points forts

- **Rapide** : appuyez sur F1 et la capture est là, plus vite qu'avec 99 % des outils de capture
- **Léger** : environ 500 Ko, rien d'autre à installer ; le cœur de la capture et du dessin est écrit en assembleur
- **Épingles** : épinglez une capture au-dessus de toutes les fenêtres pour la garder sous les yeux pendant que vous travaillez
- **Flèches courbes** pour contourner du code ou du texte. Sélectionnez une flèche et déplacez ses deux points de contrôle intérieurs pour tracer une courbe de Bézier cubique. Un double-clic sur la courbe redresse la flèche. La barre de propriétés propose un trait plein ou en tirets. Les lignes et les flèches partagent l’option « Trait dégradé ». Chaque trait passe du cyan au bleu, au magenta, au rouge corail puis à l’orange.
- **Complet** : captures, épingles, flèches, texte, mosaïque, projecteur, loupe : tout y est
- **Mesurer** : une règle d'écran mesure la distance, la taille et l'angle entre deux points ; Maj accroche à 0°/45°/90°, Alt mesure depuis le centre et Entrée copie le relevé ; la règle de bord garde des graduations en haut et à gauche de l'écran, avec un fin réticule qui suit la souris, un cadre de coordonnées et une loupe de pixels à l'arrêt
- **Reconnaissance de texte** : lit le texte d'une capture, tableaux compris ; un module facultatif qui fonctionne entièrement sur votre ordinateur
- **Captures défilantes** : faites défiler vers le bas pour allonger la capture ou remontez pour en rogner le bas
- **Enregistrement** : sélectionnez une zone et appuyez sur Ctrl+Shift+R pour enregistrer en MP4 (H.264) ou Ctrl+Shift+G (GIF dans le menu Plus) pour un GIF, avec pause/reprise ; le menu de la zone de notification, ou un raccourci que vous définissez dans l'onglet Raccourcis des préférences, lance l'enregistrement dès que la zone est choisie
- **Propre** : sans publicité, open source, sans journaux, sans collecte de données
- **Multilingue** : 8 langues ; suit celle de Windows, sauf si vous en choisissez une

## Télécharger

Récupérez le dernier installeur dans [Releases](https://github.com/dark-hxx/sniplite/releases/latest).

Il existe aussi deux versions portables, sans installation : `sniplite_<version>_portable_x64.exe`, et `sniplite_<version>_portable_with_OCR_x64.exe`, qui contient le module de reconnaissance de texte.

> [!TIP]
> L'icône se trouve à droite de la barre des tâches ; si vous ne la voyez pas, cliquez sur la petite flèche. Pour la garder visible, cherchez « Autres icônes de la barre d'état système » dans les paramètres de Windows et activez sniplite.

## Raccourcis par défaut

| Touche | Action |
| --- | --- |
| **F1** | Capturer |
| **Shift+F1** | Capture rapide : l'écran où se trouve la souris, directement dans un fichier (dossier à choisir dans les préférences) |
| **F2** | Pipette : cliquez pour copier la couleur et continuer ; Maj bascule HEX / RVB ; Échap ou clic droit ferme |
| **R** (dans la pipette ou la règle) | Passer de la pipette à la règle d'écran, et inversement |
| **C** (pendant une capture) | Copier la couleur sous le curseur |
| **F3** | Épingler à l'écran l'image ou le texte copié |
| **Shift+F3** | Masquer / afficher toutes les épingles |
| **F4** | Capturer et lire le texte (avec le module de reconnaissance de texte) |
| **Shift+F4** | Capturer et copier le texte |
| **Enter** | Copier la capture |
| **Ctrl+S** | Enregistrer la capture |
| **Ctrl+T** | Épingler la capture à l'écran |
| **Clic du milieu** | Épingler la capture à l'écran |
| **Ctrl+O** | Reconnaître le texte de la sélection |
| **Ctrl+Shift+O** | Capture anonymisée |
| **Ctrl+Shift+C** | Copier le texte de la sélection |
| **Ctrl+L** | Capture défilante : faites défiler la page manuellement pour l'assembler |
| **Ctrl+R** | Saisir la position et la taille de la sélection, ou choisir un préréglage |
| **Ctrl+Shift+G** | Enregistrer la sélection en GIF ; cliquez sur le bouton d'arrêt ou appuyez sur Esc pour terminer |
| **Ctrl+Shift+R** | Enregistrer la sélection en vidéo MP4 ; cliquez sur le bouton d'arrêt ou appuyez sur Esc pour terminer |
| **Bouton pause** | Met l'enregistrement en pause ou le reprend ; le temps en pause n'est pas dans la vidéo |
| **Esc** | Annuler la capture |
| **Flèches**, **W A S D** | Déplacer le curseur ou la sélection d'un pixel ; de dix avec Shift |
| **Molette** | Pendant la capture : choisir une fenêtre plus grande ou plus petite ; en annotation : ajuster en continu l'épaisseur du trait ou du texte (avec limites) ; sur une épingle : zoomer |
| **Double-clic** | Fermer une épingle |

Un clic sur l'étiquette de taille au-dessus d'une sélection ouvre la même fenêtre : position et taille en pixels, comme les prend `sniplite capture --rect`, et des préréglages comme 1920 × 1080.

Sans outil choisi, tout ce qui est dessiné sur une capture se fait glisser ailleurs ; avec l'outil Texte, un clic sur un texte le modifie et un glisser le déplace.

Choisissez Mosaïque (Ctrl+7), puis **Flou gaussien** dans la barre de propriétés et tracez un rectangle. Survolez une zone floutée et tournez la molette vers le haut pour renforcer le flou ou vers le bas pour le réduire. Ctrl+Z annule le réglage.

Pour appliquer un **contour dégradé** à un rectangle ou à une ellipse, choisissez ce style dans la barre de propriétés avant de dessiner ou après avoir sélectionné la forme.

Faites glisser l’outil Rectangle pour tracer un rectangle, ou maintenez Maj pour tracer un carré. Sélectionnez la forme pour la redimensionner avec les poignées extérieures. Tirez la poignée ronde située à l’intérieur du coin supérieur droit vers la gauche pour arrondir les angles, ou vers la droite pour retrouver des angles droits. Dans la barre de propriétés du projecteur, choisissez le **Surligneur de zone**, puis une couleur, et faites glisser sur le texte. La zone translucide peut aussi être déplacée, redimensionnée et arrondie.

Pendant la saisie d'un texte, les flèches, Début, Fin et un clic déplacent le curseur ; Maj ou un glisser sélectionne, et la frappe remplace la sélection.

« Capturer et copier » n'a pas de touche tant que vous ne lui en donnez pas une dans l'onglet Raccourcis des préférences : avec elle, la sélection est copiée dès que la souris la relâche, sans barre d'outils. La pipette n'a pas non plus de touche tant que vous ne lui en donnez pas une ; elle est aussi dans le menu de la zone de notification, et `sniplite pick` l'ouvre. Un clic copie la couleur sous le curseur en #RRGGBB, Maj bascule vers R, G, B, et Échap ou un clic droit la ferme.

## Questions fréquentes

**Quelle est sa taille ?**

Minuscule : moins de 1 Mo.

**Pourquoi est-il si rapide ?**

Les parties qui doivent aller vite (capture, composition, dessin et écran de capture) sont écrites en assembleur x86-64, le reste en C, sans bibliothèque d'exécution C. La capture est lue directement depuis la carte graphique et confiée à Windows pour être composée sur le GPU, ce qui est bien plus rapide que les méthodes de capture habituelles de Windows.

**Et par rapport aux autres outils ?**

| Outil | Téléchargement | Mémoire au repos | Délai après le raccourci |
| --- | --- | --- | --- |
| **sniplite** | 0,4 Mo | 11 Mo | 12 ms |
| Snipaste 2.11.3 | 19 Mo | 50 Mo | 121 ms |
| PixPin 3.6.6 | 66 Mo | 31 Mo | 142 ms |
| Greenshot 1.3.328 | 4 Mo | 16 Mo | 252 ms |
| Flameshot 15.0.0 | 18 Mo | 6 Mo | non mesuré |
| ShareX 22.4.0 | 139 Mo | 58 Mo | non mesuré |

<sub>Test informel, à titre indicatif seulement.</sub>

**Comment récupérer le texte d'une capture ?**

Sélectionnez une zone et cliquez sur le bouton de texte (Ctrl+O) : le texte apparaît dans un panneau à côté de la sélection, où vous pouvez le sélectionner, le modifier et le copier. Un tableau garde ses colonnes et se colle dans un tableur cellule par cellule, ou en Markdown si vous préférez. Ctrl+Shift+C copie le texte directement. Il faut le module de reconnaissance de texte (12 Mo ; les modèles PaddleOCR PP-OCRv6 avec ONNX Runtime, entièrement sur votre ordinateur) : installez-le depuis l'onglet OCR des préférences, cochez-le dans l'installeur, ou prenez la version portable avec OCR. Tant qu'il n'est pas installé, les boutons de texte ne sont pas affichés. F4 et Shift+F4 lancent une capture qui lit ou copie le texte aussitôt.

Choisissez Capture anonymisée dans la zone de notification ou sélectionnez une conversation et appuyez sur Ctrl+Shift+O. Le module OCR local est requis. Dans les conversations privées et de groupe de WeChat et QQ, les avatars, les pseudonymes de groupe et, par défaut, uniquement les données sensibles telles que les numéros de téléphone, les mentions @ et les noms dans les présentations en chinois sont pixelisés. Vérifiez, annulez ou ajoutez des masques avant de copier, enregistrer ou épingler. Les liens HTTP(S) seuls ne déclenchent aucun masque. Pour masquer toute la ligne, choisissez Ligne entière dans Préférences → Capture → Capture anonymisée.

**Comment prélever une couleur ?**

Appuyez sur F2 (ou lancez `sniplite pick`) : une pipette avec loupe apparaît sur l'écran. Cliquez pour copier la couleur et continuer ; Maj bascule entre `#RRGGBB` et `R, G, B` ; Échap ou un clic droit ferme la pipette. Pendant une capture normale, C copie aussi la couleur sous le curseur.

**Comment faire une capture défilante ?**

Sélectionnez la zone, appuyez sur Ctrl+L et faites défiler la page vous-même : sniplite l'assemble au fur et à mesure. Une bande à côté de la zone montre le résultat. Enter copie et Esc annule ; vous pouvez aussi enregistrer, épingler ou lire le texte.

**Comment enregistrer l'écran ?**

Sélectionnez la zone et appuyez sur Ctrl+Shift+R (ou sur Enregistrer) pour un MP4, ou Ctrl+Shift+G (GIF dans le menu Plus) pour un GIF : une barre assortie à celle de la capture apparaît avec les réglages de format, FPS, audio, curseur, compte à rebours et démarrage ; pendant l'enregistrement, elle affiche le temps écoulé, la pause et l'arrêt. Cliquez sur l'arrêt ou appuyez sur Esc pour terminer, et le fichier est enregistré dans l'emplacement défini, avec une notification. Cliquez sur pause (ou appuyez sur Ctrl+Shift+P) pour mettre en pause, et le temps de pause n'est pas dans la vidéo ; le pointeur de la souris est enregistré aussi. L'enregistrement utilise la carte graphique (duplication de bureau DXGI et Media Foundation), nécessite Windows 10 ou 11 et couvre un seul écran à la fois ; les contenus protégés par le matériel (certains lecteurs, vidéos DRM) apparaissent en noir. La barre d'enregistrement n'apparaît pas dans la vidéo.

**Où sont enregistrées les captures ?**

Ctrl+S ouvre la fenêtre d'enregistrement dans le dernier dossier utilisé ; la première fois, ou si ce dossier n'existe plus, dans le dossier d'enregistrement par défaut si vous l'avez changé, sinon dans `Downloads\sniplite\Screenshots`. Les captures rapides (Shift+F1) vont directement dans le dossier d'enregistrement par défaut : `Downloads\sniplite\Screenshots`, tant que vous ne le changez pas dans l'onglet Capture des préférences. Les vidéos sans emplacement propre vont dans `Downloads\sniplite\Recordings` ; les dossiers manquants sont créés. Cochez-y « Enregistrer aussi chaque capture dans un fichier » : chaque capture copiée ou épinglée est alors aussi enregistrée dans ce dossier. Dans le même onglet, « Format du nom » permet de choisir comment les fichiers sont nommés, parmi quelques modèles avec la date et l'heure. Cochez en dessous « Commencer le nom du fichier par : » : chaque nom commence alors par le programme dont vous avez capturé la fenêtre, par exemple `Obsidian_sniplite_2026-12-03_10-15-00.png`, ou par le titre de cette fenêtre, selon le choix fait dans la liste juste en dessous.

**Et si les raccourcis gênent un jeu ?**

Dans l'onglet Raccourcis des préférences, cochez « Laisser les raccourcis aux applis plein écran (jeux…) » : tant qu'un programme qui occupe tout l'écran est au premier plan, sniplite libère ses raccourcis et les touches vont à ce programme ; il les reprend quand vous passez à autre chose. Les programmes qui ne tournent pas en plein écran peuvent être ajoutés sous « Laisser les raccourcis à » : saisissez les noms de fichiers, par exemple `game.exe`, séparés par `|`, puis cliquez sur « Appliquer ». Vous pouvez aussi choisir « Désactiver les raccourcis » dans le menu de la zone de notification : tous les raccourcis sont libérés jusqu'à ce que vous le choisissiez de nouveau.

**Combien de mémoire utilise-t-il ?**

Environ 50 Mo la plupart du temps, presque entièrement pris par le pilote graphique, et un peu plus juste après une capture. Pour en utiliser moins, choisissez « Économe » dans l'onglet Capture des préférences : environ 2 Mo, avec des captures plus lentes.

**Peut-il s'ouvrir directement sur une capture et se fermer ensuite ?**

Cochez « Capturer à l'ouverture, puis quitter » sur la page Général des préférences. Ouvrir sniplite lance alors une capture, et il se ferme une fois celle-ci finie (et ses épingles fermées). Lancé au démarrage de Windows, il reste dans la zone de notification ; maintenez Maj en l'ouvrant pour les préférences. En ligne de commande, `sniplite capture --once` fait de même.

**Que laisse-t-il sur mon ordinateur ?**

Il ne demande pas de droits d'administrateur et ne touche pas au registre. Modifier un réglage, ou enregistrer avec la fenêtre d'enregistrement (qui retient le dossier), crée un fichier de réglages ; supprimez-le pour revenir aux valeurs par défaut.

**Comment changer de langue ?**

sniplite suit la langue de Windows. Pour en utiliser une autre, ouvrez les préférences depuis l'icône de la zone de notification et choisissez-la dans Langue.

**Comment le mettre à jour ?**

Une fois par jour, sniplite demande à GitHub s'il existe une version plus récente. Si oui, une notification apparaît en bas à droite, et un clic suffit pour mettre à jour. Seul le numéro de version est vérifié, rien n'est envoyé ; vous pouvez désactiver cela dans les préférences. Les versions portables ne recherchent pas les mises à jour : téléchargez la nouvelle depuis [Releases](https://github.com/dark-hxx/sniplite/releases/latest). Les versions portables peuvent aussi activer **Lancer au démarrage** dans l'onglet Général des préférences : un raccourci vers l'EXE actuel est placé dans le dossier Démarrage ; après avoir déplacé l'EXE, réactivez-le.

**Comment le désinstaller ?**

Cliquez sur « Désinstaller sniplite » dans le dossier sniplite du menu Démarrer. Le programme, ses réglages et ses raccourcis sont supprimés.

**Y a-t-il une ligne de commande ?**

Oui. Lancez `sniplite help` pour la découvrir.


## Traduction en ligne

Ouvrez Traduire depuis le menu de notification pour saisir ou coller du texte, ou depuis le panneau OCR d’une capture ou d’une image épinglée. L’original et la traduction apparaissent côte à côte ; copiez le résultat avec le bouton dédié. La traduction de texte ne nécessite pas le module OCR.

Préférences → Traduire gère Google gratuit intégré et les services personnalisés Chat Completions / HTTP JSON. Renseignez l’URL, le modèle et l’authentification, puis enregistrez, testez et choisissez le service par défaut. Le texte n’est envoyé qu’à votre demande, sans bascule automatique vers un autre service. Les clés de `translate.ini` sont chiffrées pour l’utilisateur Windows actuel et doivent être ressaisies sur un autre ordinateur. La traduction de capture, « 文/A » de la barre d’outils et « Traduire » dans OCR gardent la capture ouverte : l’image traduite recouvre la sélection et une carte flottante à côté change de langues et de service, bascule original/traduit, copie le texte ou l’image, épingle ou enregistre. Déplacer ou redimensionner la sélection relance la traduction. Le fond est échantillonné et le texte ajusté aux cadres ; si le texte dépasse, seul le résultat texte est conservé. Choisissez Hors ligne (Bergamot), indiquez les langues source/cible et installez les packs nécessaires. Les modèles sont téléchargés à la demande, hors du programme d’installation de base ; aucune requête hors ligne ne bascule en ligne.

La traduction d’images regroupe localement les lignes avec line2para. L’édition portable avec OCR inclut le modèle. Les autres éditions téléchargent environ 3 Mo lors de la première traduction d’image en ligne. Pour une utilisation hors ligne, copiez le modèle au préalable dans `ocr/`. [Modèle et préparation hors ligne](line2para.md)

Après avoir sélectionné une zone, choisissez Traduire la sélection dans le menu Plus de la barre d’outils. Si OCR est absent, les paramètres d’installation du module s’ouvrent.

Traduisez le presse-papiers ou une zone depuis la barre système, avec trois raccourcis facultatifs (non attribués par défaut). CLI : `sniplite translate --text "Hello" --to fr --json`. Options : `--clipboard`, `--stdin` UTF-8, `--image` (OCR requis), `--list` ; Ctrl+C annule. `--window` / `--capture` lancent uniquement l’interface.

## Préférences

La barre par défaut affiche Rectangle, Ellipse, Ligne, Flèche, Crayon, Surligneur, Mosaïque et Texte, puis Annuler la modification, Épingler, OCR (si installé), Capture défilante, Enregistrer, Plus, Sauvegarder, Annuler et Copier. Rétablir et les outils/actions secondaires sont dans Plus. Sauvegarder reste juste avant Annuler ; Copier utilise l’icône à deux feuilles. Désactiver le repli affiche tous les éléments activés, dont Rétablir. Les réglages personnalisés sont conservés ; réinitialisez la page Capture pour appliquer les nouveaux éléments visibles par défaut.

Dans **Préférences → Capture → Barre d’annotation**, sélectionnez un outil comme le rectangle ou l’ellipse pour le déplacer vers le haut ou le bas, ou le désactiver. Les changements prennent effet à la prochaine capture. Déplacer un outil conserve son raccourci. Désactiver l’outil désactive aussi son raccourci.

Les préférences proposent dix pages dans une barre latérale : Général, Capture, Épingles, Enregistrement, Pipette, OCR, Traduire, Raccourcis, Mise à jour et À propos. La fenêtre suit le thème clair, sombre ou système. La page Enregistrement règle MP4/GIF, la fréquence d’images, le son, le compte à rebours, le curseur et les clics. Le menu de notification affiche les épingles uniquement lorsqu’il y en a, et permet de suspendre, reprendre ou arrêter un enregistrement. La règle, les graduations et le réticule sont regroupés dans le sous-menu de la règle. Mise à jour et À propos se trouvent dans les préférences. `sniplite settings record` ouvre directement la page Enregistrement ; `capture`, `pin`, `picker`, `hotkeys`, `ocr`, `translate`, `update` et `about` sont aussi acceptés.

## Le compiler soi-même

Installez [w64devkit](https://github.com/skeeto/w64devkit) (ou un autre MinGW-w64), ajoutez son dossier `bin` au PATH et lancez `build.bat` ; les programmes apparaissent dans le dossier `build`. Les sources sont dans `src` : les parties rapides sont des fichiers assembleur (`.S`), assemblés par gcc avec l'assembleur GNU, le reste est en C (`.c`). Aucune bibliothèque d'exécution C n'est liée, seulement les bibliothèques système fournies avec Windows.

## Licence

[MIT](../LICENSE)

## Logiciels libres tiers

sniplite lui-même n'utilise que les bibliothèques système de Windows. Le module facultatif de reconnaissance de texte est le travail d'autres personnes, redistribué tel quel avec leurs licences ou des liens vers celles-ci (dans le dossier `ocr` du module et sur la [page du module](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)) :

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0, Copyright (c) Microsoft Corporation, licence MIT
- Le runtime [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 14.51.36247 dont ONNX Runtime a besoin (`msvcp140.dll`, `msvcp140_1.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`), Copyright (c) Microsoft Corporation, pas open source : redistribué selon les [conditions de licence](https://visualstudio.microsoft.com/license-terms/) de Microsoft
- Les modèles PP-OCRv6 de [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR), Copyright (c) PaddlePaddle Authors, licence Apache 2.0
- Leur version ONNX vient de [RapidOCR](https://github.com/RapidAI/RapidOCR), licence Apache 2.0
