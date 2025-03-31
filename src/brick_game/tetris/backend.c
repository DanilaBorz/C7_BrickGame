/**
 * @file backend.c
 * @brief Основной модуль игровой логики Tetris
 * @author Данила
 * @date 2025
 *
 * Реализует:
 * - Управление игровым полем
 * - Движение и вращение фигур
 * - Обработку столкновений
 * - Подсчет очков и уровней
 */

#include "backend.h"

/**
 * @brief Returns the current time in milliseconds.
 *
 * @return The current time in milliseconds.
 */
long long get_time() {
  struct timeval t;
  gettimeofday(&t, NULL);

  return (long long)t.tv_sec * 1000 + t.tv_usec / 1000;
}

/**
 * @brief Checks if the specified delay has elapsed since the last update time.
 *
 * This function compares the current time with the last recorded time in the
 * game state. If the difference is greater than or equal to the specified
 * delay, the game state's time is updated to the current time, and the function
 * returns true.
 *
 * @param gs Pointer to the current game state structure.
 * @param delay The delay duration in milliseconds to check against.
 * @return true if the delay has elapsed, false otherwise.
 */
bool timer(GameState_t *gs, int delay) {
  bool result = false;
  long long time = get_time();

  if (time - gs->time >= delay) {
    gs->time = time;
    result = true;
  }

  return result;
}

/**
 * @brief Allocates a matrix of size YxX and returns a pointer to it.
 *
 * The matrix is a two-dimensional array of integers, where each element is
 * initialized to zero.
 *
 * @param Y The number of rows in the matrix.
 * @param X The number of columns in the matrix.
 * @return A pointer to the newly allocated matrix if successful, otherwise
 * NULL.
 */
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

/**
 * @brief Copies the contents of the source matrix to the destination matrix.
 *
 * This function assumes that both matrices have the same dimensions.
 *
 * @param Y The number of rows in the matrices.
 * @param X The number of columns in the matrices.
 * @param src_matrix The source matrix to copy data from.
 * @param dest_matrix The destination matrix to copy data to.
 */
void copy_matrix(int Y, int X, int **src_matrix, int **dest_matrix) {
  for (int i = 0; i < Y; i++) {
    for (int j = 0; j < X; j++) {
      dest_matrix[i][j] = src_matrix[i][j];
    }
  }
}

/**
 * @brief Frees the memory allocated for a matrix.
 *
 * @param Y The number of rows in the matrix.
 * @param matrix The matrix to free memory for.
 */
void free_matrix(int Y, int **matrix) {
  if (matrix != NULL) {
    for (int i = 0; i < Y; i++) {
      free(matrix[i]);
    }
    free(matrix);
  }

  matrix = NULL;
}

/**
 * @brief Frees the memory allocated for the game info structure.
 *
 * This function releases the memory allocated for the game field and
 * the next figure matrix within the GameInfo_t structure.
 *
 * @param gi Pointer to the GameInfo_t structure to be freed.
 */
/**
 * @brief Frees the memory allocated for the game info structure.
 *
 * This function releases the memory allocated for the game field and
 * the next figure matrix within the GameInfo_t structure.
 *
 * @param gi Pointer to the GameInfo_t structure to be freed.
 */
void free_game_info(GameInfo_t *gi) {
  free_matrix(FIELD_Y, gi->field);
  free_matrix(gi->next_size, gi->next);
}

/**
 * @brief Generates a random figure for the game.
 *
 * This function creates a new matrix of a random size and fills it with
 * a randomly chosen figure template.
 *
 * @param size Pointer to an integer where the size of the generated
 *             figure will be stored.
 * @return The generated figure matrix.
 */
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

/**
 * @brief Chooses and sets a Tetris figure pattern in the given matrix.
 *
 * This function clears the provided figure matrix and sets it to represent
 * one of the predefined Tetris figures based on the input random index.
 *
 * @param figure_random An integer representing the random index for selecting
 * the Tetris figure. It should be between 0 and 6 inclusive, corresponding to
 * different Tetris figures.
 * @param figure A pointer to a two-dimensional array where the selected figure
 * will be set.
 * @param size The size of the matrix, indicating both the number of rows and
 * columns.
 */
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

/**
 * @brief Checks for a collision at the spawn location of the figure.
 *
 * This function determines if the current figure, when spawned,
 * will collide with existing blocks in the field or is out of bounds.
 *
 * @param gs Pointer to the current game state.
 * @return true if there is a collision at the spawn location, false otherwise.
 */
