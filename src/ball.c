/**
 * @file ball.c
 * @brief Implementation de la physique et des interactions de la balle.
 */

#include "../include/ball.h"
#include "../include/constants.h"
#include "../include/snoopy.h"

void ball_init(Ball *ball, Position startPos, int dx, int dy) {
    ball->pos = startPos;
    ball->dx = (dx != 0) ? dx : 1;
    ball->dy = (dy != 0) ? dy : 1;
    ball->active = 1;
}

int ball_check_collision_snoopy(const Ball *ball, const Snoopy *snoopy) {
    if (!ball || !ball->active || !snoopy) return 0;
    return (ball->pos.x == snoopy->pos.x && ball->pos.y == snoopy->pos.y);
}

void ball_update(Ball *ball, GameState *state) {
    if (!ball || !ball->active) return;

    if (ball_check_collision_snoopy(ball, &state->snoopy)) {
        snoopy_lose_life(state);
        return;
    }

    int nextX = ball->pos.x + ball->dx;
    int nextY = ball->pos.y + ball->dy;

    /* Rebond vertical sur les murs exterieurs de la matrice */
    if (nextX < 0) {
        ball->dx = 1;
        nextX = ball->pos.x + ball->dx;
    } else if (nextX >= MAP_ROWS) {
        ball->dx = -1;
        nextX = ball->pos.x + ball->dx;
    }

    /* Rebond horizontal sur les murs exterieurs de la matrice */
    if (nextY < 0) {
        ball->dy = 1;
        nextY = ball->pos.y + ball->dy;
    } else if (nextY >= MAP_COLS) {
        ball->dy = -1;
        nextY = ball->pos.y + ball->dy;
    }

    /* La balle traverse les obstacles sans changer de direction */
    ball->pos.x = nextX;
    ball->pos.y = nextY;

    /* Verification immediate de collision avec Snoopy */
    if (ball_check_collision_snoopy(ball, &state->snoopy)) {
        snoopy_lose_life(state);
    }
}
