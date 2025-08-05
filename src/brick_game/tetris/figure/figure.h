#ifndef FIGURE_H
#define FIGURE_H

#include <stdbool.h>
#include <stdlib.h>

#define FIELD_WIDTH 12
#define FIELD_HEIGHT 22

typedef struct {
  int x;
  int y;
} Block;

typedef struct {
  int rows;
  int cols;
  Block blocks[4];
} Figure;

extern Figure figures[7];

Figure getRandomFigure();
bool moveFigureToStart(Figure *figure);

bool canRotate(Figure figure);
void rotateFigure(Figure *figure);

bool canMoveDown(Figure figure);
void moveFigureDown(Figure *figure);

bool canMoveLeft(Figure figure);
void moveFigureLeft(Figure *figure);

bool canMoveRight(Figure figure);
void moveFigureRight(Figure *figure);

void dropFigureToBottom(Figure *figure);

#endif
