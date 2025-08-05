#ifndef FRONTEND_H
#define FRONTEND_H

#include <ncurses.h>
#include <time.h>

#include "../../../brick_game/tetris/backend/backend.h"
#include "../../../brick_game/tetris/fsm/types.h"

signalType getSignal(int userInput);
void screenStart();
void printGameOver();
void actionPause();
void drawNextFigure(Figure figure);
void drawFigure(Figure figure);
void drawField();

#endif