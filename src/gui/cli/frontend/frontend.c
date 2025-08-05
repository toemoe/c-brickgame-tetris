#include "frontend.h"

#include "../../../brick_game/tetris/backend/backend.h"

extern Stats stats;
extern Figure currentFigure;
extern Figure nextFigure;

signalType getSignal(int userInput) {
  switch (userInput) {
    case 'p':
      return PauseButton;
    case KEY_UP:
      return MoveUp;
    case KEY_DOWN:
      return MoveDown;
    case KEY_LEFT:
      return MoveLeft;
    case KEY_RIGHT:
      return MoveRight;
    case 27:
      return EscapeButton;
    case 10:
      return EnterButton;
    default:
      return NoneSignal;
  }
}

void screenStart() {
  mvprintw(9, 15, "Press Enter to start");
  refresh();
}

void printGame() {
  mvprintw(8, 20, "High Score: %d", stats.highScore);
  mvprintw(10, 20, "Score: %d", stats.score);
  mvprintw(12, 20, "Level: %d", stats.level);
  for (int i = 0; i < FIELD_HEIGHT; i++) {
    for (int j = 0; j < FIELD_WIDTH; j++) {
      if (i == 0 || i == FIELD_HEIGHT - 1) {
        mvprintw(i, j, "#");
      } else if (j == 0 || j == FIELD_WIDTH - 1) {
        mvprintw(i, j, "#");
      }
    }
  }
}

void drawNextFigure(Figure figure) {
  int offsetY = 4;
  int offsetX = FIELD_WIDTH + 8;

  mvprintw(offsetY - 1, offsetX, "Next Figure:");

  for (int i = 0; i < 4; i++) {
    int x = offsetX + figure.blocks[i].x;
    int y = offsetY + figure.blocks[i].y;
    mvprintw(y, x, "#");
  }
  refresh();
}

void printGameOver() {
  clear();
  mvprintw(9, 15, "GAME OVER");
  refresh();
}

void actionPause() {
  clear();
  mvprintw(9, 15, "PAUSE");
  refresh();

  struct timespec ts = {0, 100 * 1000000};
  int ch;
  while ((ch = getch()) != 'p') {
    nanosleep(&ts, NULL);
  }
  clear();
  printGame();
  drawField();
  drawFigure(currentFigure);
  refresh();
}

void drawFigure(Figure figure) {
  clear();
  printGame();
  drawField();
  for (int i = 0; i < 4; i++) {
    mvprintw(figure.blocks[i].y, figure.blocks[i].x, "#");
  }
  drawNextFigure(nextFigure);
  refresh();
}

void drawField() {
  for (int y = 0; y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      if (gameField[y][x] == 1) {
        mvprintw(y, x, "#");
      }
    }
  }
}
