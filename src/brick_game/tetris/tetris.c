#include "tetris.h"

#include "../../gui/cli/frontend.h"
#include "backend.h"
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
      while (ch != 'r' && ch != 'q') ch = getch();
      Initialization();
    }

    if (gs->status == GameOver) {
      flag = false;
    }
    userInput(get_key(ch));
    flag = gs->is_playing;
  }
}

// void game_loop() {
//   bool is_playing = true;

//   while (is_playing) {
//     GameState_t *gs = get_game_state();
//     GameInfo_t gi = updateCurrentState(gs);

//     int ch = getch();

//     render(gs->status, gi);
//     free_game_info(&gi);

//     if (gs->status == GameOver) {
//       while (ch != 'r' && ch != 'q') ch = getch();
//       init_game();
//     }

//     timeout(10);

//     userInput(gs, get_user_action(ch));
//     is_playing = gs->is_playing;
//   }