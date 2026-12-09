# La Revanche de Snoopy

Jeu d'arcade et de reflexion en mode console inspire de **Snoopy's Magic Show**, developpe en C (Windows, Linux et macOS).

Guidez Snoopy a travers 4 niveaux remplis d'obstacles, de pieges et de balles rebondissantes pour sauver les 4 oiseaux situes aux coins du plateau avant la fin du chronometre de 120 secondes.

> **Pour lancer et tester le projet facilement** : consultez le guide detaille pas a pas dans [GUIDE_EXECUTION.md](GUIDE_EXECUTION.md).

---

## Structure du Jeu

```text
la-revanche-de-snoopy/
├── include/
│   ├── constants.h        # Dimensions de la grille (10x20), identifiants, touches, couleurs
│   ├── types.h            # Structures de donnees (Position, Snoopy, Ball, Level, GameState)
│   ├── console_utils.h    # Utilitaires console (couleurs, curseur, clavier non-bloquant, horloge)
│   ├── level.h            # Chargement et affichage des niveaux
│   ├── snoopy.h           # Deplacements, collisions, casse et poussee de blocs
│   ├── ball.h             # Physique diagonale des balles et rebonds sur les murs
│   ├── save.h             # Sauvegarde/chargement de partie et meilleurs scores
│   ├── menu.h             # Menus, regles, mots de passe et ecrans de fin
│   └── game.h             # Boucle principale temps reel et transitions de niveaux
├── src/
│   ├── console_utils.c
│   ├── level.c
│   ├── snoopy.c
│   ├── ball.c
│   ├── save.c
│   ├── menu.c
│   ├── game.c
│   └── main.c
├── levels/
│   ├── level1.txt         # Niveau 1 : Blocs cassables (#) et balle rebondissante (O)
│   ├── level2.txt         # Niveau 2 : Blocs a glissement auto (>) et poussables (+)
│   ├── level3.txt         # Niveau 3 : Blocs pieges mortels (X) et blocs invincibles (=)
│   └── level4.txt         # Niveau 4 : Blocs clignotants (~) et 2 balles simultanees (O)
├── CMakeLists.txt         # Configuration de compilation CMake (C99 + tests)
├── Makefile               # Compilation et tests via GNU Make / MinGW
├── build.bat              # Script de compilation rapide sous Windows
├── build.sh               # Script de compilation rapide sous Linux / WSL / macOS
├── GUIDE_EXECUTION.md     # Guide complet de compilation, lancement et depannage (FR)
├── tests/                 # Suite de tests unitaires et d'integration
└── README.md
```

---

## Compilation et Lancement

### Avec CMake (Recommande — Windows, Linux, macOS)

1. **Configurer, compiler et tester** :
   ```bash
   cmake -B build
   cmake --build build
   ctest --test-dir build --output-on-failure
   ```

2. **Lancer le jeu** :
   - **Windows (PowerShell / CMD)** :
     ```powershell
     .\build\snoopy_game.exe
     ```
     *(Avec Visual Studio multi-config : `.\build\Debug\snoopy_game.exe`)*
   - **Linux / WSL / macOS** :
     ```bash
     ./build/snoopy_game
     ```

*(Le dossier `levels/` est automatiquement copie a cote de l'executable lors de la compilation CMake. Vous pouvez aussi ouvrir directement le dossier dans CLion ou tout autre IDE compatible CMake.)*

### Compilation directe sans CMake (Optionnel)

- **Via Make (Linux / WSL / macOS / MinGW)** :
  ```bash
  make
  make test
  ./snoopy_game
  ```
- **Windows** :
  ```cmd
  build.bat
  snoopy_game.exe
  ```
- **Linux / WSL / macOS** :
  ```bash
  ./build.sh
  ./snoopy_game
  ```

---

## Commandes en Jeu

| Action | Touches |
|---|---|
| **Haut** | Flèche Haut |
| **Bas** | Flèche Bas |
| **Gauche** | Flèche Gauche |
| **Droite** | Flèche Droite |
| **Casser un bloc** | `Espace` ou `B` |
| **Pause / Reprendre** | `P` |
| **Sauvegarder la partie** | `S` (ou `K`) |
| **Quitter vers menu** | `Echap` |

---

## Niveaux et Mots de Passe

| Niveau | Mot de Passe | Particularites |
|---|---|---|
| **Niveau 1** | `SN01` | Blocs cassables simples et 1 balle |
| **Niveau 2** | `SN02` | Blocs fleches a glissement automatique et blocs poussables |
| **Niveau 3** | `SN03` | Couloirs etroits, blocs invincibles et pieges mortels |
| **Niveau 4** | `SN04` | Blocs clignotants et 2 balles en simultane |

---

## Fonctionnalites

- Grille **10x20** en console coloree avec controles temps reel (sans appuyer sur `Entree`).
- Chronometre de **120 secondes** par niveau et calcul du score (`Temps restant x 100`).
- **3 vies** par partie avec reinitialisation propre du niveau en cas de contact avec une balle, un piege ou a l'expiration du temps.
- **Sauvegarde et chargement** complets d'une partie en cours (`S` ou `K` en jeu, option `[3]` au menu).
- **Tableau des 5 meilleurs scores** sauvegarde automatiquement dans `scores.txt`.
