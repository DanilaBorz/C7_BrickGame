#ifndef BACKEND_H
#define BACKEND_H

#define FIGURES 7
#define X_START 4
#define Y_START 0
#define FIELD_Y 20
#define FIELD_X 10

#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/time.h>

#include "tetris.h"

typedef enum {
  Initial,
  Spawn,
  Moving,
  Shifting,
  Attaching,
  GameOver
} GameStatus_t;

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
UserAction_t get_key();
#endif