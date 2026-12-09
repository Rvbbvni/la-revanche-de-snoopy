#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../include/constants.h"
#include "../include/types.h"
#include "../include/level.h"
#include "../include/snoopy.h"
#include "../include/ball.h"
#include "../include/save.h"
#include "../include/game.h"

static int bfs_reachable_birds(const Level *level, Position start, int allowBreakable, int allowBlinking) {
    int visited[MAP_ROWS][MAP_COLS] = {{0}};
    Position queue[MAP_ROWS * MAP_COLS];
    int head = 0, tail = 0;
    int birdsFound = 0;

    visited[start.x][start.y] = 1;
    queue[tail++] = start;

    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    while (head < tail) {
        Position cur = queue[head++];
        if (level->matrix[cur.x][cur.y] == ID_BIRD) {
            birdsFound++;
        }

        for (int d = 0; d < 4; d++) {
            int nx = cur.x + dx[d];
            int ny = cur.y + dy[d];
            if (nx < 0 || nx >= MAP_ROWS || ny < 0 || ny >= MAP_COLS) continue;
            if (visited[nx][ny]) continue;

            int cell = level->matrix[nx][ny];
            int passable = (cell == ID_EMPTY || cell == ID_BIRD);
            if (allowBreakable && cell == ID_BLOCK_BREAKABLE) passable = 1;
            if (allowBlinking && cell == ID_BLOCK_BLINKING) passable = 1;

            if (passable) {
                visited[nx][ny] = 1;
                queue[tail++] = (Position){nx, ny};
            }
        }
    }

    return birdsFound;
}

static void test_levels_load_and_solvable(void) {
    char path[MAX_PATH_LEN];
    for (int lvl = 1; lvl <= TOTAL_LEVELS; lvl++) {
        GameState state;
        assert(game_init(&state, lvl) == 1);
        assert(state.level.totalBirds == BIRDS_TO_WIN);
        assert(state.level.ballCount >= 1 && state.level.ballCount <= MAX_BALLS);
        assert(state.timeRemaining == TIME_LIMIT_SECONDS);
        assert(state.snoopy.lives == INITIAL_LIVES);

        if (lvl != 3) {
            int found = bfs_reachable_birds(&state.level, state.snoopy.pos, 1, 1);
            assert(found == BIRDS_TO_WIN);
        } else {
            /* Niveau 3 : verifier qu'on pousse les 2 blocs '6' vers le haut puis que les 4 oiseaux sont accessibles */
            /* Aller sous le bloc gauche (4,4) -> (5,4) et pousser vers le haut */
            for (int i = 0; i < 5; i++) assert(snoopy_move(&state, 0, -1) == 1);
            assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 4);
            assert(snoopy_move(&state, -1, 0) == 1); /* Pousse (4,4) en (3,4) */
            assert(state.level.matrix[3][4] == ID_BLOCK_PUSHABLE);
            assert(state.level.pushedBlocks[3][4] == 1);

            /* Revenir en (5,4) puis aller en (5,15) et pousser (4,15) vers le haut */
            assert(snoopy_move(&state, 1, 0) == 1);
            for (int i = 0; i < 11; i++) assert(snoopy_move(&state, 0, 1) == 1);
            assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 15);
            assert(snoopy_move(&state, -1, 0) == 1); /* Pousse (4,15) en (3,15) */
            assert(state.level.matrix[3][15] == ID_BLOCK_PUSHABLE);
            assert(state.level.pushedBlocks[3][15] == 1);

            assert(bfs_reachable_birds(&state.level, state.snoopy.pos, 1, 1) == BIRDS_TO_WIN);
        }

        snprintf(path, sizeof(path), "levels/level%d.txt", lvl);
        assert(level_verify_password(level_get_password(lvl)) == lvl);
        (void)path;
    }
}

