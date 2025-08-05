CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
LDFLAGS = -lncurses

SYSTEM := $(shell uname -s)
ifeq ($(SYSTEM),Linux)
    CHECK_LIBS = -lcheck -lsubunit -lm -lrt -lpthread
endif
ifeq ($(SYSTEM),Darwin)
    CHECK_LIBS = -lcheck -lm -lpthread
endif

INSTALL_DIR ?= ../tetris

LIB_SRC = \
    brick_game/tetris/fsm/fsm.c \
    brick_game/tetris/backend/backend.c \
    brick_game/tetris/score/score.c \
    brick_game/tetris/figure/figure.c

UI_SRC = \
    gui/cli/frontend/frontend.c \
    gui/cli/game/rungame.c

MAIN_SRC = gui/cli/game/main.c
TEST_SRC = tests/tests.c

LIB_OBJ = $(LIB_SRC:.c=.o)
UI_OBJ = $(UI_SRC:.c=.o)
MAIN_OBJ = $(MAIN_SRC:.c=.o)
TEST_OBJ = $(TEST_SRC:.c=.o)

TARGET = tetris_game
TEST_BIN = run_tests
LIB = libtetris.a

.PHONY: all install uninstall clean dvi dist test gcov_report

all: $(TARGET)

$(LIB): $(LIB_OBJ)
	ar rcs $@ $^

$(TARGET): $(MAIN_OBJ) $(UI_OBJ) $(LIB)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

install: $(TARGET)
	mkdir -p $(INSTALL_DIR)
	cp $(TARGET) $(INSTALL_DIR)/
	@echo "Installed"

uninstall:
	rm -f $(INSTALL_DIR)/$(TARGET)
	rm -rf $(INSTALL_DIR)
	@echo "Uninstalled"

test: CFLAGS += -DTEST -fprofile-arcs -ftest-coverage -g
test: LDFLAGS += $(CHECK_LIBS)
test: $(LIB_OBJ) $(UI_OBJ) $(TEST_OBJ)
	$(CC) $(CFLAGS) $^ -o $(TEST_BIN) $(LDFLAGS)
	./$(TEST_BIN)

gcov_report: test
	mkdir -p gcov_report
	lcov -c -d . -o coverage.info
	lcov --remove coverage.info '/usr/*' '*/tests/*' 'gui/cli/frontend/*' 'gui/cli/game/rungame.c' --ignore-errors unused,unsupported -o coverage.info.cleaned
	genhtml coverage.info.cleaned -o gcov_report
	open gcov_report/index.html

dvi:
	open documentation/index.html

dist:
	mkdir -p ../brick_game_dist
	cp -a brick_game ../brick_game_dist/
	cp -a gui ../brick_game_dist/
	cp -a documentation ../brick_game_dist/
	@if compgen -G "*.c" > /dev/null; then cp *.c ../brick_game_dist/; fi
	@if test -f Makefile; then cp Makefile ../brick_game_dist/; fi

	find ../brick_game_dist -name '*.o' -delete
	find ../brick_game_dist -name '*.gcda' -delete
	find ../brick_game_dist -name '*.gcno' -delete
	find ../brick_game_dist -name '*.gcov' -delete
	rm -f ../brick_game_dist/tetris_game ../brick_game_dist/run_tests ../brick_game_dist/*.a

	tar -czf ../brick_game.tar.gz -C ../brick_game_dist .
	rm -rf ../brick_game_dist

clean:
	rm -f $(LIB_OBJ) $(UI_OBJ) $(MAIN_OBJ) $(TEST_OBJ) $(TARGET) $(TEST_BIN) $(LIB)
	rm -rf gcov_report dist
	rm -f coverage.info coverage.info.cleaned
	find . -type f \( -name '*.gcda' -o -name '*.gcno' -o -name '*.gcov' -o -name '*.info' -o -name '*.a' \) -delete
