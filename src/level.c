/**
 * @file level.c
 * @brief Implementation de la gestion des niveaux.
 */

#ifndef _WIN32
    #define _POSIX_C_SOURCE 200809L
#else
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#if defined(__linux__) && !defined(_WIN32)
    #include <unistd.h>
#endif
#include "../include/level.h"
#include "../include/constants.h"
#include "../include/console_utils.h"

static FILE* open_level_file(const char *filepath) {
    if (!filepath || filepath[0] == '\0') {
        return NULL;
    }

    FILE *file = fopen(filepath, "r");
    if (file) {
        return file;
    }

    /* Fallback : chercher relativement au dossier de l'executable */
    char exePath[MAX_PATH_LEN] = {0};
    int hasExePath = 0;

#ifdef _WIN32
    DWORD len = GetModuleFileNameA(NULL, exePath, (DWORD)(sizeof(exePath) - 1));
    if (len > 0 && len < sizeof(exePath)) {
        exePath[len] = '\0';
        hasExePath = 1;
    }
#elif defined(__linux__)
    ssize_t len = readlink("/proc/self/exe", exePath, sizeof(exePath) - 1);
    if (len > 0 && len < (ssize_t)sizeof(exePath)) {
        exePath[len] = '\0';
        hasExePath = 1;
    }
#endif

    if (hasExePath) {
        char *lastSep = strrchr(exePath, '\\');
        char *slashSep = strrchr(exePath, '/');
        if (!lastSep || (slashSep && slashSep > lastSep)) {
            lastSep = slashSep;
        }
        if (lastSep) {
            char altPath[MAX_PATH_LEN * 2];
            *(lastSep + 1) = '\0';
            snprintf(altPath, sizeof(altPath), "%s%s", exePath, filepath);
            file = fopen(altPath, "r");
        }
    }

    return file;
}

static int string_compare_case_insensitive(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2)) {
            return (tolower((unsigned char)*s1) - tolower((unsigned char)*s2));
        }
        s1++;
        s2++;
    }
    return (tolower((unsigned char)*s1) - tolower((unsigned char)*s2));
}

static const char* LEVEL_PASSWORDS[TOTAL_LEVELS] = {
    "SN01",
    "SN02",
    "SN03",
    "SN04"
};

const char* level_get_password(int levelNum) {
    if (levelNum >= 1 && levelNum <= TOTAL_LEVELS) {
        return LEVEL_PASSWORDS[levelNum - 1];
    }
    return "UNKNOWN";
}

int level_verify_password(const char *password) {
    if (!password) return 0;
    for (int i = 0; i < TOTAL_LEVELS; i++) {
        if (string_compare_case_insensitive(password, LEVEL_PASSWORDS[i]) == 0) {
            return i + 1;
        }
    }
    return 0;
}

int level_load_from_file(const char *filepath, Level *level, Snoopy *snoopy) {
    FILE *file = open_level_file(filepath);
    if (!file) {
        return 0;
    }

    level->ballCount = 0;
    level->totalBirds = 0;

    for (int r = 0; r < MAP_ROWS; r++) {
        for (int c = 0; c < MAP_COLS; c++) {
            int cellVal = 0;
            if (fscanf(file, "%d", &cellVal) != 1) {
                fclose(file);
                return 0;
            }

            if (cellVal == ID_SNOOPY) {
                level->snoopySpawn.x = r;
                level->snoopySpawn.y = c;
                if (snoopy) {
                    snoopy->pos.x = r;
                    snoopy->pos.y = c;
                }
                level->matrix[r][c] = ID_EMPTY;
            } else if (cellVal == ID_BALL) {
                if (level->ballCount < MAX_BALLS) {
                    level->balls[level->ballCount].pos.x = r;
                    level->balls[level->ballCount].pos.y = c;
                    level->initialBallPositions[level->ballCount].x = r;
                    level->initialBallPositions[level->ballCount].y = c;
                    level->balls[level->ballCount].dx = (level->ballCount % 2 == 0) ? 1 : -1;
                    level->balls[level->ballCount].dy = 1;
                    level->balls[level->ballCount].active = 1;
                    level->ballCount++;
                }
                level->matrix[r][c] = ID_EMPTY;
            } else {
                level->matrix[r][c] = cellVal;
                if (cellVal == ID_BIRD) {
                    level->totalBirds++;
                }
            }
            level->initialMatrix[r][c] = level->matrix[r][c];
            level->pushedBlocks[r][c] = 0;
        }
    }

    fclose(file);
    strncpy(level->password, level_get_password(level->levelNumber), MAX_PASSWORD_LEN - 1);
    level->password[MAX_PASSWORD_LEN - 1] = '\0';

    return 1;
}

void level_reset_positions(GameState *state) {
    /* Restauration de la matrice originelle */
    for (int r = 0; r < MAP_ROWS; r++) {
        for (int c = 0; c < MAP_COLS; c++) {
            state->level.matrix[r][c] = state->level.initialMatrix[r][c];
            state->level.pushedBlocks[r][c] = 0;
        }
    }

    /* Replacer Snoopy a sa position de depart */
    state->snoopy.pos = state->level.snoopySpawn;
    state->snoopy.lastMove.x = 0;
    state->snoopy.lastMove.y = 1;
    state->snoopy.birdsCollected = 0;
    state->blinkVisible =
        (state->level.matrix[state->snoopy.pos.x][state->snoopy.pos.y] == ID_BLOCK_BLINKING) ? 0 : 1;

    /* Replacer les balles aux positions de depart */
    for (int i = 0; i < state->level.ballCount; i++) {
        state->level.balls[i].pos = state->level.initialBallPositions[i];
        state->level.balls[i].dx = (i % 2 == 0) ? 1 : -1;
        state->level.balls[i].dy = 1;
        state->level.balls[i].active = 1;
    }
}

