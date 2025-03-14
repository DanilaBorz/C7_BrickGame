#include "tetris.h"

int main() {
  init_ncurses();
  init_colors();
  Initialization();
  game_loop();
  endwin();

  return 0;
}

void game_loop() {
  bool flag = true;

  while (flag) {
    GameState_t *gs = get_game_state();
    GameInfo_t gi = updateCurrentState();
    int ch = getch();
    render(gi);
    free_game_info(&gi);

    if (gs->status == GameOver) {
      flag = false;
    }
    if (gs->status != GameOver) {
      userInput(get_key(ch), 0);
    }
    flag = gs->is_playing;
  }
}