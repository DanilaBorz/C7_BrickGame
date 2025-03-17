#ifndef FRONTEND_H
#define FRONTEND_H

#define GAME_FIELD_Y (FIELD_Y + 2)
#define GAME_FIELD_X (FIELD_X * 3 + 2)
#define TOP_MARGIN 0
#define LEFT_MARGIN 0
#define CONTROLS_X 24

#include <ncurses.h>

#include "../../brick_game/tetris/backend.h"
#include "../../brick_game/tetris/tetris.h"

void init_ncurses();
void init_colors();
void render(GameInfo_t gi);
WINDOW *print_game_field(GameInfo_t gi);

#endif