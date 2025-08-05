#ifndef TYPES_H
#define TYPES_H

typedef enum {
  Start = 0,
  Spawn = 1,
  Moving = 2,
  Collide = 3,
  Gameover = 4,
  ExitState = 5,
  Paused = 6,
} playerState;

typedef enum {
  NoneSignal = 0,
  MoveUp = 1,
  MoveDown = 2,
  MoveRight = 3,
  MoveLeft = 4,
  EscapeButton = 5,
  EnterButton = 6,
  PauseButton = 7,
} signalType;

#endif