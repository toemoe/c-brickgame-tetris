#include "fsm.h"

playerState currentState = Start;
Figure currentFigure;
Figure nextFigure;

void actionSignal(signalType signal) {
  switch (currentState) {
    case Start:
      if (signal == EnterButton) {
        currentState = Spawn;
        actionSpawn();
      }
      break;
    case Paused:
      if (signal == PauseButton) {
        currentState = Moving;
      }
      break;
    case Spawn:
      currentState = Moving;
      break;
    case Moving:
      if (signal == MoveUp)
        actionMoveUp();
      else if (signal == MoveDown) {
        dropFigureToBottom(&currentFigure);
        drawFigure(currentFigure);
        refresh();
        currentState = Collide;
        actionCollide();
      } else if (signal == MoveRight)
        actionMoveRight();
      else if (signal == MoveLeft)
        actionMoveLeft();
      else if (signal == PauseButton) {
        currentState = Paused;
        actionPause();
      }
      break;
    case Collide:
      if (signal == MoveDown) {
        currentState = Gameover;
        actionGameover();
      }
      break;
    case Gameover:
      if (signal == EnterButton) {
        resetGameField();
        currentState = Start;
        clear();
        screenStart();
        refresh();
      } else {
        actionGameover();
      }
      break;
    case ExitState:
      actionExit();
      break;
  }
}

void actionSpawn() {
  stats.score = 0;
  stats.linesCleared = 0;
  stats.level = 1;
  stats.speed = DEFAULT_DELAY;
  Figure newFigure = getRandomFigure();
  currentFigure = newFigure;
  if (!moveFigureToStart(&currentFigure)) {
    currentState = Gameover;
    actionGameover();
    return;
  }

  nextFigure = getRandomFigure();
  drawFigure(currentFigure);
  refresh();
}

void actionMoveUp() {
  if (canRotate(currentFigure)) {
    rotateFigure(&currentFigure);
    drawFigure(currentFigure);
    refresh();
  }
}

void actionMoveDown() {
  if (canMoveDown(currentFigure)) {
    moveFigureDown(&currentFigure);
    drawFigure(currentFigure);
    refresh();
  } else {
    currentState = Collide;
    actionCollide();
  }
}

void actionMoveRight() {
  if (canMoveRight(currentFigure)) {
    moveFigureRight(&currentFigure);
    drawFigure(currentFigure);
    refresh();
  }
}

void actionMoveLeft() {
  if (canMoveLeft(currentFigure)) {
    moveFigureLeft(&currentFigure);
    drawFigure(currentFigure);
    refresh();
  }
}

void actionCollide() {
  fixFigureOnField(currentFigure);
  int lines = clearCompletedLines();
  updateStats(&stats, lines);
  drawField();
  currentFigure = nextFigure;
  if (!moveFigureToStart(&currentFigure)) {
    currentState = Gameover;
    actionGameover();
    return;
  }
  nextFigure = getRandomFigure();
  drawFigure(currentFigure);
  drawNextFigure(nextFigure);
  refresh();
  currentState = Moving;
}

void actionExit() { endwin(); }

void actionGameover() {
  updateHighScore(&stats);
  clear();
  printGameOver();
  refresh();
}