bool check_spawn_collision(GameState_t *gs) {
  for (int i = 0; i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      int x = gs->x + j;
      int y = gs->y + i;
      if (((gs->figure_size == 2 || gs->figure_size == 3) &&
           gs->field[1][6] == 1) ||
          ((gs->figure[i][j] == 1 && (y == 0 && gs->field[y][x] == 1) &&
            (y < 0 || y >= FIELD_Y || x < 0 || x >= FIELD_X ||
             gs->field[y][x] == 1)))) {
        return true;
      }
    }
  }
  return false;
}

/**
 * @brief Spawns a new figure in the game.
 *
 * This function frees the current figure and sets the current figure to
 * the next figure. It then generates a new next figure and checks if the
 * spawned figure collides with the field or is out of bounds. If there is
 * a collision, the game status is set to GameOver and the game is over.
 * If there is no collision, the game status is set to Moving and the
 * current time is set. The spawned figure is then ready to be moved.
 *
 * @param gs Pointer to the current game state structure.
 */
void figure_spawn(GameState_t *gs) {
  free_matrix(gs->figure_size, gs->figure);
  gs->figure = gs->next_figure;
  gs->figure_size = gs->next_figure_size;

  int size;
  gs->next_figure = figure_gen(&size);
  gs->next_figure_size = size;
  if (!check_spawn_collision(gs)) gs->y = 0;

  if (check_spawn_collision(gs)) {
    gs->status = GameOver;
    gs->is_playing = false;
  } else {
    gs->time = get_time();
    gs->status = Moving;
  }
}

/**
 * @brief Checks for a collision below the current figure.
 *
 * This function determines if the current figure will collide
 * with existing blocks in the field or is out of bounds when
 * moved down one row.
 *
 * @param gs Pointer to the current game state.
 * @return true if there is a collision below the current figure, false
 * otherwise.
 */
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

/**
 * @brief Handles the collision event for the current figure.
 *
 * This function checks if the current figure has reached the top line
 * or collided with blocks in the field. If the figure has not reached
 * the top line, it updates the field with the figure's position and
 * processes any completed lines. It then checks for a collision at the
 * spawn location of the next figure. If there is no collision, the game
 * state is set to spawn a new figure; otherwise, the game is set to
 * a game over state.
 *
 * @param gs Pointer to the current game state structure.
 */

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

/**
 * @brief Handles the left arrow key event for the current figure.
 *
 * This function checks if the current figure can be moved to the left
 * by checking if the left edge of the figure is within the game field
 * and if there are any blocks in the field that would collide with the
 * figure. If the figure can be moved, the game state is updated to
 * reflect the new position of the figure. If the figure cannot be moved,
 * the game state is set to Attaching to prepare for the figure to be
 * attached to the field.
 *
 * @param gs Pointer to the current game state structure.
 */
void go_left(GameState_t *gs) {
  bool flag = true;
  for (int i = 0; i < gs->figure_size; i++) {
    for (int j = 0; j < gs->figure_size; j++) {
      int x = gs->x + j - 1;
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
  } else {
    gs->status = Moving;
  }
  if (flag) gs->x--;
}

/**
 * @brief Handles the right arrow key event for the current figure.
 *
 * This function checks if the current figure can be moved to the right
 * by checking if the right edge of the figure is within the game field
 * and if there are any blocks in the field that would collide with the
 * figure. If the figure can be moved, the game state is updated to
 * reflect the new position of the figure. If the figure cannot be moved,
 * the game state is set to Attaching to prepare for the figure to be
 * attached to the field.
 *
 * @param gs Pointer to the current game state structure.
 */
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
  } else {
    gs->status = Moving;
  }
  if (flag) gs->x++;
}

/**
 * @brief Used to move a piece down a square in the game.
 *
 * This function moves the current figure down by one row and checks
 * for a collision with the field. If the figure can be moved, the game
 * state is updated to reflect the new position of the figure. If the
 * figure cannot be moved, the game state is set to Attaching to prepare
 * for the figure to be attached to the field.
 *
 * @param gs Pointer to the current game state structure.
 */
void go_down(GameState_t *gs) {
  if (!check_collision(gs)) {
    gs->y++;
    gs->status = Moving;
  } else {
    gs->status = Attaching;
  }
}

/**
 * @brief Handles the down arrow key event for the current figure.
 *
 * This function moves the figure down as far as possible by calling
 * go_down until a collision is detected. When a collision is detected,
 * the game state is set to Attaching to prepare for the figure to be
 * attached to the field.
 *
 * @param gs Pointer to the current game state structure.
 */
void go_down_by_key(GameState_t *gs) {
  while (!check_collision(gs)) {
    gs->y++;
  }
  collision(gs);
}

/**
 * @brief Handles the up arrow key event for the current figure.
 *
 * This function attempts to rotate the current figure clockwise by 90
 * degrees. If the rotated figure would collide with the field or its
 * edges, the rotation is not performed and the game state is not
 * modified.
 *
 * @param gs Pointer to the current game state structure.
 */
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

