SHELL = /bin/sh

# Compiler flags
CFLAGS = -Wall -Wextra -Werror -std=c11
GCOV_FLAGS = --coverage -fprofile-arcs -ftest-coverage

# Source files
LIB_SRC = brick_game/tetris/backend.c 
FRONTEND_SRC = gui/cli/frontend.c
MAIN_SRC = brick_game/tetris/tetris.c
TEST_SRC = unit_test/unit_test.c

# Library names
LIB_NAME = libtetris.a
EXEC_NAME = tetris

# Platform detection and specific flags
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Linux)
    # Linux flags
    LDFLAGS = -lm -lncurses
    LDFLAGS_TEST = -lcheck -lsubunit -lm -lpthread
    NCURSES_INSTALL_CMD = apt-get install -y libncurses5-dev
else ifeq ($(UNAME_S),Darwin)
    # macOS flags
    LDFLAGS = -lm -lncurses
    LDFLAGS_TEST = -lcheck
    CHECK_INSTALL_CMD = brew install check
    NCURSES_INSTALL_CMD = brew install ncurses
else
    # Default flags for other systems
    LDFLAGS = -lm
    LDFLAGS_TEST = -lcheck
endif

.PHONY: all lib install uninstall test gcov_report format format-fix cppcheck valgrind clean clean_score clear dvi dist install-deps run

all: clear install

# Install dependencies
install-deps:
ifeq ($(UNAME_S),Linux)
	@apt-get update
	@$(CHECK_INSTALL_CMD)
	@$(NCURSES_INSTALL_CMD)
else ifeq ($(UNAME_S),Darwin)
	@brew update
	@$(CHECK_INSTALL_CMD)
	@$(NCURSES_INSTALL_CMD)
endif

# Build core library (game logic only)
lib: $(LIB_SRC)
	@mkdir -p game
	@gcc $(CFLAGS) -c $(LIB_SRC) -I./brick_game/tetris
	@ar rcs game/$(LIB_NAME) *.o
	@rm -f *.o
	@echo "Library built successfully!"

# Build executable with frontend
install: clean lib
	@gcc $(CFLAGS) $(MAIN_SRC) $(FRONTEND_SRC) -o game/$(EXEC_NAME) \
		-L./game -ltetris $(LDFLAGS)
	@echo "Game installed successfully!"

run: install
	@./game/$(EXEC_NAME)

uninstall:
	@rm -rf game
	@echo "Game uninstalled!"

# Test targets
test: clean lib
	@gcc $(CFLAGS) $(TEST_SRC) -o unit_test/unit_test \
		-L./game -ltetris $(LDFLAGS_TEST)
	@cd unit_test && ./unit_test

gcov_report: clean
	@mkdir -p gcov
	@gcc $(CFLAGS) $(GCOV_FLAGS) $(TEST_SRC) $(LIB_SRC) -o gcov/gcov_test \
		$(LDFLAGS_TEST)
	@cd gcov && ./gcov_test
	@lcov --capture --directory . --output-file gcov/coverage.info
	@lcov --remove gcov/coverage.info '*unit_test/*' --output-file gcov/coverage.info
	@genhtml -o gcov/report gcov/coverage.info
	@echo "Coverage report generated in gcov/report/"

# Code quality targets
format:
	@test -f .clang-format || (echo "Error: .clang-format file not found!" && exit 1)
	@find . -type f -name "*.c" -exec clang-format -n {} \;
	@find . -type f -name "*.h" -exec clang-format -n {} \;

format-fix:
	@test -f .clang-format || (echo "Error: .clang-format file not found!" && exit 1)
	@find . -type f -name "*.c" -exec clang-format -i {} \;
	@find . -type f -name "*.h" -exec clang-format -i {} \;
	@echo "Formatting fixed!"

valgrind: test
ifeq ($(UNAME_S),Linux)
	@cd unit_test && valgrind --tool=memcheck --leak-check=full ./unit_test
else
	@echo "Valgrind is not available on macOS. Use:"
	@echo "brew install valgrind"
endif

cppcheck:
	@cppcheck --enable=all --std=c11 --platform=unix64 \
		--suppress=missingIncludeSystem $(LIB_SRC) $(TEST_SRC)

# Основная очистка (не удаляет high_score.txt)
clean:
	@rm -rf game
	@rm -rf gcov
	@rm -f unit_test/unit_test
	@rm -f unit_test/high_score.txt
	@rm -rf doxygen
	@rm -f tetris_project.tar.gz
	@echo "Clean complete!"

# Дополнительная очистка, которая удаляет и high_score.txt
clean_score: clean
	@rm -f high_score.txt
	@echo "High score file removed!"

clear:
	@clear

# Documentation targets
dvi: clean
	@doxygen Doxyfile
	@echo "Documentation generated in doxygen/"

# Archive targets
dist: clean
	@mkdir -p tetris_project
	@cp -r brick_game tetris_project/
	@cp -r gui tetris_project/
	@cp -r unit_test tetris_project/
	@cp Makefile tetris_project/
	@cp Doxyfile tetris_project/
	@tar -czvf tetris_project.tar.gz tetris_project/
	@rm -rf tetris_project/
	@echo "Distribution package created: tetris_project.tar.gz"