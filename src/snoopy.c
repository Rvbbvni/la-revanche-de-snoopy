/**
 * @file snoopy.c
 * @brief Implementation des comportements de Snoopy.
 */

#include "../include/snoopy.h"
#include "../include/ball.h"
#include "../include/constants.h"
#include "../include/level.h"

void snoopy_init(Snoopy *snoopy, Position startPos, int lives, int score) {
    snoopy->pos = startPos;
    snoopy->lastMove.x = 0;
    snoopy->lastMove.y = 1; /* Direction initiale vers la droite */
    snoopy->lives = lives;
    snoopy->score = score;
    snoopy->birdsCollected = 0;
}

void snoopy_lose_life(GameState *state) {
    if (state->snoopy.lives > 0) {
        state->snoopy.lives--;
    }

    if (state->snoopy.lives <= 0) {
        state->isGameOver = 1;
    } else {
        /* Reinitialiser les positions du niveau et le chronometre */
        level_reset_positions(state);
        state->timeRemaining = TIME_LIMIT_SECONDS;
    }
}

static int snoopy_check_ball_contact(GameState *state) {
    for (int i = 0; i < state->level.ballCount; i++) {
        if (ball_check_collision_snoopy(&state->level.balls[i], &state->snoopy)) {
            snoopy_lose_life(state);
            return 1;
        }
    }
    return 0;
}

int snoopy_push_block(GameState *state, int blockX, int blockY, int dirX, int dirY, int isAuto) {
    /* Regle du cahier des charges : un bloc poussable ne peut etre pousse qu'une seule fois */
    if (state->level.pushedBlocks[blockX][blockY]) {
        return 0;
    }

    if (!isAuto) {
        /* Deplacement case par case (bloc standard) */
        int nextX = blockX + dirX;
        int nextY = blockY + dirY;

        /* Verification des limites et case vide */
        if (nextX >= 0 && nextX < MAP_ROWS && nextY >= 0 && nextY < MAP_COLS) {
            if (state->level.matrix[nextX][nextY] == ID_EMPTY) {
                state->level.matrix[nextX][nextY] = ID_BLOCK_PUSHABLE;
                state->level.matrix[blockX][blockY] = ID_EMPTY;
                state->level.pushedBlocks[blockX][blockY] = 0;
                state->level.pushedBlocks[nextX][nextY] = 1;
                return 1;
            }
        }
        return 0;
    } else {
        /* Deplacement automatique (bloc fleche qui glisse jusqu'a un obstacle) */
        int curX = blockX;
        int curY = blockY;

        while (1) {
            int nX = curX + dirX;
            int nY = curY + dirY;

            if (nX < 0 || nX >= MAP_ROWS || nY < 0 || nY >= MAP_COLS) break;
            if (state->level.matrix[nX][nY] != ID_EMPTY) break;

            curX = nX;
            curY = nY;
        }

        if (curX != blockX || curY != blockY) {
            state->level.matrix[blockX][blockY] = ID_EMPTY;
            state->level.matrix[curX][curY] = ID_BLOCK_AUTO_PUSH;
            state->level.pushedBlocks[blockX][blockY] = 0;
            state->level.pushedBlocks[curX][curY] = 1;
            return 1;
        }
        return 0;
    }
}

int snoopy_move(GameState *state, int dirX, int dirY) {
    int newX = state->snoopy.pos.x + dirX;
    int newY = state->snoopy.pos.y + dirY;

    state->snoopy.lastMove.x = dirX;
    state->snoopy.lastMove.y = dirY;

    /* Collision avec les bords de la grille (Snoopy ne peut pas sortir) */
    if (newX < 0 || newX >= MAP_ROWS || newY < 0 || newY >= MAP_COLS) {
        return 0;
    }

    int targetCell = state->level.matrix[newX][newY];

    /* Les blocs clignotants deviennent traversables quand ils sont invisibles. */
    if (targetCell == ID_BLOCK_BLINKING && !state->blinkVisible) {
        targetCell = ID_EMPTY;
    }

    /* 1. Case libre */
    if (targetCell == ID_EMPTY) {
        state->snoopy.pos.x = newX;
        state->snoopy.pos.y = newY;
        snoopy_check_ball_contact(state);
        return 1;
    }

    /* 2. Recuperation d'un oiseau */
    if (targetCell == ID_BIRD) {
        state->snoopy.birdsCollected++;
        state->level.matrix[newX][newY] = ID_EMPTY;
        state->snoopy.pos.x = newX;
        state->snoopy.pos.y = newY;
        snoopy_check_ball_contact(state);
        return 1;
    }

    /* 3. Bloc piege : mort instantanee */
    if (targetCell == ID_BLOCK_TRAP) {
        snoopy_lose_life(state);
        return 1;
    }

    /* 4. Bloc poussable case par case */
    if (targetCell == ID_BLOCK_PUSHABLE) {
        if (snoopy_push_block(state, newX, newY, dirX, dirY, 0)) {
            state->snoopy.pos.x = newX;
            state->snoopy.pos.y = newY;
            snoopy_check_ball_contact(state);
            return 1;
        }
        return 0;
    }

    /* 5. Bloc fleche poussable automatique */
    if (targetCell == ID_BLOCK_AUTO_PUSH) {
        if (snoopy_push_block(state, newX, newY, dirX, dirY, 1)) {
            state->snoopy.pos.x = newX;
            state->snoopy.pos.y = newY;
            snoopy_check_ball_contact(state);
            return 1;
        }
        return 0;
    }

    /* 6. Bloc cassable, invincible ou clignotant : obstacle infranchissable */
    return 0;
}

int snoopy_break_block(GameState *state) {
    /* Determination de la case en face de Snoopy */
    int targetX = state->snoopy.pos.x + state->snoopy.lastMove.x;
    int targetY = state->snoopy.pos.y + state->snoopy.lastMove.y;

    if (targetX >= 0 && targetX < MAP_ROWS && targetY >= 0 && targetY < MAP_COLS) {
        if (state->level.matrix[targetX][targetY] == ID_BLOCK_BREAKABLE) {
            state->level.matrix[targetX][targetY] = ID_EMPTY;
            return 1;
        }
    }
    return 0;
}