static void test_push_once_and_auto_push(void) {
    GameState state;
    assert(game_init(&state, 1) == 1);
    memset(state.level.matrix, 0, sizeof(state.level.matrix));
    memset(state.level.initialMatrix, 0, sizeof(state.level.initialMatrix));
    memset(state.level.pushedBlocks, 0, sizeof(state.level.pushedBlocks));
    state.level.ballCount = 0;

    state.snoopy.pos = (Position){5, 2};
    state.level.matrix[5][3] = ID_BLOCK_PUSHABLE;
    state.level.matrix[5][7] = ID_BLOCK_AUTO_PUSH;
    state.level.matrix[5][12] = ID_BLOCK_INVINCIBLE;

    /* Premiere poussee du bloc simple : reussit */
    assert(snoopy_move(&state, 0, 1) == 1);
    assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 3);
    assert(state.level.matrix[5][4] == ID_BLOCK_PUSHABLE);
    assert(state.level.pushedBlocks[5][4] == 1);

    /* Deuxieme poussee du meme bloc : echoue */
    assert(snoopy_move(&state, 0, 1) == 0);
    assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 3);
    assert(state.level.matrix[5][4] == ID_BLOCK_PUSHABLE);

    /* Contourner et pousser le bloc auto-push (5,7) vers la droite jusqu'a l'obstacle (5,12) */
    assert(snoopy_move(&state, -1, 0) == 1);
    for (int i = 0; i < 3; i++) assert(snoopy_move(&state, 0, 1) == 1);
    assert(snoopy_move(&state, 1, 0) == 1);
    assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 6);
    assert(snoopy_move(&state, 0, 1) == 1);
    assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 7);
    assert(state.level.matrix[5][11] == ID_BLOCK_AUTO_PUSH);
    assert(state.level.pushedBlocks[5][11] == 1);

    /* Avancer jusqu'a (5,10) et tenter de pousser (5,11) vers le bas : echoue car deja pousse */
    for (int i = 0; i < 3; i++) assert(snoopy_move(&state, 0, 1) == 1);
    assert(snoopy_move(&state, -1, 0) == 1);
    assert(snoopy_move(&state, 0, 1) == 1);
    assert(snoopy_move(&state, 1, 0) == 0);
    assert(state.level.matrix[5][11] == ID_BLOCK_AUTO_PUSH);
}

static void test_ball_bounce_and_collisions(void) {
    GameState state;
    assert(game_init(&state, 1) == 1);
    memset(state.level.matrix, 0, sizeof(state.level.matrix));
    memset(state.level.initialMatrix, 0, sizeof(state.level.initialMatrix));
    state.level.matrix[0][0] = ID_BIRD;
    state.level.initialMatrix[0][0] = ID_BIRD;
    state.level.totalBirds = 1;

    /* Rebond dans le coin (0,0) */
    state.level.ballCount = 1;
    ball_init(&state.level.balls[0], (Position){0, 0}, -1, -1);
    state.level.initialBallPositions[0] = (Position){0, 0};
    state.snoopy.pos = (Position){8, 8};
    state.level.snoopySpawn = (Position){8, 8};

    ball_update(&state.level.balls[0], &state);
    assert(state.level.balls[0].pos.x == 1 && state.level.balls[0].pos.y == 1);
    assert(state.level.balls[0].dx == 1 && state.level.balls[0].dy == 1);

    /* Snoopy marche directement sur la balle : perte de vie immediate */
    state.snoopy.pos = (Position){1, 2};
    assert(snoopy_move(&state, 0, -1) == 1);
    assert(state.snoopy.lives == INITIAL_LIVES - 1);
    assert(state.snoopy.pos.x == 8 && state.snoopy.pos.y == 8);

    /* La balle avance sur Snoopy : perte de vie */
    state.level.balls[0].pos = (Position){7, 7};
    state.level.balls[0].dx = 1;
    state.level.balls[0].dy = 1;
    game_update(&state);
    assert(state.snoopy.lives == INITIAL_LIVES - 2);
}

static void test_blinking_hazard_and_controls(void) {
    GameState state;
    assert(game_init(&state, 4) == 1);
    memset(state.level.matrix, 0, sizeof(state.level.matrix));
    memset(state.level.initialMatrix, 0, sizeof(state.level.initialMatrix));
    state.level.ballCount = 0;
    state.snoopy.pos = (Position){5, 5};
    state.level.snoopySpawn = (Position){5, 5};
    state.level.matrix[5][6] = ID_BLOCK_BLINKING;
    state.level.initialMatrix[5][6] = ID_BLOCK_BLINKING;
    state.blinkVisible = 0;

    /* Quand invisible, Snoopy peut marcher dessus */
    game_handle_input(&state, KEY_RIGHT_ARROW);
    assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 6);

    /* Si le bloc reapparait sous Snoopy, il perd une vie */
    game_toggle_blink(&state);
    assert(state.snoopy.lives == INITIAL_LIVES - 1);
    assert(state.snoopy.pos.x == 5 && state.snoopy.pos.y == 5);

    /* Verification des touches : anciennes touches ZQDX ignorees, KEY_SAVE == 's', Pause fige le monde */
    assert(KEY_SAVE == 's');
    Position posBefore = state.snoopy.pos;
    game_handle_input(&state, 'z');
    game_handle_input(&state, 'q');
    game_handle_input(&state, 'd');
    game_handle_input(&state, 'x');
    assert(state.snoopy.pos.x == posBefore.x && state.snoopy.pos.y == posBefore.y);

    game_handle_input(&state, KEY_PAUSE);
    assert(state.isPaused == 1);
    int beforeBlink = state.blinkVisible;
    game_toggle_blink(&state);
    assert(state.blinkVisible == beforeBlink);
    game_handle_input(&state, 'P');
    assert(state.isPaused == 0);
}

