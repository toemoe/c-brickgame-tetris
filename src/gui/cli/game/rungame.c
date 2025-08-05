#include "rungame.h"

void initializeGame() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  nodelay(stdscr, TRUE);
  curs_set(0);

  clear();
  resetGameField();
  readScore(&stats);
  currentState = Start;
  screenStart();
  refresh();
}

void runGame(void) {
  initializeGame();

  int ch;
  while (1) {
    ch = getch();
    signalType signal = getSignal(ch);

    if (signal == EscapeButton) {
      currentState = ExitState;
      break;
    }

    actionSignal(signal);

    struct timespec ts;

    if (currentState == Moving) {
      ts.tv_sec = 0;
      ts.tv_nsec = stats.speed * 1000000L;
      nanosleep(&ts, NULL);
      actionMoveDown();
    } else {
      ts.tv_sec = 0;
      ts.tv_nsec = 5000000L;
      nanosleep(&ts, NULL);
    }
  }
}