#include "backend.h"

long long get_time() {
  struct timeval t;
  gettimeofday(&t, NULL);

  return (long long)t.tv_sec * 1000 + t.tv_usec / 1000;
}

bool timer(GameState_t *gs, int delay) {
  bool result = false;
  long long time = get_time();

  if (time - gs->time >= delay) {
    gs->time = time;
    result = true;
  }

  return result;
}

int **create_matrix(int Y, int X) {
  int **result = (int **)calloc(Y, sizeof(int *));

  if (result != NULL) {
    for (int i = 0; i < Y; i++) {
      result[i] = (int *)calloc(X, sizeof(int));

      if (result[i] == NULL) {
        free_matrix(i, result);
        break;
      }
    }
  }

  return result;
}

void copy_matrix(int Y, int X, int **src_matrix, int **dest_matrix) {
  for (int i = 0; i < Y; i++) {
    for (int j = 0; j < X; j++) {
      dest_matrix[i][j] = src_matrix[i][j];
    }
  }
}

void free_matrix(int Y, int **matrix) {
  if (matrix != NULL) {
    for (int i = 0; i < Y; i++) {
      free(matrix[i]);
    }
    free(matrix);
  }

  matrix = NULL;
}

void free_game_info(GameInfo_t *gi) {
  free_matrix(FIELD_Y, gi->field);
  free_matrix(gi->next_size, gi->next);
}

int **figure_gen(int *size) {
  int figure_random = rand() % FIGURES;

  if (figure_random == 0) {
    *size = 4;
  } else if (figure_random == 3) {
    *size = 2;
  } else {
    *size = 3;
  }

  int **figure = create_matrix(*size, *size);

  if (figure != NULL) {
    choose_figure(figure_random, figure, *size);
  }

  return figure;
}

void choose_figure(int figure_random, int **figure, int size) {
  int templates[7][4][2] = {
      {{0, 0}, {0, 1}, {0, 2}, {0, 3}},  // I
      {{0, 0}, {1, 0}, {1, 1}, {1, 2}},  // L
      {{0, 2}, {1, 0}, {1, 1}, {1, 2}},  // Г
      {{0, 0}, {0, 1}, {1, 0}, {1, 1}},  // O
      {{0, 1}, {0, 2}, {1, 0}, {1, 1}},  // Z
      {{0, 1}, {1, 0}, {1, 1}, {1, 2}},  // T
      {{0, 0}, {0, 1}, {1, 1}, {1, 2}}   // S
  };

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      figure[i][j] = 0;
    }
  }

  for (int i = 0; i < 4; i++) {
    int x = templates[figure_random][i][0];
    int y = templates[figure_random][i][1];
    if (x < size && y < size) {
      figure[x][y] = 1;
    }
  }
}

bool check_spawn_collision(GameState_t *gs) {
  for (int i = 0; i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      int x = gs->x + j;
      int y = gs->y + i;
      if (gs->figure[i][j] == 1 && (y == 0 && gs->field[y][x] == 1) && (y < 0 || y >= FIELD_Y || x < 0 ||
                                    x >= FIELD_X || gs->field[y][x] == 1)) {
        return true;
      }
    }
  }
  return false;
}

void figure_spawn(GameState_t *gs) {
  free_matrix(gs->figure_size, gs->figure);
  gs->figure = gs->next_figure;
  gs->figure_size = gs->next_figure_size;

  int size;
  gs->next_figure = figure_gen(&size);
  gs->next_figure_size = size;

  if (gs->figure_size == 2) {
    gs->x = 4;
  } else
    gs->x = 3;

  gs->y = 0;

  if (check_spawn_collision(gs)) {
    gs->status = GameOver;
    gs->is_playing = false;
  } else {
    gs->time = get_time();
    gs->status = Moving;
  }
}

bool check_collision(GameState_t *gs) {
  bool flag = false;
  for (int i = 0; i < gs->figure_size && !flag; i++) {
    for (int j = 0; j < gs->figure_size && !flag; j++) {
      int x = gs->x + j;
      int y = gs->y + i + 1;

      if (gs->figure[i][j] == 1 &&
          (y > FIELD_Y - 1 || (y >= 0 && gs->field[y][x] == 1)))
        flag = true;
    }
  }
  return flag;
}

