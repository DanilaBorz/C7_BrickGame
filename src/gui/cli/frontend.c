#include "frontend.h"
void init_ncurses() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, 1);
  nodelay(stdscr, 1);
  scrollok(stdscr, 1);
  curs_set(0);
  mouseinterval(1);
}

void init_colors() {
  start_color();
  init_pair(1, COLOR_YELLOW, COLOR_BLACK);
  init_pair(5, COLOR_WHITE, COLOR_WHITE);
}

void render(GameInfo_t gi) {
  refresh();
  WINDOW *game_window = print_game_field(gi);
  wrefresh(game_window);

  if (game_window != NULL) {
    delwin(game_window);
  }

  WINDOW *info_window = newwin(9, 30, 1, CONTROLS_X + GAME_FIELD_X + 5);
  wattron(info_window, COLOR_PAIR(1));
  mvwprintw(info_window, 1, 1, "T - E - T - R - I - S");
  mvwprintw(info_window, 3, 1, "Score: %d", gi.score);
  mvwprintw(info_window, 4, 1, "High Score: %d", gi.high_score);
  mvwprintw(info_window, 5, 1, "Level: %d", gi.level);
  mvwprintw(info_window, 6, 1, "Speed: %d", gi.speed);

  if (gi.pause) {
    mvwprintw(info_window, 8, 1, "Game Paused");
  }
  wattroff(info_window, COLOR_PAIR(1));
  wrefresh(info_window);
  delwin(info_window);
  WINDOW *next_figure_window = newwin(6, 10, TOP_MARGIN + GAME_FIELD_Y - 11,
                                      CONTROLS_X + GAME_FIELD_X + 5);
  wattron(next_figure_window, COLOR_PAIR(1));
  mvwprintw(next_figure_window, 0, 1, "Next:");
  for (int i = 0; i < gi.next_size; i++) {
    for (int j = 0; j < gi.next_size; j++) {
      if (gi.next[i][j] == 1) {
        wattron(next_figure_window, COLOR_PAIR(5));
        mvwprintw(next_figure_window, i + 2, j * 3 + 1, "   ");
        wattroff(next_figure_window, COLOR_PAIR(5));
      }
    }
  }
  wrefresh(next_figure_window);
  delwin(next_figure_window);
}

WINDOW *print_game_field(GameInfo_t gi) {
  WINDOW *game_window =
      newwin(GAME_FIELD_Y, GAME_FIELD_X, TOP_MARGIN, CONTROLS_X + 1);
  box(game_window, 0, 0);
  for (int i = 0; i < FIELD_Y; i++) {
    for (int j = 0; j < FIELD_X; j++) {
      if (gi.field[i][j] == 1) {
        wattron(game_window, COLOR_PAIR(5));
        mvwprintw(game_window, i + 1, 3 * j + 1, "   ");
        wattroff(game_window, COLOR_PAIR(5));
      }
    }
  }

  return game_window;
}

void game_loop() {
  bool flag = true;

  while (flag) {
    GameState_t *gs = get_game_state();
    GameInfo_t gi = updateCurrentState();
    int ch = getch();
    render(gi);
    free_game_info(&gi);
    if (gs->status != GameOver) {
      userInput(get_key(ch), false);
    }
    flag = gs->is_playing;
  }
}

UserAction_t get_key(int ch) {
  UserAction_t action = {-1};

  if (ch == 'r' || ch == 'R') {
    action = Start;
  } else if (ch == 'p' || ch == 'P')
    action = Pause;
  else if (ch == 'q' || ch == 'Q')
    action = Terminate;
  else if (ch == KEY_LEFT)
    action = Left;
  else if (ch == KEY_RIGHT)
    action = Right;
  else if (ch == KEY_DOWN)
    action = Down;
  else if (ch == 'w' || ch == 'W')
    action = Action;

  return action;
}