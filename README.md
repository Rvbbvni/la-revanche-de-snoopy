# Projet Langage C - ING3 Semestre 1 : La Revanche de Snoopy

Projet universitaire d'ingenierie (ECE Paris) implementant le celebre jeu **Snoopy's Magic Show** en mode console texte sous Windows en langage C standard (C99).

---

## 📁 Architecture du Projet

```text
la_revanche_de_snoopy/
├── include/
│   ├── constants.h        # Dimensions de la grille (10x20), codes elements, touches, couleurs
│   ├── types.h            # Structures de donnees (Position, Snoopy, Ball, Level, GameState)
│   ├── console_utils.h    # Fonctions utilitaires console (couleurs, curseur, getch non-bloquant)
│   ├── level.h            # Chargement des fichiers niveaux, affichage de la grille, resolution
│   ├── snoopy.h           # Deplacements, gestion des collisions, casse de blocs, poussee
│   ├── ball.h             # Physique diagonale des balles, rebonds muraux, collisions
│   ├── save.h             # Sauvegarde/chargement d'etat complet et gestion des high scores
│   ├── menu.h             # Menus interactifs, affichage des regles, mots de passe, scores
│   └── game.h             # Boucle de jeu temps reel, timer 120s, transitions de niveaux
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
│   ├── level1.txt         # Niveau 1 : Introduction blocs cassables (#) et oiseau (B)
│   ├── level2.txt         # Niveau 2 : Blocs a deplacement automatique (>) et case par case (+)
│   ├── level3.txt         # Niveau 3 : Blocs pieges mortels (X) et blocs invincibles (=)
│   └── level4.txt         # Niveau 4 : Blocs clignotants (~) et 2 balles simultanees (O)
├── Makefile               # Compilation pour MinGW / GNU Make
├── build.bat              # Script batch de compilation directe pour Windows
└── README.md
```

---

## ⚙️ Compilation et Execution

### 🐧 Sous Linux / WSL (Ubuntu Bash)
1. **Compilation via le script shell** :
   ```bash
   ./build.sh
   ```
   *(ou simplement `make`)*

2. **Lancement du jeu** :
   ```bash
   ./snoopy_game
   ```

---

### 🪟 Sous Windows (CMD / PowerShell)
1. **Compilation via le script batch** :
   ```cmd
   build.bat
   ```
   *(ou `mingw32-make`)*

2. **Lancement du jeu** :
   ```cmd
   snoopy_game.exe
   ```

---

## 🎮 Commandes en Jeu

| Action | Touches |
|---|---|
| **Haut** | Flèche Haut ou `Z` |
| **Bas** | Flèche Bas, `S` ou `X` |
| **Gauche** | Flèche Gauche ou `Q` |
| **Droite** | Flèche Droite ou `D` |
| **Casser un bloc** | `Espace` ou `B` |
| **Pause** | `P` |
| **Sauvegarde rapide** | `K` |
| **Quitter vers menu** | `Echap` |

---

## 🔑 Mots de Passe des Niveaux

| Niveau | Mot de Passe | Specialite / Nouveaute |
|---|---|---|
| **Niveau 1** | `SN01` | Blocs cassables simples |
| **Niveau 2** | `SN02` | Blocs fleches a poussee automatique & case par case |
| **Niveau 3** | `SN03` | Blocs pieges mortels et passages etroits |
| **Niveau 4** | `SN04` | Blocs clignotants et 2 balles en jeu |

---

## 🏆 Criteres de Notation Respectes
* **Modularite** : Separation stricte des declarations (`include/*.h`) et implementations (`src/*.c`).
* **Commentaires normalises** : Tous les prototypes en header sont documentes au format standard precisant les parametres `[in]`, `[out]`, `[in,out]` et `@return`.
* **Cahier des charges complet** :
  * Matrice 10x20 en console sans bibliotheque graphique.
  * Pas de touche "Entree" requise pour se deplacer (`_kbhit` / `_getch`).
  * Balle se deplacant exclusivement en diagonale avec rebond uniquement sur les murs.
  * Chronometre de 120 secondes avec calcul du score : `Temps restant * 100`.
  * Sauvegarde complete de la position de tous les elements et reprise.
  * Menu 6 options, affichage des regles et gestion des mots de passe.
