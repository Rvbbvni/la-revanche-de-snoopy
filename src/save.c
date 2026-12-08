/**
 * @file save.c
 * @brief Implementation des sauvegardes/chargements et gestion des high scores.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include "../include/save.h"
#include "../include/constants.h"
#include "../include/level.h"

int save_game(const char *filename, const GameState *state) {
    if (!filename || !state || state->level.ballCount < 0 ||
        state->level.ballCount > MAX_BALLS) return 0;

    FILE *f = fopen(filename, "w");
    if (!f) return 0;

    /* En-tete : niveau, vies, score, temps restant, oiseaux */
    fprintf(f, "%d %d %d %d %d\n",
            state->level.levelNumber,
            state->snoopy.lives,
            state->snoopy.score,
            state->timeRemaining,
            state->snoopy.birdsCollected);

    /* Position de Snoopy et derniere direction */
    fprintf(f, "%d %d %d %d\n",
            state->snoopy.pos.x, state->snoopy.pos.y,
            state->snoopy.lastMove.x, state->snoopy.lastMove.y);

    /* Position et etat des balles */
    fprintf(f, "%d\n", state->level.ballCount);
    for (int i = 0; i < state->level.ballCount; i++) {
        fprintf(f, "%d %d %d %d %d\n",
                state->level.balls[i].pos.x,
                state->level.balls[i].pos.y,
                state->level.balls[i].dx,
                state->level.balls[i].dy,
                state->level.balls[i].active);
    }

    /* Sauvegarde de la matrice 10x20 des elements restants */
    for (int r = 0; r < MAP_ROWS; r++) {
        for (int c = 0; c < MAP_COLS; c++) {
            fprintf(f, "%d ", state->level.matrix[r][c]);
        }
        fprintf(f, "\n");
    }

    /* Etat etendu : clignotement, spawn initial, balles initiales, blocs pousses, matrice initiale */
    fprintf(f, "%d %d %d\n",
            state->blinkVisible ? 1 : 0,
            state->level.snoopySpawn.x,
            state->level.snoopySpawn.y);

    for (int i = 0; i < state->level.ballCount; i++) {
        fprintf(f, "%d %d\n",
                state->level.initialBallPositions[i].x,
                state->level.initialBallPositions[i].y);
    }

    for (int r = 0; r < MAP_ROWS; r++) {
        for (int c = 0; c < MAP_COLS; c++) {
            fprintf(f, "%d ", state->level.pushedBlocks[r][c] ? 1 : 0);
        }
        fprintf(f, "\n");
    }

    for (int r = 0; r < MAP_ROWS; r++) {
        for (int c = 0; c < MAP_COLS; c++) {
            fprintf(f, "%d ", state->level.initialMatrix[r][c]);
        }
        fprintf(f, "\n");
    }

    fclose(f);
    return 1;
}

static int read_int(FILE *file, int *value) {
    char token[64];
    char *end = NULL;

    if (fscanf(file, "%63s", token) != 1) return 0;

    errno = 0;
    long parsed = strtol(token, &end, 10);
    if (errno == ERANGE || end == token || *end != '\0' ||
        parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }

    *value = (int)parsed;
    return 1;
}

static int is_valid_saved_cell(int cell) {
    switch (cell) {
        case ID_EMPTY:
        case ID_BLOCK_BREAKABLE:
        case ID_BLOCK_AUTO_PUSH:
        case ID_BLOCK_TRAP:
        case ID_BLOCK_INVINCIBLE:
        case ID_BLOCK_BLINKING:
        case ID_BLOCK_PUSHABLE:
        case ID_BIRD:
            return 1;
        default:
            return 0;
    }
}

