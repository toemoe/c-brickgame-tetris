// backend.h
#ifndef BACKEND_H
#define BACKEND_H

#include "../figure/figure.h"
#include "../score/score.h"

extern int gameField[FIELD_HEIGHT][FIELD_WIDTH];
extern Stats stats;

void fixFigureOnField(Figure figure);
int clearCompletedLines();
void resetGameField();

#endif
