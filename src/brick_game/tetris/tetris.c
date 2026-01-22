#include "tetris.h"

/**
 * @brief The main game loop.
 *
 * Runs until the user ends the game.
 *
 * @details
 * The loop runs until the game is over. During each iteration, the user input
 * is processed and the game state is updated and rendered. The loop ends when
 * the game is over.
 *
 * @returns nothing
 */
void game_loop() {
  bool flag = true;

  while (flag) {
    GameState_t *gs = get_game_state();
    int ch = getch();
    render();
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