int load_game(const char *filename, GameState *state) {
    if (!filename || !state) return 0;

    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    GameState loaded = {0};
    int remainingBirds = 0;

    /* Lecture des statistiques */
    if (!read_int(f, &loaded.level.levelNumber) ||
        !read_int(f, &loaded.snoopy.lives) ||
        !read_int(f, &loaded.snoopy.score) ||
        !read_int(f, &loaded.timeRemaining) ||
        !read_int(f, &loaded.snoopy.birdsCollected)) goto invalid_save;

    if (loaded.level.levelNumber < 1 || loaded.level.levelNumber > TOTAL_LEVELS ||
        loaded.snoopy.lives < 1 || loaded.snoopy.lives > INITIAL_LIVES ||
        loaded.snoopy.score < 0 ||
        loaded.timeRemaining < 0 || loaded.timeRemaining > TIME_LIMIT_SECONDS ||
        loaded.snoopy.birdsCollected < 0 || loaded.snoopy.birdsCollected > BIRDS_TO_WIN) {
        goto invalid_save;
    }

    /* Lecture position Snoopy */
    if (!read_int(f, &loaded.snoopy.pos.x) ||
        !read_int(f, &loaded.snoopy.pos.y) ||
        !read_int(f, &loaded.snoopy.lastMove.x) ||
        !read_int(f, &loaded.snoopy.lastMove.y)) goto invalid_save;

    if (loaded.snoopy.pos.x < 0 || loaded.snoopy.pos.x >= MAP_ROWS ||
        loaded.snoopy.pos.y < 0 || loaded.snoopy.pos.y >= MAP_COLS ||
        loaded.snoopy.lastMove.x < -1 || loaded.snoopy.lastMove.x > 1 ||
        loaded.snoopy.lastMove.y < -1 || loaded.snoopy.lastMove.y > 1 ||
        (loaded.snoopy.lastMove.x != 0 && loaded.snoopy.lastMove.y != 0)) {
        goto invalid_save;
    }

    /* Lecture des balles */
    if (!read_int(f, &loaded.level.ballCount) ||
        loaded.level.ballCount < 0 || loaded.level.ballCount > MAX_BALLS) {
        goto invalid_save;
    }

    for (int i = 0; i < loaded.level.ballCount; i++) {
        Ball *ball = &loaded.level.balls[i];
        if (!read_int(f, &ball->pos.x) || !read_int(f, &ball->pos.y) ||
            !read_int(f, &ball->dx) || !read_int(f, &ball->dy) ||
            !read_int(f, &ball->active)) goto invalid_save;

        if (ball->pos.x < 0 || ball->pos.x >= MAP_ROWS ||
            ball->pos.y < 0 || ball->pos.y >= MAP_COLS ||
            (ball->dx != -1 && ball->dx != 1) ||
            (ball->dy != -1 && ball->dy != 1) ||
            (ball->active != 0 && ball->active != 1)) {
            goto invalid_save;
        }
        loaded.level.initialBallPositions[i] = ball->pos;
    }

    /* Lecture de la matrice courante */
    for (int r = 0; r < MAP_ROWS; r++) {
        for (int c = 0; c < MAP_COLS; c++) {
            int cell;
            if (!read_int(f, &cell) || !is_valid_saved_cell(cell)) goto invalid_save;

            loaded.level.matrix[r][c] = cell;
            loaded.level.initialMatrix[r][c] = cell;
            if (cell == ID_BIRD) {
                remainingBirds++;
            }
        }
    }

    loaded.level.totalBirds = loaded.snoopy.birdsCollected + remainingBirds;
    if (loaded.level.totalBirds < 1 || loaded.level.totalBirds > BIRDS_TO_WIN ||
        (loaded.level.matrix[loaded.snoopy.pos.x][loaded.snoopy.pos.y] != ID_EMPTY &&
         loaded.level.matrix[loaded.snoopy.pos.x][loaded.snoopy.pos.y] != ID_BLOCK_BLINKING)) {
        goto invalid_save;
    }

    loaded.level.snoopySpawn = loaded.snoopy.pos;
    loaded.blinkVisible =
        (loaded.level.matrix[loaded.snoopy.pos.x][loaded.snoopy.pos.y] == ID_BLOCK_BLINKING) ? 0 : 1;

    /* Lecture de la section etendue si presente */
    int blinkFlag = 0;
    if (read_int(f, &blinkFlag)) {
        if ((blinkFlag != 0 && blinkFlag != 1) ||
            !read_int(f, &loaded.level.snoopySpawn.x) ||
            !read_int(f, &loaded.level.snoopySpawn.y) ||
            loaded.level.snoopySpawn.x < 0 || loaded.level.snoopySpawn.x >= MAP_ROWS ||
            loaded.level.snoopySpawn.y < 0 || loaded.level.snoopySpawn.y >= MAP_COLS) {
            goto invalid_save;
        }
        loaded.blinkVisible = blinkFlag;

        for (int i = 0; i < loaded.level.ballCount; i++) {
            if (!read_int(f, &loaded.level.initialBallPositions[i].x) ||
                !read_int(f, &loaded.level.initialBallPositions[i].y) ||
                loaded.level.initialBallPositions[i].x < 0 ||
                loaded.level.initialBallPositions[i].x >= MAP_ROWS ||
                loaded.level.initialBallPositions[i].y < 0 ||
                loaded.level.initialBallPositions[i].y >= MAP_COLS) {
                goto invalid_save;
            }
        }

        for (int r = 0; r < MAP_ROWS; r++) {
            for (int c = 0; c < MAP_COLS; c++) {
                int pushed = 0;
                if (!read_int(f, &pushed) || (pushed != 0 && pushed != 1)) {
                    goto invalid_save;
                }
                loaded.level.pushedBlocks[r][c] = pushed;
            }
        }

        int initialBirds = 0;
        for (int r = 0; r < MAP_ROWS; r++) {
            for (int c = 0; c < MAP_COLS; c++) {
                int cell = 0;
                if (!read_int(f, &cell) || !is_valid_saved_cell(cell)) {
                    goto invalid_save;
                }
                loaded.level.initialMatrix[r][c] = cell;
                if (cell == ID_BIRD) {
                    initialBirds++;
                }
            }
        }

        if (initialBirds != loaded.level.totalBirds ||
            (loaded.level.initialMatrix[loaded.level.snoopySpawn.x][loaded.level.snoopySpawn.y] != ID_EMPTY &&
             loaded.level.initialMatrix[loaded.level.snoopySpawn.x][loaded.level.snoopySpawn.y] != ID_BLOCK_BLINKING)) {
            goto invalid_save;
        }
    } else {
        /* Fallback pour sauvegardes minimales : recharger la matrice initiale du niveau */
        char levelPath[MAX_PATH_LEN];
        Level baseLevel = {0};
        baseLevel.levelNumber = loaded.level.levelNumber;
        snprintf(levelPath, sizeof(levelPath), "levels/level%d.txt", loaded.level.levelNumber);
        if (level_load_from_file(levelPath, &baseLevel, NULL) &&
            baseLevel.totalBirds == loaded.level.totalBirds) {
            memcpy(loaded.level.initialMatrix, baseLevel.initialMatrix, sizeof(baseLevel.initialMatrix));
            loaded.level.snoopySpawn = baseLevel.snoopySpawn;
            for (int i = 0; i < loaded.level.ballCount && i < baseLevel.ballCount; i++) {
                loaded.level.initialBallPositions[i] = baseLevel.initialBallPositions[i];
            }
        }
    }

    strncpy(loaded.level.password, level_get_password(loaded.level.levelNumber), MAX_PASSWORD_LEN - 1);
    loaded.level.password[MAX_PASSWORD_LEN - 1] = '\0';

    loaded.isPaused = 0;
    loaded.isGameOver = 0;
    loaded.isVictory = 0;
    loaded.quitRequested = 0;

    fclose(f);
    *state = loaded;
    return 1;

invalid_save:
    fclose(f);
    return 0;
}

