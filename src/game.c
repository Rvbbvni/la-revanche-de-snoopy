/**
 * @file game.c
 * @brief Implementation de la boucle de jeu principale et des transitions de niveaux.
 */

#include <stdio.h>
#include <stdlib.h>
#include "../include/game.h"
#include "../include/level.h"
#include "../include/snoopy.h"
#include "../include/ball.h"
#include "../include/save.h"
#include "../include/menu.h"
#include "../include/constants.h"
#include "../include/console_utils.h"

int game_init(GameState *state, int startingLevel) {
    if (!state || startingLevel < 1 || startingLevel > TOTAL_LEVELS) return 0;

    state->level.levelNumber = startingLevel;
    char levelPath[MAX_PATH_LEN];
    snprintf(levelPath, sizeof(levelPath), "levels/level%d.txt", startingLevel);

    snoopy_init(&state->snoopy, (Position){0, 0}, INITIAL_LIVES, 0);

    if (!level_load_from_file(levelPath, &state->level, &state->snoopy)) {
        return 0;
    }

    state->timeRemaining = TIME_LIMIT_SECONDS;
    state->isPaused = 0;
    state->isGameOver = 0;
    state->isVictory = 0;
    state->quitRequested = 0;
    state->blinkVisible = 1;

    return 1;
}

void game_next_level(GameState *state) {
    /* Calcul du score du niveau termine : temps restant * 100 */
    int levelScore = state->timeRemaining * SCORE_MULTIPLIER;
    state->snoopy.score += levelScore;

    console_clear();
    console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
    printf("============================================================\n");
    printf("                  NIVEAU %d COMPLETE !                      \n", state->level.levelNumber);
    printf("============================================================\n\n");

    console_set_color(COLOR_WHITE, COLOR_BLACK);
    printf("  Temps restant : %d secondes\n", state->timeRemaining);
    printf("  Points gagnes : +%d points\n", levelScore);
    printf("  Score total   : %d points\n\n", state->snoopy.score);

    if (state->level.levelNumber < TOTAL_LEVELS) {
        int nextLevel = state->level.levelNumber + 1;
        console_set_color(COLOR_YELLOW, COLOR_BLACK);
        printf("  Code d'acces direct au Niveau %d : [%s]\n\n",
               nextLevel, level_get_password(nextLevel));

        console_set_color(COLOR_LIGHTCYAN, COLOR_BLACK);
        printf("Appuyez sur une touche pour lancer le Niveau %d...", nextLevel);
        console_reset_color();
        console_sleep(150);
        console_flush_input();
        console_get_key();

        state->level.levelNumber = nextLevel;
        char levelPath[MAX_PATH_LEN];
        snprintf(levelPath, sizeof(levelPath), "levels/level%d.txt", nextLevel);

        state->snoopy.birdsCollected = 0;
        if (!level_load_from_file(levelPath, &state->level, &state->snoopy)) {
            console_clear();
            console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
            printf("Erreur : Impossible de charger le fichier du niveau %d !\n", nextLevel);
            console_reset_color();
            console_sleep(1500);
            state->quitRequested = 1;
            return;
        }
        state->timeRemaining = TIME_LIMIT_SECONDS;
        state->blinkVisible = 1;
        console_clear();
    } else {
        /* Tous les niveaux ont ete gagnes */
        state->isVictory = 1;
    }
}

