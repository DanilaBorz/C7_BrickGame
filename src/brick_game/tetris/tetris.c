#include "tetris.h"
#include "backend.h"
#include "../../gui/cli/frontend.h"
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
      while (ch != 'r' && ch != 'R' && ch != 'q' && ch != 'Q') ch = getch();
      if (ch == 'r' || ch == 'R') {
        Initialization();
      } else {
        flag = false;
      }
    }
    timeout(10);
    userInput(get_key(ch));
    flag = gs->is_playing;
  }
}