int load_high_scores(const char *filename, ScoreEntry entries[], int maxEntries) {
    if (!filename || !entries || maxEntries <= 0) return 0;

    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    int count = 0;
    while (count < maxEntries && fscanf(f, "%31s %d", entries[count].name, &entries[count].score) == 2) {
        count++;
    }

    fclose(f);
    return count;
}

int save_high_score(const char *filename, const char *playerName, int score) {
    if (!filename || !playerName) return 0;

    ScoreEntry entries[MAX_SCORES_RECORDED + 1];
    int count = load_high_scores(filename, entries, MAX_SCORES_RECORDED);

    /* Ajout du nouveau score */
    strncpy(entries[count].name, playerName, MAX_NAME_LEN - 1);
    entries[count].name[MAX_NAME_LEN - 1] = '\0';
    entries[count].score = score;
    count++;

    /* Tri par ordre decroissant */
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (entries[j].score > entries[i].score) {
                ScoreEntry tmp = entries[i];
                entries[i] = entries[j];
                entries[j] = tmp;
            }
        }
    }

    if (count > MAX_SCORES_RECORDED) {
        count = MAX_SCORES_RECORDED;
    }

    /* Reecriture du fichier */
    FILE *f = fopen(filename, "w");
    if (!f) return 0;

    for (int i = 0; i < count; i++) {
        fprintf(f, "%s %d\n", entries[i].name, entries[i].score);
    }

    fclose(f);
    return 1;
}
