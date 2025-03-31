/**
 * @file frontend.c
 * @brief CLI-интерфейс для игры Tetris
 * @author Данила
 * @date 2025
 *
 * Реализует:
 * - интерфейс игры;
 * - отрисовку игрового поля;
 * - обработку нажатий кнопок;
 */

#include "frontend.h"

/**
 * Initialize ncurses library.
 *
 * This function initializes ncurses library and sets default values
 * for the screen and the keyboard. This function should be called
 * before any other ncurses functions.
 */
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

/**
 * Initialize color pairs for ncurses.
 *
 * This function initializes color pairs for ncurses library. It should
 * be called after the call to init_ncurses() and before any other
 * ncurses function that uses colors.
 *
 * Color pair 1 is yellow on black and is used for drawing the game
 * field border.
 *
 * Color pair 5 is white on white and is used for drawing the game
 * field background.
 */
void init_colors() {
  start_color();
  init_pair(1, COLOR_YELLOW, COLOR_BLACK);
  init_pair(5, COLOR_WHITE, COLOR_WHITE);
}

/**
 * Renders the game field and info windows.
 *
 * This function renders the game field window, the info window, and the
 * next figure window. The info window displays the current score, high
 * score, level, speed, and whether the game is paused. The next figure
 * window displays the next figure that will be spawned. This function
 * should be called after the game state has been updated and before
 * any other ncurses functions are called.
 *
 * @param gi The game state.
 */
void render() {
  refresh();
  GameInfo_t info = updateCurrentState();
  WINDOW *game_window = print_game_field(info);
  wrefresh(game_window);

  if (game_window != NULL) {
    delwin(game_window);
  }

  WINDOW *info_window = newwin(9, 30, 1, CONTROLS_X + GAME_FIELD_X + 5);
  wattron(info_window, COLOR_PAIR(1));
  mvwprintw(info_window, 1, 1, "T - E - T - R - I - S");
  mvwprintw(info_window, 3, 1, "Score: %d", info.score);
  mvwprintw(info_window, 4, 1, "High Score: %d", info.high_score);
  mvwprintw(info_window, 5, 1, "Level: %d", info.level);
  mvwprintw(info_window, 6, 1, "Speed: %d", info.speed);

  if (info.pause) {
    mvwprintw(info_window, 8, 1, "Game Paused");
  }
  wattroff(info_window, COLOR_PAIR(1));
  wrefresh(info_window);
  delwin(info_window);
  WINDOW *next_figure_window = newwin(6, 10, TOP_MARGIN + GAME_FIELD_Y - 11,
                                      CONTROLS_X + GAME_FIELD_X + 5);
  wattron(next_figure_window, COLOR_PAIR(1));
  mvwprintw(next_figure_window, 0, 1, "Next:");
  for (int i = 0; i < info.next_size; i++) {
    for (int j = 0; j < info.next_size; j++) {
      if (info.next[i][j] == 1) {
        wattron(next_figure_window, COLOR_PAIR(5));
        mvwprintw(next_figure_window, i + 2, j * 3 + 1, "   ");
        wattroff(next_figure_window, COLOR_PAIR(5));
      }
    }
  }
  wrefresh(next_figure_window);
  delwin(next_figure_window);
  free_matrix(FIELD_Y, info.field);
  free_matrix(info.next_size, info.next);
}

/**
 * Prints the game field to the console.
 *
 * This function takes a GameInfo_t structure as input and prints the game field
 * to the console. The game field is represented as a matrix of 0s and 1s, where
 * 0s represent empty blocks and 1s represent blocks that are occupied by the
 * current figure. The function does not modify the game state.
 *
 * @param in The GameInfo_t structure to be used for printing the game field.
 *
 * @return A pointer to the game field window.
 */
WINDOW *print_game_field(GameInfo_t info) {
  WINDOW *game_window =
      newwin(GAME_FIELD_Y, GAME_FIELD_X, TOP_MARGIN, CONTROLS_X + 1);
  box(game_window, 0, 0);
  for (int i = 0; i < FIELD_Y; i++) {
    for (int j = 0; j < FIELD_X; j++) {
      if (info.field[i][j] == 1) {
        wattron(game_window, COLOR_PAIR(5));
        mvwprintw(game_window, i + 1, 3 * j + 1, "   ");
        wattroff(game_window, COLOR_PAIR(5));
      }
    }
  }

  return game_window;
}

/**
 * Maps a key press to a UserAction_t action.
 *
 * This function takes a single character as input and maps it to a UserAction_t
 * action. The mapping is as follows:
 * - 'r' or 'R': Start
 * - 'p' or 'P': Pause
 * - 'q' or 'Q': Terminate
 * - KEY_LEFT: Left
 * - KEY_RIGHT: Right
 * - KEY_DOWN: Down
 * - 'w' or 'W': Action
 *
 * If the input character does not match any of the above, the function returns
 * {-1}, which is not a valid UserAction_t.
 *
 * @param ch The character to map.
 *
 * @return The corresponding UserAction_t action.
 */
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