#ifndef FRONTEND_H
#define FRONTEND_H

/**
 * @def GAME_FIELD_Y
 * @brief Height of the game field window.
 */
#define GAME_FIELD_Y (FIELD_Y + 2)

/**
 * @def GAME_FIELD_X
 * @brief Width of the game field window.
 */
#define GAME_FIELD_X (FIELD_X * 3 + 2)

/**
 * @def TOP_MARGIN
 * @brief Top margin of the game field window.
 */
#define TOP_MARGIN 0

/**
 * @def LEFT_MARGIN
 * @brief Left margin of the game field window.
 */
#define LEFT_MARGIN 0

/**
 * @def CONTROLS_X
 * @brief X coordinate of the controls window.
 */
#define CONTROLS_X 24

#include <ncurses.h>

/**
 * @struct GameInfo_t
 * @brief Contains information about the current state of the game:
 * - `field` - a two-dimensional array representing the playing field;
 * - `next` - a two-dimensional array representing the next piece;
 * - `next_size` - the size of the `next` array;
 * - `score` - the current score;
 * - `high_score` - the highest score achieved in the game;
 * - `level` - the current level of the game;
 * - `speed` - the speed of the game;
 * - `pause` - a flag indicating whether the game is paused or not.
 */
typedef struct {
  int **field;
  int **next;
  int next_size;
  int score;
  int high_score;
  int level;
  int speed;
  int pause;
} GameInfo_t;

/**
 * @enum UserAction_t
 * @brief Represents the set of possible actions that the user can perform in
 * the game:
 * - `Start` - start the game;
 * - `Pause` - pause the game;
 * - `Terminate` - terminate the game;
 * - `Left` - move the piece to the left;
 * - `Right` - move the piece to the right;
 * - `Up` - move the piece up;
 * - `Down` - move the piece down;
 * - `Action` - perform an action (e.g. rotate the piece).
 */
typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Up,
  Down,
  Action
} UserAction_t;

#include "../../brick_game/tetris/backend.h"
#include "../../brick_game/tetris/tetris.h"

void init_ncurses();
void init_colors();
void render(GameInfo_t gi);
WINDOW *print_game_field(GameInfo_t gi);
UserAction_t get_key(int ch);
#endif