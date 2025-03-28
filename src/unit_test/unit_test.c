#include "unit_test.h"

START_TEST(terminate_during_pause) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  userInput(-1, 0);     // ERR -> -1 (невалидное действие)
  userInput(Pause, 0);  // 'p' -> Pause
  ck_assert_int_eq(gs->pause, true);

  userInput(Terminate, 0);  // 'q' -> Terminate
  ck_assert_int_eq(gs->is_playing, false);

  free_game_info(&gi);
}
END_TEST

START_TEST(high_score_update) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  gs->score = 1000;
  scoring_and_level(gs, 4);
  ck_assert_int_eq(gs->high_score, 2500);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(check_spawn_collision_no_collision) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  for (int i = 0; i < FIELD_Y; i++) {
    for (int j = 0; j < FIELD_X; j++) {
      gs->field[i][j] = 0;
    }
  }
  ck_assert_int_eq(check_spawn_collision(gs), false);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(check_collision_no_collision) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  for (int i = 0; i < FIELD_Y; i++) {
    for (int j = 0; j < FIELD_X; j++) {
      gs->field[i][j] = 0;
    }
  }
  gs->x = 3;
  gs->y = 0;
  ck_assert_int_eq(check_collision(gs), false);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(collision_adds_figure_to_field) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  gs->x = 3;
  gs->y = 0;
  collision(gs);
  for (int i = 0; i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      if (gs->figure[i][j] == 1) {
        ck_assert_int_eq(gs->field[gs->y + i][gs->x + j], 1);
      }
    }
  }
  ck_assert_int_eq(gs->status, GameOver);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(init_1) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  ck_assert_int_eq(gs->score, 0);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(init_2) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  ck_assert_int_eq(gs->level, 1);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(start_1) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  ck_assert_int_eq(gs->status, Spawn);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(spawn_1) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);      // 'r' -> Start
  userInput(Terminate, 0);  // 'q' -> Terminate
  ck_assert_int_eq(gs->is_playing, false);

  free_game_info(&gi);
}
END_TEST

START_TEST(spawn_2) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  userInput(-1, 0);     // ERR -> -1 (невалидное действие)
  ck_assert_int_eq(gs->status, Moving);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(moving_left) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  userInput(-1, 0);     // ERR -> -1 (невалидное действие)
  userInput(Left, 0);   // KEY_LEFT -> Left
  ck_assert_int_eq(gs->pause, false);
  ck_assert_int_eq(gs->status, Moving);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(moving_right) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  userInput(-1, 0);     // ERR -> -1 (невалидное действие)
  userInput(Right, 0);  // KEY_RIGHT -> Right
  ck_assert_int_eq(gs->pause, false);
  ck_assert_int_eq(gs->status, Moving);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(moving_down) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  userInput(-1, 0);     // ERR -> -1 (невалидное действие)
  userInput(Down, 0);   // KEY_DOWN -> Down
  ck_assert_int_eq(gs->pause, false);
  ck_assert_int_eq(gs->status, Spawn);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(init_3) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  ck_assert_int_eq(gs->pause, false);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(init_4) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Terminate, 0);  // 'q' -> Terminate
  ck_assert_int_eq(gs->is_playing, false);

  free_game_info(&gi);
}
END_TEST

START_TEST(moving_action) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);   // 'r' -> Start
  userInput(-1, 0);      // ERR -> -1 (невалидное действие)
  userInput(Action, 0);  // 'w' -> Action
  ck_assert_int_eq(gs->pause, false);
  ck_assert_int_eq(gs->status, Moving);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(moving_pause) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  userInput(-1, 0);     // ERR -> -1 (невалидное действие)
  userInput(Pause, 0);  // 'p' -> Pause
  ck_assert_int_eq(gs->pause, true);
  ck_assert_int_eq(gs->status, Moving);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(moving_terminate) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);      // 'r' -> Start
  userInput(-1, 0);         // ERR -> -1 (невалидное действие)
  userInput(Terminate, 0);  // 'q' -> Terminate
  ck_assert_int_eq(gs->is_playing, false);
  ck_assert_int_eq(gs->status, Moving);

  free_game_info(&gi);
}
END_TEST

START_TEST(go_down_moves_figure) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  gs->x = 3;
  gs->y = 0;

  int initial_y = gs->y;

  go_down(gs);

  ck_assert_int_eq(gs->y, initial_y + 1);
  ck_assert_int_eq(gs->status, Moving);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(gameover_1) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  while (gs->status != GameOver && gs->is_playing) {
    userInput(Down, 0);  // KEY_DOWN -> Down
  }
  ck_assert_int_eq(gs->is_playing, false);
  ck_assert_int_eq(gs->status, GameOver);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(rotate_figure) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);   // 'r' -> Start
  userInput(-1, 0);      // ERR -> -1 (невалидное действие)
  userInput(Action, 0);  // 'w' -> Action
  ck_assert_int_eq(gs->status, Moving);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(pause_and_resume) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  userInput(Start, 0);  // 'r' -> Start
  userInput(-1, 0);     // ERR -> -1 (невалидное действие)
  userInput(Pause, 0);  // 'p' -> Pause
  ck_assert_int_eq(gs->pause, true);

  userInput(Pause, 0);  // 'p' -> Pause (снятие паузы)
  ck_assert_int_eq(gs->pause, false);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(go_left_moves_figure) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  gs->x = 5;
  gs->y = 0;
  go_left(gs);
  ck_assert_int_eq(gs->x, 4);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(go_left_no_move_at_left_edge) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  gs->x = 0;
  gs->y = 0;
  go_left(gs);
  ck_assert_int_eq(gs->x, 0);

  free_game_info(&gi);
  end_game(gs);
}
END_TEST

