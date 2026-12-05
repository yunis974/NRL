# DEVLOG — NRL (Node Rendering Library)

Journal de bord du projet, pour les humains **et** les agents IA qui passent après.
À lire avant de toucher au code. À mettre à jour à chaque étape de travail.

---

## 1. Vue d'ensemble

- **NRL** est une petite bibliothèque C++ d'UI basée sur un **arbre de nodes**, construite sur **SDL3** (rendu avec `SDL_Renderer`).
- **Cible** : les menus de **PemuOS**, une mini console d'émulation (frontend libretro + melonDS) sur **Raspberry Pi Compute Module 5**, Linux minimal **Buildroot**, **sans X11 ni Wayland** (SDL3 en backend **KMSDRM**). On développe sur PC (Arch Linux), puis on teste sur le Pi : le code doit marcher sur les deux.
- **Contrôles** : pas de souris sur la console, seulement manette / boutons. Tout doit se naviguer au clavier ou à la manette.
- **Règles du projet** :
  - C++ **simple et lisible** : classes, héritage, virtuelles, `std::vector`, `std::string`, `std::unique_ptr`. Pas de templates complexes, pas de métaprogrammation, pas d'ECS, pas de micro-optimisations. Entre élégant et évident, on prend **l'évident**.
  - **Dépendances** : SDL3, SDL3_ttf, SDL3_image. Rien d'autre.
  - **Style du dépôt** : fichiers en minuscules (`include/xxx.hpp` + `src/xxx.cpp`), méthodes en PascalCase (`Render`, `SetText`), membres en camelCase, accolades à la ligne, petits commentaires `//` en anglais dans le code.
  - Pas de chemin codé en dur vers `/usr/share/...` : les ressources sont passées par chemin.
  - Ne pas changer de backend de rendu, ne pas réorganiser le dépôt sans en parler au propriétaire.

---

## 2. Architecture

### Fichiers

| Fichier | Rôle |
|---|---|
| `include/type.h` | Structures de base : `Position`, `Scale`, `Transform` (position relative au parent + taille), `Color`, `Style` (couleur, opacité, visibilité). |
| `include/node.hpp`, `src/node.cpp` | `Node` : classe de base. Transform, style, parent, enfants, position globale, rendu récursif. |
| `include/window.hpp`, `src/window.cpp` | `Window` : node racine. Crée la fenêtre SDL + le renderer, efface l'écran avec `style.color`. Option plein écran. |
| `include/text.hpp`, `src/text.cpp` | `Text` : texte SDL3_ttf rendu dans une texture. Police passée par chemin. `SetText` / `SetColor` / `SetSize`. `transform.scale` = taille du texte rendu. |
| `include/image.hpp`, `src/image.cpp` | `Image` : PNG/JPG via SDL3_image. Taille donnée, taille d'origine (`scale` = {0,0}) ou une seule dimension (l'autre garde le ratio). |
| `include/rect.hpp`, `src/rect.cpp` | `Rect` : rectangle plein ou contour (`thickness`), coins arrondis (`radius`). |
| `include/line.hpp`, `src/line.cpp` | `Line` : ligne entre deux points, épaisseur possible. `transform.position` = départ, `delta` = arrivée relative au départ. |
| `include/circle.hpp`, `src/circle.cpp` | `Circle` : cercle plein ou anneau. **`transform.position` = centre.** |
| `include/button.hpp`, `src/button.cpp` | `Button` : un `Rect` arrondi + un `Text` centré (enfants). État focus (couleurs différentes), `std::function<void()> onPress`. |
| `include/menu.hpp`, `src/menu.cpp` | `Menu` : liste verticale (ou horizontale) de `Button`, un seul a le focus. `HandleEvent()` gère clavier + manette, `onBack` pour le retour. |
| `include/main.hpp` | Ancien header utilitaire, inutilisé pour l'instant (gardé tel quel). |
| `examples/main.cpp` | La démo (un seul `.cpp` autorisé dans `examples/`). |
| `assets/` | Ressources de la démo (police DejaVu Sans + sa licence, image de test). Copié à côté de l'exécutable par CMake. |

