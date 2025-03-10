#include "frontend.h"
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

void init_colors() {
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);  // Пустые клетки
    init_pair(5, COLOR_CYAN, COLOR_CYAN);    // Закрашенные клетки
}

void render(GameInfo_t gi) {
    refresh();
    // Отрисовываем только игровое поле
    WINDOW *game_window = print_game_field(gi);
    wrefresh(game_window);

    // Очищаем окно после отрисовки
    if (game_window != NULL) {
        delwin(game_window);
    }
}

WINDOW *print_game_field(GameInfo_t gi) {
    // Создаём окно для игрового поля
    WINDOW *game_window = newwin(GAME_FIELD_Y, GAME_FIELD_X, TOP_MARGIN, CONTROLS_X + 1);
    for (int i = 0; i < FIELD_Y; i++) {
        for (int j = 0; j < FIELD_X; j++) {
            if (gi.field[i][j] == 1) {
                wattron(game_window, COLOR_PAIR(5));  // Закрашенная клетка
                mvwprintw(game_window, i + 1, 3 * j + 1, "   ");
                wattroff(game_window, COLOR_PAIR(5));
            } else {
                wattron(game_window, COLOR_PAIR(1));  // Пустая клетка
                mvwprintw(game_window, i + 1, 3 * j + 1, "  .");
                wattroff(game_window, COLOR_PAIR(1));
            }
        }
    }

    return game_window;
}