START_TEST(lines_proccesing_removes_single_line) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  for (int j = 0; j < FIELD_X; j++) {
    gs->field[FIELD_Y - 1][j] = 1;
  }
  lines_proccesing(gs);
  for (int j = 0; j < FIELD_X; j++) {
    ck_assert_int_eq(gs->field[FIELD_Y - 1][j], 0);
  }
  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(lines_proccesing_score_increase) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  int initial_score = gs->score;

  for (int j = 0; j < FIELD_X; j++) {
    gs->field[FIELD_Y - 1][j] = 1;
  }
  lines_proccesing(gs);
  ck_assert_int_eq(gs->score, initial_score + 100);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(figure_move_left) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  int initial_x = gs->x;
  UserAction_t action = Left;

  figure_move(gs, action);

  ck_assert_int_eq(gs->x, initial_x - 1);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(scoring_and_level_single_line) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  int initial_score = gs->score;
  int lines = 1;

  scoring_and_level(gs, lines);

  ck_assert_int_eq(gs->score, initial_score + 100);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(scoring_and_level_level_up) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();
  gs->score = 600;
  int lines = 1;

  scoring_and_level(gs, lines);

  ck_assert_int_eq(gs->level, 2);

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(timer_test) {
  GameState_t *gs = get_game_state();
  gs->time = get_time() - 1000;

  ck_assert_int_eq(timer(gs, 500), true);

  gs->time = get_time();
  ck_assert_int_eq(timer(gs, 1000), false);

  end_game(gs);
}
END_TEST

START_TEST(go_rotate_general_case) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  free_matrix(gs->figure_size, gs->figure);
  gs->figure_size = 3;
  gs->figure = create_matrix(3, 3);

  gs->figure[0][1] = 1;
  gs->figure[1][0] = 1;
  gs->figure[1][1] = 1;
  gs->figure[1][2] = 1;

  int **original_figure = create_matrix(3, 3);
  copy_matrix(3, 3, gs->figure, original_figure);

  go_rotate(gs);

  ck_assert_int_eq(gs->figure[1][0], original_figure[0][1]);
  ck_assert_int_eq(gs->figure[2][1], original_figure[1][0]);

  free_matrix(3, original_figure);
  end_game(gs);
  free_game_info(&gi);
}
END_TEST

START_TEST(go_rotate_i_piece_horizontal) {
  Initialization();
  GameState_t *gs = get_game_state();
  GameInfo_t gi = updateCurrentState();

  free_matrix(gs->figure_size, gs->figure);
  gs->figure_size = 4;
  gs->figure = create_matrix(4, 4);
  gs->figure[1][0] = 1;
  gs->figure[1][1] = 1;
  gs->figure[1][2] = 1;
  gs->figure[1][3] = 1;

  go_rotate(gs);

  ck_assert_int_eq(gs->figure[0][1], 1);
  ck_assert_int_eq(gs->figure[1][1], 1);
  ck_assert_int_eq(gs->figure[2][1], 1);
  ck_assert_int_eq(gs->figure[3][1], 1);

  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      if (i != 1 && j != 1) {
        ck_assert_int_eq(gs->figure[i][j], 0);
      }
    }
  }

  end_game(gs);
  free_game_info(&gi);
}
END_TEST

Suite *tetris_suite() {
  Suite *s = suite_create("tetris_suite");
  TCase *tc = tcase_create("tetris_tc");

  tcase_add_test(tc, terminate_during_pause);
  tcase_add_test(tc, high_score_update);
  tcase_add_test(tc, check_spawn_collision_no_collision);
  tcase_add_test(tc, check_collision_no_collision);
  tcase_add_test(tc, collision_adds_figure_to_field);
  tcase_add_test(tc, init_1);
  tcase_add_test(tc, init_2);
  tcase_add_test(tc, moving_action);
  tcase_add_test(tc, moving_pause);
  tcase_add_test(tc, init_3);
  tcase_add_test(tc, init_4);
  tcase_add_test(tc, start_1);
  tcase_add_test(tc, moving_left);
  tcase_add_test(tc, moving_right);
  tcase_add_test(tc, moving_down);
  tcase_add_test(tc, moving_terminate);
  tcase_add_test(tc, go_down_moves_figure);
  tcase_add_test(tc, moving_terminate);
  tcase_add_test(tc, gameover_1);
  tcase_add_test(tc, rotate_figure);
  tcase_add_test(tc, pause_and_resume);
  tcase_add_test(tc, go_left_moves_figure);
  tcase_add_test(tc, lines_proccesing_removes_single_line);
  tcase_add_test(tc, scoring_and_level_single_line);
  tcase_add_test(tc, scoring_and_level_level_up);
  tcase_add_test(tc, figure_move_left);
  tcase_add_test(tc, spawn_1);
  tcase_add_test(tc, spawn_2);
  tcase_add_test(tc, go_left_no_move_at_left_edge);
  tcase_add_test(tc, lines_proccesing_score_increase);
  tcase_add_test(tc, timer_test);
  tcase_add_test(tc, go_rotate_general_case);
  tcase_add_test(tc, go_rotate_i_piece_horizontal);

  suite_add_tcase(s, tc);
  return s;
}

int main() {
  Suite *s = tetris_suite();
  SRunner *sr = srunner_create(s);
  int tf = 0;

  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_VERBOSE);
  tf = srunner_ntests_failed(sr);
  int number_failed = srunner_ntests_failed(sr);

  if (number_failed == 0) {
    printf("\033[32mALL TESTS PASSED\033[0m\n");
  } else {
    printf("\033[31mSOME TESTS FAILED\033[0m\n");
  }
  srunner_free(sr);

  return tf > 0;
}