### Comment marche l'arbre

- **Possession** : chaque node possède ses enfants dans un `std::vector<std::unique_ptr<Node>>`. `AddChild(std::move(ptr))` donne l'enfant au parent et renvoie un pointeur brut (toujours possédé par le parent). `RemoveChild(ptr)` le détruit. Détruire un node détruit tout son sous-arbre.
- **Dessin** : `Render()` (non virtuelle) → si `style.visible` est faux, on s'arrête (les enfants ne sont pas dessinés). Sinon `Draw()` (virtuelle, dessine le node lui-même) puis `Render()` de chaque enfant, dans l'ordre d'ajout. Donc : parent d'abord, enfants par-dessus.
- **Position** : `transform.position` est relative au parent. `GetGlobalPosition()` additionne les positions en remontant **toute** la chaîne des parents.
- **Opacité** : `GetGlobalOpacity()` multiplie les opacités de toute la chaîne. Baisser l'opacité d'un parent estompe tout son sous-arbre.
- **Window** est la racine : ses enfants commencent en (0,0). Son destructeur détruit les enfants **avant** le renderer (les textures doivent mourir avant lui).
- **Menus** : un `Menu` place ses boutons les uns sous les autres. Il garde des pointeurs bruts vers ses boutons (`buttons`), mais ce sont ses `children` qui les possèdent. Dans la démo, un pointeur `activeMenu` désigne le seul menu qui reçoit les événements ; changer d'écran = cacher un menu, en montrer un autre, changer `activeMenu`.
- **Résolution** : `Window` utilise `SDL_SetRenderLogicalPresentation` (letterbox). On place tout en coordonnées « logiques » (la taille donnée à la fenêtre), SDL met à l'échelle vers l'écran réel. Pratique en plein écran sur le Pi.

---

## 3. Compiler et lancer

### Sur PC (Arch Linux)

Paquets : `cmake`, `sdl3`, `sdl3_ttf`, `sdl3_image`.

```bash
cmake -S . -B build
cmake --build build
./build/nrl_example                      # fenêtre 800x480
```