void collision(GameState_t *gs) {
  bool flag = top_line_check(gs);
  for (int i = 0; !flag && i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      if (gs->figure[i][j] == 1) gs->field[gs->y + i][gs->x + j] = 1;
    }
  }
  lines_proccesing(gs);
  if (!check_spawn_collision(gs))
    gs->status = Spawn;
  else {
    gs->status = GameOver;
    gs->is_playing = false;
  }
}

void go_left(GameState_t *gs) {
  bool flag = true;
  for (int i = 0; i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      int x = gs->x + j - 1;
      int y = gs->y + i;
      if (gs->figure[i][j] == 1  &&
          (x < 0 || x >= FIELD_X || gs->field[y][x] == 1)) {
        flag = false;
      }
    }
  }
  if (check_collision(gs)) {
      gs->status = Attaching;
      flag = false;
    }
  else {
    gs->status = Moving;
  }
  if (flag) gs->x--;
}

void go_right(GameState_t *gs) {
  bool flag = true;
  for (int i = 0; i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      int x = gs->x + j + 1;
      int y = gs->y + i;
      if (gs->figure[i][j] == 1 &&
          (x < 0 || x >= FIELD_X || gs->field[y][x] == 1)) {
        flag = false;
      }
    }
  }
  if (check_collision(gs)) {
      gs->status = Attaching;
      flag = false;
    }
  else {
    gs->status = Moving;
  }
  if (flag) gs->x++;
}

void go_down(GameState_t *gs) {
  if (!check_collision(gs)) {
    gs->y++;
    gs->status = Moving;
  } else {
      gs->status = Attaching;
  }
}

void go_down_by_key(GameState_t *gs) {
  while (!check_collision(gs)) {
    gs->y++;
  }
  collision(gs);
}

void go_rotate(GameState_t *gs) {
  int size = gs->figure_size;
  bool flag = true;
  int **temp_figure = create_matrix(size, size);

  if (size == 4) {
    bool is_horizontal = ((gs->figure[1][0] == 1 && gs->figure[1][3] == 1) ||
                          (gs->figure[0][0] == 1 && gs->figure[0][3] == 1));
    if (is_horizontal) {
      for (int i = 0; i < size; i++) temp_figure[i][1] = 1;
    } else {
      for (int j = 0; j < size; j++) temp_figure[1][j] = 1;
    }
    for (int i = 0; i < size && flag; i++) {
      for (int j = 0; j < size && flag; j++) {
        int x = gs->x + j;
        int y = gs->y + i;
        if (temp_figure[i][j] == 1 && (x < 0 || x >= FIELD_X || y < 0 ||
                                       y >= FIELD_Y || gs->field[y][x] == 1)) {
          flag = false;
        }
      }
    }
  } else {
    for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
        temp_figure[size - j - 1][i] = gs->figure[i][j];
      }
    }
    for (int i = 0; i < size && flag; i++) {
      for (int j = 0; j < size && flag; j++) {
        int x = gs->x + j;
        int y = gs->y + i;
        if (temp_figure[i][j] == 1 && (x < 0 || x >= FIELD_X || y < 0 ||
                                       y >= FIELD_Y || gs->field[y][x] == 1)) {
          flag = false;
        }
      }
    }
  }
  if (flag) {
    free_matrix(size, gs->figure);
    gs->figure = temp_figure;
  } else {
    free_matrix(size, temp_figure);
  }
}

void figure_move(GameState_t *gs, UserAction_t action) {
  if (action == Left && !gs->pause)
    go_left(gs);
  else if (action == Right && !gs->pause)
    go_right(gs);
  else if (action == Down && !gs->pause)
    go_down_by_key(gs);
  else if ((action == Action || action == Up) && !gs->pause)
    go_rotate(gs);
  else if (action == Pause)
    gs->pause = !gs->pause;
  else if (action == Terminate)
    end_game(gs);
  if (timer(gs, 700 - (gs->level * (60))) && !gs->pause) gs->status = Shifting;
}

void update_field(GameState_t *gs, int **field) {
  for (int i = 0; i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      int x = gs->x + j;
      int y = gs->y + i;

      if (gs->figure[i][j] == 1 && y >= 0 && y < FIELD_Y && x >= 0 &&
          x < FIELD_X)
        field[y][x] = 1;
    }
  }
}

