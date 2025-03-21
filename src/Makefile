SHELL = /bin/sh

CFLAGS = -Wall -Wextra -Werror -std=c11
LDFLAGS = -lcheck -lm -lncurses 
SRC = brick_game/tetris/backend.c gui/cli/frontend.c brick_game/tetris/tetris.c
GCOV_FLAGS = --coverage -fprofile-arcs -ftest-coverage

OS_NAME = $(shell uname)

ifeq (${OS_NAME}, Linux)
	LDFLAGS_TEST = -lcheck  -lsubunit -lm -lncurses
else ifeq (${OS_NAME}, Darwin)
	LDFLAGS_TEST = -lcheck -lm
else
	LDFLAGS_TEST = -lcheck
endif

.PHONY: all libtetris.a install uninstall test gcov_report format format-fix cppcheck valgrind clean

all: clear install

libtetris.a: $(SRC)
	rm -rf game
	mkdir -p game 
	gcc $(CFLAGS) -c $(SRC) -I./brick_game/tetris
	ar rcs game/libtetris.a *.o
	mv *.o game/  
	rm -f game/*.o


install: clean libtetris.a
	gcc $(CFLAGS) brick_game/tetris/tetris.c -o game/tetris -L./game -ltetris $(LDFLAGS)

run: install
	./game/tetris

uninstall:
	rm -rf tetris 
	rm -rf game 

clean:
	rm -rf game
	rm -rf gcov
	rm -f unit_test/unit_test
	rm -f unit_test/high_score.txt
	rm -f high_score.txt

test: clean libtetris.a
	gcc $(CFLAGS) unit_test/unit_test.c -o unit_test/unit_test -L./game -ltetris $(LDFLAGS_TEST) #  -L./game -ltetris $(LDFLAGS)
	cd unit_test && ./unit_test

gcov_report: clean libtetris.a
	mkdir -p gcov
	gcc $(CFLAGS) $(GCOV_FLAGS) unit_test/unit_test.c brick_game/tetris/backend.c -lncurses -Lgame -ltetris $(LDFLAGS) -o gcov/gcov_test
	cd gcov && ./gcov_test
	lcov --capture --directory . --output-file gcov/coverage.info
	lcov --remove gcov/coverage.info '*unit_test/*' --output-file gcov/coverage.info
	genhtml -o gcov/report gcov/coverage.info
	#$(OPEN) gcov/report/brick_game/tetris/index.html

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
	@cppcheck --enable=all --std=c11 --platform=unix64 --suppress=missingIncludeSystem brick_game/tetris/tetris.c unit_test/unit_test.c

clear:
	clear