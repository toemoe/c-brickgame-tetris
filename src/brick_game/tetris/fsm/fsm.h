#ifndef FSM_H
#define FSM_H

#include "../../../gui/cli/frontend/frontend.h"
#include "../backend/backend.h"
#include "types.h"

extern playerState currentState;
extern Figure currentFigure;
extern Figure nextFigure;

void actionSignal(signalType signal);
void actionSpawn();
void actionMoveUp();
void actionMoveDown();
void actionMoveRight();
void actionMoveLeft();
void actionCollide();
void actionPause();
void actionExit();
void actionGameover();

#endif