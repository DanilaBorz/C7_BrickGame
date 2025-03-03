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
    {{0, 0}, {0, 1}, {0, 2}, {0, 3}}, // I
    {{0, 0}, {1, 0}, {1, 1}, {1, 2}}, // L
    {{0, 2}, {1, 0}, {1, 1}, {1, 2}}, // Г
    {{0, 0}, {0, 1}, {1, 0}, {1, 1}}, // O
    {{0, 1}, {0, 2}, {1, 0}, {1, 1}}, // Z
    {{0, 1}, {1, 0}, {1, 1}, {1, 2}}, // T
    {{0, 0}, {0, 1}, {1, 1}, {1, 2}}  // S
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