void Initialization() {
  GameState_t *gs = get_game_state();
  gs->x = X_START;
  gs->y = Y_START;
  gs->score = 0;
  gs->level = 1;
  gs->status = Initial;
  gs->speed = 1;
  gs->pause = false;
  gs->is_playing = true;
  gs->time = get_time();

  gs->field = create_matrix(FIELD_Y, FIELD_X);
  srand(get_time());

  int size;
  gs->next_figure = figure_gen(&size);
  gs->next_figure_size = size;
  gs->figure = create_matrix(size, size);
  gs->figure_size = size;
  copy_matrix(size, size, gs->next_figure, gs->figure);
  FILE *file = fopen("high_score.txt", "r");
  if (file) {
    fscanf(file, "%d", &gs->high_score);
    fclose(file);
  }
}
GameInfo_t updateCurrentState() {
  GameState_t *gs = get_game_state();
  GameInfo_t gi;
  gi.speed = gs->speed;
  gi.score = gs->score;
  gi.high_score = gs->high_score;
  gi.level = gs->level;

  gi.field = create_matrix(FIELD_Y, FIELD_X);
  copy_matrix(FIELD_Y, FIELD_X, gs->field, gi.field);

  if (gi.field != NULL) update_field(gs, gi.field);

  int size = gs->next_figure_size;
  gi.next = create_matrix(size, size);
  copy_matrix(size, size, gs->next_figure, gi.next);
  gi.next_size = size;
  gi.pause = gs->pause;

  return gi;
}

void scoring_and_level(GameState_t *gs, int lines) {
  int score_up = 600;
  if (lines == 1) {
    gs->score += 100;
  } else if (lines == 2) {
    gs->score += 300;
  } else if (lines == 3) {
    gs->score += 700;
  } else if (lines == 4) {
    gs->score += 1500;
  }
  if (gs->score >= score_up && gs->level < 10) {
    gs->level = gs->score / score_up + 1;
    gs->speed = gs->level;
  }
  if (gs->score > gs->high_score) {
    gs->high_score = gs->score;
    FILE *file = fopen("high_score.txt", "w");
    if (file) {
      fprintf(file, "%d", gs->high_score);
      fclose(file);
    }
  }
}

void end_game(GameState_t *gs) {
  if (gs->status != GameOver) {
    gs->is_playing = false;
  }
  free_matrix(FIELD_Y, gs->field);
  free_matrix(gs->figure_size, gs->figure);
  free_matrix(gs->next_figure_size, gs->next_figure);
  gs->field = NULL;
  gs->figure = NULL;
  gs->next_figure = NULL;
}

void userInput(UserAction_t action, bool hold) {
  (void)hold;
  GameState_t *gs = get_game_state();
  if (gs->status == Initial) {
    if (action == Terminate)
      end_game(gs);
    else if (action == Start)
      gs->status = Spawn;

  } else if (gs->status == Spawn) {
    if (action == Terminate)
      end_game(gs);
    else
      figure_spawn(gs);

  } else if (gs->status == Moving) {
    figure_move(gs, action);
  } else if (gs->status == Shifting) {
    go_down(gs);
  } else if (gs->status == Attaching) {
    collision(gs);
  } else if (gs->status == GameOver) {
    end_game(gs);
  }
}

bool top_line_check(GameState_t *gs) {
  bool flag = false;

  for (int j = 0; j < FIELD_X && !flag; j++) {
    flag = gs->field[0][j] == 1;
  }

  return flag;
}

void line_shift(GameState_t *gs, int i) {
  for (int j = i; j > 0; j--) {
    for (int k = 0; k < FIELD_X; k++) {
      gs->field[j][k] = gs->field[j - 1][k];
    }
  }
}

void top_line_zeros(GameState_t *gs) {
  for (int j = 0; j < FIELD_X; j++) {
    gs->field[0][j] = 0;
  }
}

void lines_proccesing(GameState_t *gs) {
  int lines = 0;
  for (int i = FIELD_Y - 1; i >= 0; i--) {
    bool full_line = true;

    for (int j = 0; j < FIELD_X && full_line; j++) {
      if (gs->field[i][j] == 0) {
        full_line = false;
      }
    }

    if (full_line) {
      line_shift(gs, i);
      top_line_zeros(gs);
      i++;
      lines++;
    }
  }
  scoring_and_level(gs, lines);
}

GameState_t *get_game_state() {
  static GameState_t gs;
  return &gs;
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