static void test_save_load_roundtrip_and_reset(void) {
    const char *tmpSave = "tests/_tmp_test_save.txt";
    GameState state;
    assert(game_init(&state, 2) == 1);

    /* Ramasser un oiseau en (0,0) et pousser un bloc */
    state.snoopy.pos = (Position){0, 1};
    assert(snoopy_move(&state, 0, -1) == 1);
    assert(state.snoopy.birdsCollected == 1);
    assert(state.level.matrix[0][0] == ID_EMPTY);

    state.snoopy.pos = (Position){0, 2};
    assert(snoopy_move(&state, 0, 1) == 1); /* Pousse (0,3) en (0,4) */
    assert(state.level.pushedBlocks[0][4] == 1);

    state.timeRemaining = 77;
    state.snoopy.score = 4200;
    state.snoopy.lives = 2;

    assert(save_game(tmpSave, &state) == 1);

    GameState loaded;
    assert(load_game(tmpSave, &loaded) == 1);
    assert(loaded.level.levelNumber == 2);
    assert(loaded.snoopy.lives == 2);
    assert(loaded.snoopy.score == 4200);
    assert(loaded.timeRemaining == 77);
    assert(loaded.snoopy.birdsCollected == 1);
    assert(loaded.level.totalBirds == 4);
    assert(loaded.level.matrix[0][0] == ID_EMPTY);
    assert(loaded.level.pushedBlocks[0][4] == 1);

    /* Le bloc deja pousse avant sauvegarde ne peut pas etre repousse apres chargement */
    assert(snoopy_move(&loaded, 0, 1) == 0);

    /* Perdre une vie apres chargement restaure bien les 4 oiseaux et remet birdsCollected a 0 */
    snoopy_lose_life(&loaded);
    assert(loaded.snoopy.lives == 1);
    assert(loaded.snoopy.birdsCollected == 0);
    assert(loaded.level.matrix[0][0] == ID_BIRD);
    assert(loaded.level.pushedBlocks[0][4] == 0);

    remove(tmpSave);
}

static void test_passwords_and_scores(void) {
    assert(level_verify_password("sn01") == 1);
    assert(level_verify_password("SN02") == 2);
    assert(level_verify_password("Sn03") == 3);
    assert(level_verify_password("SN04") == 4);
    assert(level_verify_password("BAD") == 0);

    const char *tmpScores = "tests/_tmp_test_scores.txt";
    remove(tmpScores);
    assert(save_high_score(tmpScores, "Alice", 1500) == 1);
    assert(save_high_score(tmpScores, "Bob", 3200) == 1);
    assert(save_high_score(tmpScores, "Charlie", 2100) == 1);

    ScoreEntry entries[MAX_SCORES_RECORDED];
    int count = load_high_scores(tmpScores, entries, MAX_SCORES_RECORDED);
    assert(count == 3);
    assert(strcmp(entries[0].name, "Bob") == 0 && entries[0].score == 3200);
    assert(strcmp(entries[1].name, "Charlie") == 0 && entries[1].score == 2100);
    assert(strcmp(entries[2].name, "Alice") == 0 && entries[2].score == 1500);
    remove(tmpScores);
}

int main(void) {
    test_levels_load_and_solvable();
    test_push_once_and_auto_push();
    test_ball_bounce_and_collisions();
    test_blinking_hazard_and_controls();
    test_save_load_roundtrip_and_reset();
    test_passwords_and_scores();
    printf("All Snoopy unit/integration tests passed!\n");
    return 0;
}
