#ifndef SCORE_H
#define SCORE_H

#include <stdio.h>

typedef struct {
  int score;
  int linesCleared;
  int level;
  int speed;
  int highScore;
} Stats;

#define SCORE_1LINE 100
#define SCORE_2LINES 300
#define SCORE_3LINES 700
#define SCORE_4LINES 1500

#define DEFAULT_DELAY 350
#define DECREASE_DELAY 15
#define MIN_DELAY 200

#define LVL_STEP 600
#define MAX_LVL 10

void readScore(Stats *stats);
void updateHighScore(Stats *stats);
void updateStats(Stats *stats, int lineCleared);

#endif
