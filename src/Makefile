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

# Platform-specific flags
OS_NAME = $(shell uname)
ifeq ($(OS_NAME), Linux)
    LDFLAGS = -lm -lncurses
    LDFLAGS_TEST = -lcheck -lsubunit -lm
else ifeq ($(OS_NAME), Darwin)
    LDFLAGS = -lm
    LDFLAGS_TEST = -lcheck -lm
else
    LDFLAGS = -lm
    LDFLAGS_TEST = -lcheck
endif

.PHONY: all lib install uninstall test gcov_report format format-fix cppcheck valgrind clean clear dvi

all: clear install

# Build core library (game logic only)
lib: $(LIB_SRC)
	mkdir -p game
	gcc $(CFLAGS) -c $(LIB_SRC) -I./brick_game/tetris
	ar rcs game/$(LIB_NAME) *.o
	rm -f *.o

# Build executable with frontend
install: clean lib
	gcc $(CFLAGS) $(MAIN_SRC) $(FRONTEND_SRC) -o game/$(EXEC_NAME) \
		-L./game -ltetris $(LDFLAGS)

run: install
	./game/$(EXEC_NAME)

uninstall:
	rm -rf game

# Test targets
test: clean lib
	gcc $(CFLAGS) $(TEST_SRC) -o unit_test/unit_test \
		-L./game -ltetris $(LDFLAGS_TEST)
	cd unit_test && ./unit_test

gcov_report: clean
	mkdir -p gcov
	gcc $(CFLAGS) $(GCOV_FLAGS) $(TEST_SRC) $(LIB_SRC) -o gcov/gcov_test \
		$(LDFLAGS_TEST)
	cd gcov && ./gcov_test
	lcov --capture --directory . --output-file gcov/coverage.info
	lcov --remove gcov/coverage.info '*unit_test/*' --output-file gcov/coverage.info
	genhtml -o gcov/report gcov/coverage.info
	
# Code quality targets
format:
	@test -f .clang-format || (echo "Error: .clang-format file not found!" && exit 1)
	@find . -type f -name "*.c" -exec clang-format -n {} \;
	@find . -type f -name "*.h" -exec clang-format -n {} \;

format-fix:
	@test -f .clang-format || (echo "Error: .clang-format file not found!" && exit 1)
	@find . -type f -name "*.c" -exec clang-format -i {} \;
	@find . -type f -name "*.h" -exec clang-format -i {} \;

valgrind: test
	cd unit_test && valgrind --tool=memcheck --leak-check=full ./unit_test

cppcheck:
	cppcheck --enable=all --std=c11 --platform=unix64 \
		--suppress=missingIncludeSystem $(LIB_SRC) $(TEST_SRC)

clean:
	rm -rf game
	rm -rf gcov
	rm -f unit_test/unit_test
	rm -f unit_test/high_score.txt
	rm -f high_score.txt
	rm -rf doxygen
clear:
	clear

# Documentation targets
dvi: clean
	doxygen Doxyfile

# archive targets
dist: clean
	mkdir -p tetris_project
	cp -r brick_game tetris_project/
	cp -r gui tetris_project/
	cp -r unit_test tetris_project/
	cp Makefile tetris_project/
	cp Doxyfile tetris_project/
	tar -czvf tetris_project.tar.gz tetris_project/
	rm -rf tetris_project/