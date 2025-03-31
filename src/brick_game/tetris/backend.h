#ifndef BACKEND_H
#define BACKEND_H

/**
 * @file backend.h
 * @brief Backend of the game Tetris. Contains basic constants, functions and
 * structures for game logic.
 * @author Danila
 * @date 2025
 */

/**
 * @def FIGURES
 * @brief Number of different Tetris figures.
 */
#define FIGURES 7
/**
 * @def X_START
 * @brief Initial x position of the figure in the game field.
 */
#define X_START 4
/**
 * @def Y_START
 * @brief Initial y position of the figure in the game field.
 */
#define Y_START 0
/**
 * @def FIELD_Y
 * @brief Number of rows in the game field.
 */
#define FIELD_Y 20
/**
 * @def FIELD_X
 * @brief Number of columns in the game field.
 */
#define FIELD_X 10

#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/time.h>

#include "../../gui/cli/frontend.h"
#include "tetris.h"

/**
 * @enum GameStatus_t
 * @brief Statuses of the game.
 * @var Initial - initial status of the game before the first spawn of the
 * figure.
 * @var Spawn - status of the game while spawning a new figure.
 * @var Moving - status of the game while the figure is moving down.
 * @var Shifting - status of the game while the figure is being shifted left or
 * right.
 * @var Attaching - status of the game while the figure is attaching to the
 * field.
 * @var GameOver - game over status of the game.
 */
typedef enum {
  Initial,
  Spawn,
  Moving,
  Shifting,
  Attaching,
  GameOver
} GameStatus_t;

/**
 * @struct GameState_t
 * @brief Structure for storing the current game state.
 * @var field - matrix of the game field.
 * @var figure - matrix of the current figure.
 * @var figure_size - size of the current figure.
 * @var next_figure - matrix of the next figure to be spawned.
 * @var next_figure_size - size of the next figure to be spawned.
 * @var x - x position of the figure in the game field.
 * @var y - y position of the figure in the game field.
 * @var status - current status of the game.
 * @var speed - speed of the game in terms of figure speed.
 * @var pause - boolean indicating whether the game is paused.
 * @var is_playing - boolean indicating whether the game is playing.
 * @var time - current time of the game.
 * @var score - current score of the game.
 * @var high_score - high score of the game.
 * @var level - current level of the game.
 */
typedef struct {
  int **field;
  int **figure;
  int figure_size;
  int **next_figure;
  int next_figure_size;
  int x;
  int y;
  int status;
  int speed;
  bool pause;
  bool is_playing;
  long long time;
  int score;
  int high_score;
  int level;

} GameState_t;

long long get_time();
bool timer(GameState_t *gs, int delay);
int **create_matrix(int Y, int X);
void copy_matrix(int Y, int X, int **src_matrix, int **dest_matrix);
void free_matrix(int Y, int **matrix);
void free_game_info(GameInfo_t *gi);
int **figure_gen(int *size);
void choose_figure(int figure_random, int **figure, int size);
void figure_spawn(GameState_t *gs);
bool check_collision(GameState_t *gs);
void collision(GameState_t *gs);
void go_left(GameState_t *gs);
void go_right(GameState_t *gs);
void go_down(GameState_t *gs);
void go_down_by_key(GameState_t *gs);
void go_rotate(GameState_t *gs);
void figure_move(GameState_t *gs, UserAction_t action);
void update_field(GameState_t *gs, int **field);
void Initialization();
void end_game(GameState_t *gs);
void userInput(UserAction_t action, bool hold);
bool top_line_check(GameState_t *gs);
void line_shift(GameState_t *gs, int i);
void top_line_zeros(GameState_t *gs);
void lines_proccesing(GameState_t *gs);
GameInfo_t updateCurrentState();
GameState_t *get_game_state();
bool check_spawn_collision(GameState_t *gs);
void scoring_and_level(GameState_t *gs, int lines);
#endif