**Exemple** : il ouvre seulement une fenêtre vide (les options `--fullscreen` / `--assets` ont été retirées avec l'ancienne démo).

**Tester sans écran** (utile pour un agent) : `SDL_VIDEO_DRIVER=offscreen` fonctionne. Pour vérifier le rendu, on peut lire l'image avec `SDL_RenderReadPixels` + `IMG_SavePNG`. Pour simuler des touches sans modifier la démo : recompiler `examples/main.cpp` avec un petit fichier qui définit `__wrap_SDL_PollEvent` / `__wrap_SDL_RenderPresent` et lier avec `-Wl,--wrap=SDL_PollEvent -Wl,--wrap=SDL_RenderPresent` (c'est comme ça que la démo a été testée, ce harnais n'est pas dans le dépôt).

### Sur le Raspberry Pi (Buildroot)

- Activer dans Buildroot : `BR2_PACKAGE_SDL3` avec le support **KMSDRM** (et OpenGL ES / Mesa pour l'accélération), `sdl3_ttf`, `sdl3_image` (avec le support PNG/JPG). Si ces paquets ne sont pas encore dans ta version de Buildroot, il faudra les ajouter en paquets externes.
- Compiler avec la toolchain Buildroot (CMake + `pkg-config` de Buildroot, par exemple via le fichier `output/host/share/buildroot/toolchainfile.cmake`).
- Copier l'exécutable **et** le dossier `assets/` sur la cible.
- Pas besoin de X11/Wayland. Si SDL ne choisit pas le bon driver tout seul : `SDL_VIDEO_DRIVER=kmsdrm`.

---

## 4. Journal des modifications

(les plus récentes en haut)

### 2026-11-24 — Exemple réduit au minimum

**Fait**
- `examples/main.cpp` réduit au strict minimum, à la demande du propriétaire : `SDL_Init`, un `Window` vide 800x480, la boucle d'événements (fermeture de la fenêtre), `Render()` + `SDL_RenderPresent`, `SDL_Quit`. Plus de menus, de texte, de manette ni d'options `--fullscreen` / `--assets`.
- README mis à jour en conséquence. L'ancienne démo complète n'avait jamais été commitée : elle n'existe plus.

### 2026-11-24 — Étapes 5 à 7 : Button, Menu, démo, README

**Fait**
- `Button` : focus (fond clair + texte foncé quand sélectionné), `onPress`, `SetLabel`, `Press()`. Le texte est recentré à chaque frame dans `Draw()`, donc changer le label ou la taille du bouton marche directement.
- `Menu` : navigation haut/bas (gauche/droite si `horizontal`), boucle en fin de liste (`wrap`), validation, retour (`onBack`), `Clear()` pour reconstruire une liste (future liste de jeux). Un menu invisible ignore les événements.
- Manette : `SDL_INIT_GAMEPAD`, ouverture des manettes sur `SDL_EVENT_GAMEPAD_ADDED` (dans la démo).
- Démo `examples/main.cpp` : titre, sous-titre, lignes, cercles, panneau arrondi avec image + description de l'entrée sélectionnée, menu principal (Jouer, Bibliothèque, Options, Quitter), sous-menu Options (couleur du fond, opacité du panneau = démonstration de l'opacité héritée, Retour). « Quitter » ferme l'application. Options `--fullscreen` et `--assets`.
- Limitation à ~60 FPS avec `SDL_Delay` en plus du vsync (le vsync n'est pas garanti partout).
- README mis à jour (fonctionnalités, dépendances, options, structure).
- Testé hors écran avec un scénario de touches : navigation, sous-menu, retour, opacité, message de statut, et sortie par « Quitter ». Test aussi avec `--fullscreen` et avec un dossier de ressources inexistant (message d'erreur, pas de crash).

**Décisions**
- Validation manette = bouton **SOUTH** (le bouton du bas : A sur une manette Xbox) + Start. Retour = **EAST**. Attention : sur une manette au placement Nintendo, SDL appelle « south » le bouton du bas, qui est marqué B. À ajuster selon la manette de la console.
- Validation / retour ignorent la répétition des touches clavier (garder Entrée appuyé ne valide qu'une fois), la navigation l'accepte (garder la flèche fait défiler).
- Pas de gestion de la souris dans `Menu` : la console n'en a pas.
- Pas de « gestionnaire de focus » générique : un pointeur `activeMenu` dans le `main` suffit.

### 2026-11-24 — Étapes 2 à 4 : Text, Image, formes

**Fait**
- `Text` : écrit de zéro (le `text.hpp` existant était vide). Corrige les bugs de l'ancien `TextWidget` : `y` utilisait `position.x`, police codée en dur, offset parent sur un seul niveau.
- `Image` : chargement via `IMG_LoadTexture`, `Load()` pour changer d'image (jaquettes), teinte + opacité.
- `Rect`, `Line`, `Circle`.
- Vérifié avec un rendu hors écran (driver `offscreen` + `SDL_RenderReadPixels`) : positions imbriquées, opacité, invisibilité, ratio d'image OK.

**Décisions**
- Le texte est rendu **en blanc** puis teinté avec `SDL_SetTextureColorMod` : changer la couleur ne recrée pas la texture. Seuls `SetText` et `SetSize` la recréent, et immédiatement (pour que `transform.scale` soit à jour tout de suite, utile pour centrer).
- Chaque `Text` ouvre sa propre police (`TTF_OpenFont`). Simple ; à mutualiser plus tard si on a des centaines de textes.
- Coins arrondis, cercles et contours épais sont dessinés **ligne de pixels par ligne de pixels** avec `SDL_RenderFillRect` : un seul principe, facile à relire, pas de géométrie compliquée. Pas d'anti-aliasing.
- Ligne épaisse = un quadrilatère via `SDL_RenderGeometry`.

### 2026-11-24 — Étapes 0 et 1 : build, Window et Node

**Fait**
- `CMakeLists.txt` : ajout de SDL3_ttf et SDL3_image (pkg-config), warnings `-Wall -Wextra` sur la lib et l'exemple, export de `compile_commands.json`, copie de `assets/` à côté de l'exécutable.
- `type.h` : valeurs par défaut sur tous les champs (pour les designated initializers), ajout de `Color` et `Style`.
- `Node` : enfants en `unique_ptr`, `AddChild` / `RemoveChild` / `GetChildren`, `GetGlobalPosition()` sur toute la chaîne, `GetGlobalOpacity()`, `Render()` (non virtuelle) + `Draw()` (virtuelle), `id` initialisé à 0.
- `Window` : corrigé le test après `SDL_CreateRenderer` (testait `sdlWindow`), le renderer est maintenant détruit, ajout de `#pragma once`, paramètre `fullscreen`, présentation logique letterbox, vsync, curseur caché en plein écran, `Draw()` efface l'écran.
- `assets/` : police DejaVu Sans (+ licence) et une image de test `cartridge.png` (générée).

**Décisions**
- `Render()` / `Draw()` séparés : `Render()` gère visibilité + enfants une seule fois dans `Node`, chaque type de node n'a qu'à écrire `Draw()`. Validé par le propriétaire.
- `-Wno-missing-field-initializers` : GCC avertit à chaque designated initializer incomplet (`Transform{ .scale{...} }`), alors que c'est le style voulu.
- `AddChild` renvoie `Node*` (pas de template) : pour garder un pointeur typé, on fait `Text* t = ptr.get();` avant le `std::move`.

---

## 5. Tâches

- [x] Build : SDL3_ttf + SDL3_image, warnings
- [x] `Node` : enfants, position globale, opacité, visibilité
- [x] `Window` : corrections, plein écran
- [x] `Text`
- [x] `Image`
- [x] Formes : `Rect` (plein, contour, coins arrondis), `Line`, `Circle`
- [x] `Button` (focus + action)
- [x] `Menu` (navigation clavier / manette)
- [x] Démo complète
- [x] README à jour
- [ ] Tester sur le Raspberry Pi CM5 (KMSDRM, plein écran, vraie manette / boutons)
- [ ] Vérifier le mapping des boutons de la manette de la console

**Idées pour plus tard**
- [ ] Liste de jeux qui défile (plus d'entrées que l'écran) : un `Menu` dont la position suit l'élément sélectionné
- [ ] Grille de jaquettes (navigation 2D haut/bas/gauche/droite)
- [ ] Stick analogique de la manette (avec un seuil) et répétition quand on garde la croix appuyée
- [ ] Cache de polices partagé (une seule ouverture par fichier + taille)
- [ ] Texte sur plusieurs lignes (`TTF_RenderText_Blended_Wrapped`) et alignement
- [ ] Petites animations (fondu, glissement) avec `SDL_GetTicks()`
- [ ] Plusieurs exemples dans `examples/` (un exécutable par fichier)

---

## 6. Problèmes connus / limites

- Formes sans anti-aliasing (bords un peu crénelés sur les arrondis et les cercles).
- Pas de retour à la ligne automatique dans `Text` : une ligne trop longue dépasse de son parent.
- Ne pas appeler `Menu::Clear()` ou `RemoveChild()` sur un bouton **depuis son propre `onPress`** : le bouton (et la lambda en cours d'exécution) serait détruit pendant l'appel. Faire le changement après, dans la boucle principale.
- `RemoveChild()` sur un bouton d'un `Menu` laisse un pointeur invalide dans le menu : passer par `Menu::Clear()`.
- Pas de clipping : un enfant qui sort de son parent est quand même dessiné.
- Manette testée uniquement par le code (événements SDL), pas encore avec une vraie manette. Le stick analogique n'est pas géré.
- Pas encore testé sur le Pi.
- `examples/` ne peut contenir qu'un seul `.cpp` (limitation du CMake actuel).
