#ifndef TETRIS_H
#define TETRIS_H

#define FIELD_Y 20  // rows
#define FIELD_X 10  // columns

#include <sys/time.h>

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

#include "../../gui/cli/frontend.h"
#include "backend.h"

void game_loop();

#endif