void game_handle_input(GameState *state, int key) {
    /* Quitter vers le menu principal (meme en pause) */
    if (key == KEY_ESCAPE) {
        state->quitRequested = 1;
        return;
    }

    /* Gestion de la pause */
    if (key == KEY_PAUSE || key == 'P') {
        state->isPaused = !state->isPaused;
        return;
    }

    /* Si le jeu est en pause, ignorer les autres commandes */
    if (state->isPaused) return;

    /* Sauvegarde a tout moment avec 'S' (ou 'K') */
    if (key == KEY_SAVE || key == 'S' || key == KEY_SAVE_ALT || key == 'K') {
        char saveName[MAX_PATH_LEN] = {0};
        menu_ask_save_name(saveName, sizeof(saveName));
        if (saveName[0] != '\0' && save_game(saveName, state)) {
            console_set_color(COLOR_LIGHTGREEN, COLOR_BLACK);
            printf("\nPartie sauvegardee avec succes sous '%s' !\n", saveName);
            console_reset_color();
            console_sleep(1500);
            state->quitRequested = 1;
        } else {
            console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
            printf("\nErreur lors de la sauvegarde ! Reprise de la partie...\n");
            console_reset_color();
            console_sleep(1500);
            console_clear();
        }
        return;
    }

    /* Action pour casser un bloc */
    if (key == KEY_BREAK_SPACE || key == KEY_BREAK_B || key == 'B') {
        snoopy_break_block(state);
        return;
    }

    /* Deplacements de Snoopy (fleches directionnelles) */
    switch (key) {
        case KEY_UP_ARROW:
            snoopy_move(state, -1, 0);
            break;

        case KEY_DOWN_ARROW:
            snoopy_move(state, 1, 0);
            break;

        case KEY_LEFT_ARROW:
            snoopy_move(state, 0, -1);
            break;

        case KEY_RIGHT_ARROW:
            snoopy_move(state, 0, 1);
            break;

        default:
            break;
    }
}

void game_toggle_blink(GameState *state) {
    if (!state || state->isPaused) return;

    state->blinkVisible = !state->blinkVisible;
    if (state->blinkVisible &&
        state->level.matrix[state->snoopy.pos.x][state->snoopy.pos.y] == ID_BLOCK_BLINKING) {
        snoopy_lose_life(state);
    }
}

void game_update(GameState *state) {
    if (state->isPaused) return;

    if (level_is_completed(state)) {
        game_next_level(state);
        return;
    }

    /* Mise a jour de chaque balle du niveau */
    int livesBefore = state->snoopy.lives;
    for (int i = 0; i < state->level.ballCount; i++) {
        if (state->level.balls[i].active) {
            ball_update(&state->level.balls[i], state);
            if (state->isGameOver || state->snoopy.lives != livesBefore) {
                break;
            }
        }
    }

    /* Verification de la reussite du niveau */
    if (!state->isGameOver && level_is_completed(state)) {
        game_next_level(state);
    }
}

