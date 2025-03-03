#ifndef BACKEND_H
#define BACKEND_H

#define DELAY 1000
#define FIGURES 7
#define X_START 4
#define Y_START 0

#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/time.h>
#include "tetris.h"

typedef enum {
  Start,
  Pause,
  Terminate,
  Left,
  Right,
  Down,
  Action
} UserAction_t;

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
} GameState_t;

long long get_time();
bool timer(GameState_t *gs, int delay);
int **create_matrix(int Y, int X);
void copy_matrix(int Y, int X, int **src_matrix, int **dest_matrix);
void free_matrix(int Y, int **matrix);
int **figure_gen(int *size);
void choose_figure(int figure_random, int **figure, int size);
void figure_spawn(GameState_t *gs);
void go_left(GameState_t *gs);
void go_right(GameState_t *gs);
void go_down(GameState_t *gs);
void figure_move(GameState_t *gs, UserAction_t action);
bool top_line_check(GameState_t *gs);
void line_shift(GameState_t *gs, int i);
void top_line_zeros(GameState_t *gs);
void lines_proccesing(GameState_t *gs);

#endif