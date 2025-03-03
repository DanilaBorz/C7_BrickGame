#ifndef TETRIS_H
#define TETRIS_H

#define FIELD_Y 20 //rows
#define FIELD_X 10 //columns

#include "backend.h"
#include "../../gui/cli/frontend.h"

typedef struct {
  int **field;
  int **next;
  int next_size;
  int speed;
  int pause;
} GameInfo_t;

void game_loop();

#endif