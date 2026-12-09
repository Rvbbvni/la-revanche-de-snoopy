# Guide de Compilation et d'Exécution — La Revanche de Snoopy

Ce guide explique pas à pas comment compiler, tester et lancer le jeu **La Revanche de Snoopy** (langage C standard **C99**, sans bibliothèque graphique externe) sur **Windows**, **Linux / WSL** et **macOS**.

---

## 1. Prérequis

Selon votre environnement, l'un des outils suivants suffit :
- **Windows** : MinGW (`gcc`), CLion (qui inclut MinGW + CMake), ou CMake + MSVC / Visual Studio.
- **Linux / WSL** : `gcc` (et optionnellement `make` ou `cmake`).
- **macOS** : Xcode Command Line Tools (`xcode-select --install`) donnant accès à `gcc`/`clang` et `make` (ou `cmake`).

> **Important :** Ouvrez toujours le terminal **à la racine du projet** (le dossier contenant `src/`, `include/` et `levels/`) afin que les fichiers de niveaux (`levels/level1.txt` à `level4.txt`) et le fichier des scores (`scores.txt`) soient trouvés directement.

---

## 2. Lancer rapidement selon votre système

### Option A — Sous Windows (CMD ou PowerShell)

1. Ouvrez un terminal dans le dossier du projet.
2. Lancez le script automatique :
   ```cmd
   build.bat
   ```
   *(Le script détecte automatiquement `gcc` dans le `PATH` ou celui de CLion, ou bascule sur `cmake` si `gcc` n'est pas trouvé.)*
3. Démarrez le jeu :
   ```cmd
   snoopy_game.exe
   ```

> **Si vous utilisez CLion sous Windows :**
> Ouvrez simplement le dossier du projet dans CLion (`CMakeLists.txt` est configuré pour C99), sélectionnez la cible `snoopy_game` et cliquez sur **Run**.  
> ⚠️ **Astuce CLion** : activez *"Emulate terminal in the output console"* dans *Run/Debug Configurations* (ou lancez `snoopy_game.exe` dans PowerShell/CMD), car la console intégrée par défaut de certains IDE gère mal les touches fléchées et l'effacement d'écran (`cls` / séquences ANSI).

---

### Option B — Sous Linux / WSL / macOS

#### Avec `make` (recommandé sur Linux/macOS)
```bash
make
./snoopy_game
```

#### Ou avec le script `build.sh`
```bash
./build.sh
./snoopy_game
```
*(Si le script n'a pas les droits d'exécution après un téléchargement ZIP : `bash build.sh` ou `chmod +x build.sh && ./build.sh`.)*

---

### Option C — Avec CMake (Windows, Linux, macOS)

```bash
cmake -B build
cmake --build build
```

Puis lancez l'exécutable généré :
- **Windows (PowerShell / CMD)** :
  ```powershell
  .\build\snoopy_game.exe
  ```
  *(Avec Visual Studio multi-config : `.\build\Debug\snoopy_game.exe`)*
- **Linux / WSL / macOS** :
  ```bash
  ./build/snoopy_game
  ```

*(Lors de la compilation CMake, le dossier `levels/` est automatiquement copié à côté de l'exécutable.)*

---

## 3. Lancer les tests automatisés

Une suite de **6 tests unitaires et d'intégration** (`tests/test_snoopy.c`) vérifie :
- le chargement et la résolvabilité des 4 niveaux (parcours BFS),
- la règle de poussée unique (`+`) et le glissement automatique (`>`),
- les rebonds et collisions des balles,
- les blocs clignotants (`~`), les contrôles et la pause,
- la sauvegarde/chargement complet et la réinitialisation après perte de vie,
- les mots de passe et le classement Top 5 des scores.

Pour exécuter les tests :
- **Via Make** :
  ```bash
  make test
  ```
- **Via CMake / CTest** :
  ```bash
  ctest --test-dir build --output-on-failure
  ```
Message attendu : `All Snoopy unit/integration tests passed!`

---

## 4. Commandes et Accès rapide (Soutenance)

### Commandes en jeu
| Touche | Action |
|---|---|
| **Flèches directionnelles** | Déplacer Snoopy (Haut, Bas, Gauche, Droite) |
| **`Espace` ou `B`** | Casser un bloc `#` situé devant Snoopy |
| **`P`** | Mettre en Pause / Reprendre |
| **`S` ou `K`** | Sauvegarder la partie (demande un nom de fichier puis revient au menu) |
| **`Echap`** | Quitter la partie vers le menu principal |

### Mots de passe des niveaux (Option `[4]` du menu principal)
| Niveau | Mot de passe | Nouveauté |
|---|---|---|
| Niveau 1 | `SN01` | Blocs cassables (`#`) et 1 balle (`O`) |
| Niveau 2 | `SN02` | Blocs flèches auto (`>`) et poussables (`+`) |
| Niveau 3 | `SN03` | Blocs pièges mortels (`X`) et invincibles (`=`) |
| Niveau 4 | `SN04` | Blocs clignotants (`~`) et 2 balles (`O`) |

*(Les mots de passe sont insensibles à la casse : `sn02` ou `SN02` fonctionnent.)*

---

## 5. Résolution des problèmes courants

1. **« Impossible de charger le fichier du niveau »**  
   Assurez-vous de lancer l'exécutable depuis le dossier contenant le sous-dossier `levels/` (ou compilez avec CMake qui copie `levels/` à côté du binaire).
2. **Les flèches ou l'affichage réagissent mal dans l'IDE**  
   Exécutez le programme directement dans un vrai terminal (**Windows Terminal / CMD / PowerShell** sous Windows, ou le terminal système sous Linux/macOS) plutôt que dans la console de sortie d'un IDE.
3. **Les sauvegardes ne se retrouvent pas**  
   Les fichiers de sauvegarde (ex. `save1.txt`) et `scores.txt` sont enregistrés dans le **répertoire courant** d'où vous lancez le jeu.