void game_run_loop(GameState *state) {
    long long lastTimerTick = console_get_time_ms();
    long long lastBallTick = lastTimerTick;
    long long lastBlinkToggle = lastTimerTick;
    long long pauseStartMs = lastTimerTick;
    const long long ballIntervalMs = 1000 / 3; /* Deplacement balle ~3 fois/sec */

    console_clear();
    console_flush_input();
    level_display(state);

    while (!state->isGameOver && !state->isVictory && !state->quitRequested) {
        int needsRedraw = 0;

        /* 1. Traitement des entrees utilisateur (sans accumulation de repetition auto) */
        if (console_key_pressed()) {
            int lastProcessedKey = -1;
            int actionsThisFrame = 0;

            while (console_key_pressed() && !state->isGameOver && !state->isVictory && !state->quitRequested) {
                int key = console_get_key();
                if (key == 0 || key == lastProcessedKey) {
                    continue;
                }
                lastProcessedKey = key;

                int wasPaused = state->isPaused;
                int livesBefore = state->snoopy.lives;
                long long beforeInput = console_get_time_ms();

                game_handle_input(state, key);
                actionsThisFrame++;
                needsRedraw = 1;

                long long afterInput = console_get_time_ms();
                if (!wasPaused && state->isPaused) {
                    pauseStartMs = afterInput;
                    console_flush_input();
                    break;
                } else if (wasPaused && !state->isPaused) {
                    long long pausedDuration = afterInput - pauseStartMs;
                    if (pausedDuration > 0) {
                        lastTimerTick += pausedDuration;
                        lastBallTick += pausedDuration;
                        lastBlinkToggle += pausedDuration;
                    }
                    console_flush_input();
                    break;
                } else if ((key == KEY_SAVE || key == 'S' ||
                            key == KEY_SAVE_ALT || key == 'K') && !state->quitRequested) {
                    long long dialogDuration = afterInput - beforeInput;
                    if (dialogDuration > 0) {
                        lastTimerTick += dialogDuration;
                        lastBallTick += dialogDuration;
                        lastBlinkToggle += dialogDuration;
                    }
                    console_flush_input();
                    break;
                }

                if (state->snoopy.lives != livesBefore && !state->isGameOver) {
                    lastTimerTick = afterInput;
                    lastBallTick = afterInput;
                    lastBlinkToggle = afterInput;
                    console_flush_input();
                    break;
                }

                /* Transition immediate des la collecte du 4e oiseau */
                if (!state->isPaused && !state->isGameOver && !state->quitRequested && level_is_completed(state)) {
                    game_next_level(state);
                    long long afterTransition = console_get_time_ms();
                    lastTimerTick = afterTransition;
                    lastBallTick = afterTransition;
                    lastBlinkToggle = afterTransition;
                    break;
                }

                if (actionsThisFrame >= 2) {
                    console_flush_input();
                    break;
                }
            }
        }

        /* 2. Gestion du chronometre, clignotement et balles */
        if (!state->isPaused && !state->isGameOver && !state->isVictory && !state->quitRequested) {
            long long now = console_get_time_ms();
            if ((now - lastTimerTick) >= 1000) {
                lastTimerTick += 1000;
                if ((now - lastTimerTick) >= 1000) {
                    lastTimerTick = now;
                }
                if (state->timeRemaining > 0) {
                    state->timeRemaining--;
                }
                if (state->timeRemaining <= 0) {
                    snoopy_lose_life(state);
                    lastTimerTick = now;
                    lastBallTick = now;
                    lastBlinkToggle = now;
                }
                needsRedraw = 1;
            }

            if (!state->isGameOver && (now - lastBlinkToggle) >= BLINK_INTERVAL_MS) {
                lastBlinkToggle += BLINK_INTERVAL_MS;
                if ((now - lastBlinkToggle) >= BLINK_INTERVAL_MS) {
                    lastBlinkToggle = now;
                }
                int livesBefore = state->snoopy.lives;
                game_toggle_blink(state);
                if (state->snoopy.lives != livesBefore) {
                    lastTimerTick = now;
                    lastBallTick = now;
                    lastBlinkToggle = now;
                }
                needsRedraw = 1;
            }

            /* 3. Mise a jour des balles */
            if (!state->isGameOver && (now - lastBallTick) >= ballIntervalMs) {
                lastBallTick += ballIntervalMs;
                if ((now - lastBallTick) >= ballIntervalMs) {
                    lastBallTick = now;
                }
                int previousLevel = state->level.levelNumber;
                int livesBefore = state->snoopy.lives;
                game_update(state);
                if (state->level.levelNumber != previousLevel || state->isVictory ||
                    (state->snoopy.lives != livesBefore && !state->isGameOver)) {
                    long long afterEvent = console_get_time_ms();
                    lastTimerTick = afterEvent;
                    lastBallTick = afterEvent;
                    lastBlinkToggle = afterEvent;
                }
                needsRedraw = 1;
            }
        }

        /* 4. Rafraichissement visuel */
        if (needsRedraw && !state->isGameOver && !state->isVictory && !state->quitRequested) {
            level_display(state);
        }

        console_sleep(25);
    }

    /* Fin de boucle de jeu */
    if (state->isGameOver) {
        menu_display_game_over(state->snoopy.score);
    } else if (state->isVictory) {
        menu_display_victory(state->snoopy.score);
    }
}

void game_start_new(int startingLevel) {
    GameState state;
    if (game_init(&state, startingLevel)) {
        game_run_loop(&state);
    } else {
        console_clear();
        console_set_color(COLOR_LIGHTRED, COLOR_BLACK);
        printf("Erreur : Impossible de charger le fichier du niveau %d !\n", startingLevel);
        console_reset_color();
        console_sleep(1500);
    }
}