int level_is_completed(const GameState *state) {
    return (state->snoopy.birdsCollected >= state->level.totalBirds && state->level.totalBirds > 0);
}

void level_display(const GameState *state) {
    console_set_cursor(0, 0);

    /* En-tete : Statistiques et informations */
    console_set_color(COLOR_YELLOW, COLOR_BLACK);
    printf("============================================================\n");
    printf("   LA REVANCHE DE SNOOPY  |  NIVEAU %d  |  MDP: %s\n", 
           state->level.levelNumber, state->level.password);
    printf("============================================================\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf(" Vies: ");
    console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
    for (int i = 0; i < state->snoopy.lives; i++) printf("<3 ");
    for (int i = state->snoopy.lives; i < INITIAL_LIVES; i++) printf("   ");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf(" | Score: ");
    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
    printf("%6d", state->snoopy.score);

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf(" | Temps: ");
    if (state->timeRemaining > 30) {
        console_set_color(COLOR_LIGHTCYAN, COLOR_BLACK);
    } else {
        console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
    }
    printf("%3ds", state->timeRemaining);

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf(" | Oiseaux: ");
    console_set_color(COLOR_YELLOW, COLOR_BLACK);
    printf("%d/%d\n", state->snoopy.birdsCollected, state->level.totalBirds);
    console_reset_color();

    /* Bordure superieure */
    console_set_color(COLOR_LIGHTBLUE, COLOR_BLACK);
    printf("+");
    for (int c = 0; c < MAP_COLS * 2 + 1; c++) printf("-");
    printf("+\n");

    /* Affichage de la matrice */
    for (int r = 0; r < MAP_ROWS; r++) {
        console_set_color(COLOR_LIGHTBLUE, COLOR_BLACK);
        printf("| ");

        for (int c = 0; c < MAP_COLS; c++) {
            /* 1. Priorite : Affichage de Snoopy */
            if (state->snoopy.pos.x == r && state->snoopy.pos.y == c) {
                console_set_color(COLOR_WHITE, COLOR_BLUE);
                printf("%c ", CHAR_SNOOPY);
                continue;
            }

            /* 2. Affichage des balles */
            int hasBall = 0;
            for (int b = 0; b < state->level.ballCount; b++) {
                if (state->level.balls[b].active &&
                    state->level.balls[b].pos.x == r &&
                    state->level.balls[b].pos.y == c) {
                    console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
                    printf("%c ", CHAR_BALL);
                    hasBall = 1;
                    break;
                }
            }
            if (hasBall) continue;

            /* 3. Affichage des blocs et elements du decor */
            int cell = state->level.matrix[r][c];
            switch (cell) {
                case ID_EMPTY:
                    console_set_color(COLOR_DARKGRAY, COLOR_BLACK);
                    printf(". ");
                    break;
                case ID_BLOCK_BREAKABLE:
                    console_set_color(COLOR_BROWN, COLOR_BLACK);
                    printf("%c ", CHAR_BLOCK_BREAK);
                    break;
                case ID_BLOCK_AUTO_PUSH:
                    console_set_color(COLOR_LIGHTMAGENTA, COLOR_BLACK);
                    printf("%c ", CHAR_BLOCK_AUTO);
                    break;
                case ID_BLOCK_TRAP:
                    console_set_color(COLOR_RED, COLOR_BLACK);
                    printf("%c ", CHAR_BLOCK_TRAP);
                    break;
                case ID_BLOCK_INVINCIBLE:
                    console_set_color(COLOR_DARKGRAY, COLOR_WHITE);
                    printf("%c ", CHAR_BLOCK_INVINC);
                    break;
                case ID_BLOCK_BLINKING:
                    if (state->blinkVisible) {
                        console_set_color(COLOR_LIGHTCYAN, COLOR_BLACK);
                        printf("%c ", CHAR_BLOCK_BLINK);
                    } else {
                        console_set_color(COLOR_DARKGRAY, COLOR_BLACK);
                        printf(". ");
                    }
                    break;
                case ID_BLOCK_PUSHABLE:
                    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
                    printf("%c ", CHAR_BLOCK_PUSH);
                    break;
                case ID_BIRD:
                    console_set_color(COLOR_YELLOW, COLOR_BLACK);
                    printf("%c ", CHAR_BIRD);
                    break;
                default:
                    console_set_color(COLOR_WHITE, COLOR_BLACK);
                    printf("? ");
                    break;
            }
        }

        console_set_color(COLOR_LIGHTBLUE, COLOR_BLACK);
        printf("|\n");
    }

    /* Bordure inferieure */
    printf("+");
    for (int c = 0; c < MAP_COLS * 2 + 1; c++) printf("-");
    printf("+\n");

    /* Guide des commandes rapides */
    console_set_color(COLOR_DARKGRAY, COLOR_BLACK);
    printf(" Fleches: Bouger | Espace/B: Casser | P: Pause | S/K: Sauver | Echap: Menu\n");
    if (state->isPaused) {
        console_set_color(COLOR_WHITE, COLOR_RED);
        printf(" *** PARTIE EN PAUSE ('P': Reprendre | 'Echap': Menu) ***\n");
    } else {
        printf("                                                         \n");
    }
    console_reset_color();
}
