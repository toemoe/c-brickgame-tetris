#include "figure.h"

#include "../backend/backend.h"

Figure figures[7] = {
    {1, 4, {{0, 0}, {1, 0}, {2, 0}, {3, 0}}},  // I
    {2, 3, {{0, 0}, {1, 0}, {1, 1}, {2, 1}}},  // Z
    {2, 3, {{1, 0}, {0, 1}, {1, 1}, {2, 1}}},  // S
    {2, 3, {{0, 0}, {0, 1}, {1, 1}, {2, 1}}},  // L
    {2, 3, {{2, 0}, {0, 1}, {1, 1}, {2, 1}}},  // J
    {2, 3, {{0, 0}, {1, 0}, {2, 0}, {1, 1}}},  // T
    {2, 2, {{0, 0}, {1, 0}, {0, 1}, {1, 1}}}   // O
};

extern Figure currentFigure;

Figure getRandomFigure() {
  int index = rand() % 7;
  return figures[index];
}

bool moveFigureToStart(Figure *figure) {
  int startX = (FIELD_WIDTH / 2) - 2;
  int startY = 0;

  for (int i = 0; i < 4; i++) {
    int x = figure->blocks[i].x + startX;
    int y = figure->blocks[i].y + startY;
    if (gameField[y][x] != 0) {
      return false;
    }
  }
  for (int i = 0; i < 4; i++) {
    figure->blocks[i].x += startX;
    figure->blocks[i].y += startY;
  }
  return true;
}

bool canRotate(Figure figure) {
  Figure temp = figure;

  int centerX = 0, centerY = 0;
  for (int i = 0; i < 4; i++) {
    centerX += temp.blocks[i].x;
    centerY += temp.blocks[i].y;
  }
  centerX /= 4;
  centerY /= 4;

  for (int i = 0; i < 4; i++) {
    int x = temp.blocks[i].x;
    int y = temp.blocks[i].y;
    int newX = centerX + (y - centerY);
    int newY = centerY - (x - centerX);
    if (newX <= 0 || newX >= FIELD_WIDTH || newY < 0 || newY >= FIELD_HEIGHT) {
      return false;
    }
    if (gameField[newY][newX] != 0) {
      return false;
    }
  }

  return true;
}

void rotateFigure(Figure *figure) {
  int centerX = 0, centerY = 0;
  for (int i = 0; i < 4; i++) {
    centerX += figure->blocks[i].x;
    centerY += figure->blocks[i].y;
  }
  centerX /= 4;
  centerY /= 4;
  for (int i = 0; i < 4; i++) {
    int x = figure->blocks[i].x;
    int y = figure->blocks[i].y;
    figure->blocks[i].x = centerX + (y - centerY);
    figure->blocks[i].y = centerY - (x - centerX);
  }
}

void dropFigureToBottom(Figure *figure) {
  while (canMoveDown(*figure)) {
    moveFigureDown(figure);
  }
}

bool canMoveDown(Figure figure) {
  for (int i = 0; i < 4; i++) {
    int x = figure.blocks[i].x;
    int y = figure.blocks[i].y;
    if (y + 1 >= FIELD_HEIGHT - 1 || gameField[y + 1][x] != 0) {
      return false;
    }
  }
  return true;
}

void moveFigureDown(Figure *figure) {
  for (int i = 0; i < 4; i++) {
    figure->blocks[i].y += 1;
  }
}

bool canMoveRight(Figure figure) {
  for (int i = 0; i < 4; i++) {
    int x = figure.blocks[i].x;
    int y = figure.blocks[i].y;
    if (x + 1 >= FIELD_WIDTH - 1 || gameField[y][x + 1] != 0) {
      return false;
    }
  }
  return true;
}

void moveFigureRight(Figure *figure) {
  for (int i = 0; i < 4; i++) {
    figure->blocks[i].x += 1;
  }
}

bool canMoveLeft(Figure figure) {
  for (int i = 0; i < 4; i++) {
    int x = figure.blocks[i].x;
    int y = figure.blocks[i].y;
    if (x - 1 < 1 || gameField[y][x - 1] != 0) {
      return false;
    }
  }
  return true;
}

void moveFigureLeft(Figure *figure) {
  for (int i = 0; i < 4; i++) {
    figure->blocks[i].x -= 1;
  }
}