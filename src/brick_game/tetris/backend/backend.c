#include "backend.h"

#include "../score/score.h"

int gameField[FIELD_HEIGHT][FIELD_WIDTH] = {0};
Stats stats = {0, 0, 1, DEFAULT_DELAY, 0};

void fixFigureOnField(Figure figure) {
  for (int i = 0; i < 4; i++) {
    int x = figure.blocks[i].x;
    int y = figure.blocks[i].y;
    gameField[y][x] = 1;
  }
}

int clearCompletedLines() {
  int linesCleared = 0;
  for (int y = FIELD_HEIGHT - 1; y >= 0; y--) {
    bool lineCompleted = true;
    for (int x = 1; x < FIELD_WIDTH - 1; x++) {
      if (gameField[y][x] == 0) {
        lineCompleted = false;
        break;
      }
    }

    if (lineCompleted) {
      for (int nY = y; nY > 0; nY--) {
        for (int x = 1; x < FIELD_WIDTH - 1; x++) {
          gameField[nY][x] = gameField[nY - 1][x];
        }
      }
      for (int x = 1; x < FIELD_WIDTH - 1; x++) {
        gameField[0][x] = 0;
      }
      y++;
      linesCleared++;
    }
  }
  return linesCleared;
}

void resetGameField() {
  for (int y = 0; y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      gameField[y][x] = 0;
    }
  }
}