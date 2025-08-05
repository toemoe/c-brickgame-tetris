#include "score.h"

void readScore(Stats *stats) {
  FILE *file = fopen("highScore.txt", "r");
  if (file) {
    fscanf(file, "%d", &stats->highScore);
    fclose(file);
  } else {
    stats->highScore = 0;
  }
}

void updateHighScore(Stats *stats) {
  if (stats->score > stats->highScore) {
    stats->highScore = stats->score;
    FILE *file = fopen("highScore.txt", "w");
    if (file) {
      fprintf(file, "%d", stats->highScore);
      fclose(file);
    }
  }
}

void updateStats(Stats *stats, int lineCleared) {
  if (lineCleared == 0) {
    return;
  }
  switch (lineCleared) {
    case 1:
      stats->score += SCORE_1LINE;
      break;
    case 2:
      stats->score += SCORE_2LINES;
      break;
    case 3:
      stats->score += SCORE_3LINES;
      break;
    case 4:
      stats->score += SCORE_4LINES;
      break;
  }

  stats->linesCleared += lineCleared;

  int lvl = stats->score / LVL_STEP + 1;
  if (lvl > MAX_LVL) {
    lvl = MAX_LVL;
  }

  if (lvl != stats->level) {
    stats->level = lvl;
    int delay = DEFAULT_DELAY - (lvl - 1) * DECREASE_DELAY;
    if (delay < MIN_DELAY) {
      delay = MIN_DELAY;
    }
    stats->speed = delay;
  }
}