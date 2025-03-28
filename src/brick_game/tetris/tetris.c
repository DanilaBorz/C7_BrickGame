#include "tetris.h"

/**
 * @brief Main game loop
 *
 * This function is the main game loop. It continuously requests user input,
 * updates the game state, and renders the game field until the game is over.
 */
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

/**
 * @brief Main function of the program
 *
 * Initializes ncurses, initializes color pairs, initializes game, enters game
 * loop, and then ends ncurses mode and exits.
 *
 * @return 0 on success
 */
int main() {
  init_ncurses();
  init_colors();
  Initialization();
  game_loop();
  endwin();

  return 0;
}