/**
 * @brief Handles user input events for the current figure.
 *
 * This function checks the provided user action and performs the
 * corresponding action on the current figure. If the action is not
 * recognized, the game state is not modified.
 *
 * Available actions are:
 * - Left: Move the figure to the left.
 * - Right: Move the figure to the right.
 * - Down: Move the figure down.
 * - Action/Up: Rotate the figure clockwise by 90 degrees(Up key is disabled).
 * - Pause: Toggle game pause.
 * - Terminate: End the game.
 *
 * @param gs Pointer to the current game state structure.
 * @param action The user action to handle.
 */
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

/**
 * @brief Updates the game field with the current figure's position.
 *
 * This function takes the current game state and field as input and
 * updates the field with the position of the current figure. It does
 * not modify the game state. The field is updated by setting the
 * corresponding elements of the field matrix to 1 for any blocks
 * of the current figure that are within the game field.
 *
 * @param gs Pointer to the current game state structure.
 * @param field The game field matrix to be updated.
 */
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

/**
 * @brief Initializes the game state for a new game.
 *
 * This function initializes the game state to its starting state. It sets
 * the starting position of the current figure, resets the score and level,
 * and sets the game status to Initial. It also creates a new random figure
 * for the next piece, and copies this figure to the current figure. Finally,
 * it reads the high score from a file if it exists.
 */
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
/**
 * @brief Returns the current state of the game.
 *
 * This function returns a structure that contains all the information
 * about the current state of the game. It includes the current game field,
 * the next figure, the current score, the high score, and the current level.
 *
 * @return A GameInfo_t structure containing the current state of the game.
 */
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

/**
 * @brief Handles scoring and level progress.
 *
 * This function updates the game score based on the number of lines
 * cleared and checks if the game score has reached the next level. If
 * the game score has reached the next level, the level number and game
 * speed are updated. It also checks if the current score is higher than
 * the high score and updates the high score if it is.
 *
 * @param gs Pointer to the current game state structure.
 * @param lines The number of lines cleared.
 */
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

/**
 * @brief Ends the current game.
 *
 * This function sets the game status to GameOver, and frees the memory
 * allocated for the game field, the current figure, and the next figure.
 *
 * @param gs Pointer to the current game state structure.
 */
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

/**
 * @brief Handles user input events.
 *
 * This function takes the user action and updates the game state accordingly.
 * It checks the current game state and performs the corresponding action.
 * It also calls the necessary functions to handle the user input.
 */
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

/**
 * @brief Checks if the top line of the game field is full of blocks.
 *
 * This function checks the top line of the game field and returns true
 * if it is full of blocks, and false otherwise.
 *
 * @param gs Pointer to the current game state structure.
 * @return True if the top line is full of blocks, false otherwise.
 */
bool top_line_check(GameState_t *gs) {
  bool flag = false;

  for (int j = 0; j < FIELD_X && !flag; j++) {
    flag = gs->field[0][j] == 1;
  }

  return flag;
}

/**
 * @brief Shifts all lines from line i to the top of the game field down by one
 * line.
 *
 * This function takes a line number and shifts all lines from that line
 * to the top of the game field down by one line. This is used to remove
 * full lines from the game field.
 *
 * @param gs Pointer to the current game state structure.
 * @param i The line to shift from.
 */
void line_shift(GameState_t *gs, int i) {
  for (int j = i; j > 0; j--) {
    for (int k = 0; k < FIELD_X; k++) {
      gs->field[j][k] = gs->field[j - 1][k];
    }
  }
}

/**
 * @brief Zeros out the top line of the game field.
 *
 * This function sets all blocks in the top line of the game field to 0.
 *
 * @param gs Pointer to the current game state structure.
 */
void top_line_zeros(GameState_t *gs) {
  for (int j = 0; j < FIELD_X; j++) {
    gs->field[0][j] = 0;
  }
}

/**
 * @brief Checks the game field for full lines and removes them.
 *
 * This function starts at the bottom of the game field and checks each
 * line for full lines. If a line is full, it is removed by shifting all
 * lines above it down by one line and then zeroing out the top line.
 * The number of lines removed is stored in the lines variable and then
 * passed to scoring_and_level to update the score and level.
 *
 * @param gs Pointer to the current game state structure.
 */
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

/**
 * @brief Gets the current game state.
 *
 * This function returns a pointer to the current game state structure.
 * The game state structure is a static object that is initialized
 * the first time it is accessed.
 *
 * @return A pointer to the current game state structure.
 */
GameState_t *get_game_state() {
  static GameState_t gs;
  return &gs;
}