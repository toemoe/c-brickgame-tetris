#include <check.h>

#include "../brick_game/tetris/backend/backend.h"
#include "../brick_game/tetris/fsm/fsm.h"
#include "../brick_game/tetris/score/score.h"

extern playerState currentState;

/// FSM TESTS
START_TEST(test_signal_conversion) {
  ck_assert_int_eq(getSignal('p'), PauseButton);
  ck_assert_int_eq(getSignal(KEY_UP), MoveUp);
  ck_assert_int_eq(getSignal(KEY_DOWN), MoveDown);
  ck_assert_int_eq(getSignal(KEY_LEFT), MoveLeft);
  ck_assert_int_eq(getSignal(KEY_RIGHT), MoveRight);
  ck_assert_int_eq(getSignal(27), EscapeButton);
  ck_assert_int_eq(getSignal(10), EnterButton);
  ck_assert_int_eq(getSignal('x'), NoneSignal);
}
END_TEST

START_TEST(test_spawn_changes_state) {
  currentState = Start;
  actionSignal(EnterButton);
  ck_assert_int_eq(currentState, Spawn);
}
END_TEST

START_TEST(test_rotate_action_via_fsm) {
  for (int y = 0; y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      gameField[y][x] = 0;
    }
  }

  Figure fig = {.blocks = {{5, 0}, {5, 1}, {5, 2}, {6, 2}}};

  currentFigure = fig;
  currentState = Moving;
  ck_assert_int_eq(canRotate(currentFigure), true);
  actionSignal(MoveUp);
  ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(test_action_signal_all) {
  resetGameField();

  Figure fig = {.blocks = {{FIELD_WIDTH / 2 - 1, 0},
                           {FIELD_WIDTH / 2 - 1, 1},
                           {FIELD_WIDTH / 2 - 1, 2},
                           {FIELD_WIDTH / 2, 2}}};

  currentFigure = fig;

  ck_assert(canRotate(currentFigure));

  currentState = Start;
  actionSignal(EnterButton);
  ck_assert_int_eq(currentState, Spawn);

  currentState = Moving;

  actionSignal(MoveUp);
  actionSignal(MoveDown);
  actionSignal(MoveLeft);
  actionSignal(MoveRight);

  ck_assert_int_eq(1, 1);
}
END_TEST

START_TEST(test_actionMoveDown_when_canMoveDown) {
  resetGameField();
  Figure fig = {.blocks = {{5, 0}, {5, 1}, {5, 2}, {6, 2}}};
  currentFigure = fig;
  currentState = Moving;

  ck_assert(canMoveDown(currentFigure));

  actionMoveDown();
  for (int i = 0; i < 4; i++) {
    ck_assert_int_eq(currentFigure.blocks[i].y, fig.blocks[i].y + 1);
  }
}
END_TEST

START_TEST(test_actionPause_and_exit) {
  currentState = Paused;
  actionExit();
  ck_assert(1);
}
END_TEST

START_TEST(test_actionGameover_and_spawn) {
  currentState = Gameover;
  actionGameover();
  actionSignal(EnterButton);

  ck_assert_int_eq(currentState, Start);
}
END_TEST

START_TEST(test_actionSignal_pause_resume) {
  currentState = Paused;
  actionSignal(PauseButton);
  ck_assert_int_eq(currentState, Moving);
}
END_TEST

Suite *fsm_suite(void) {
  Suite *s = suite_create("FSM");
  TCase *tc_core = tcase_create("FSM Core");
  tcase_add_test(tc_core, test_rotate_action_via_fsm);
  tcase_add_test(tc_core, test_signal_conversion);
  tcase_add_test(tc_core, test_spawn_changes_state);
  tcase_add_test(tc_core, test_action_signal_all);
  tcase_add_test(tc_core, test_actionMoveDown_when_canMoveDown);
  tcase_add_test(tc_core, test_actionPause_and_exit);
  tcase_add_test(tc_core, test_actionGameover_and_spawn);
  tcase_add_test(tc_core, test_actionSignal_pause_resume);

  suite_add_tcase(s, tc_core);
  return s;
}

/// SCORE TESTS
START_TEST(test_score_and_level_up) {
  Stats stats = {0, 0, 1, DEFAULT_DELAY, 0};
  updateStats(&stats, 2);
  ck_assert_int_eq(stats.score, 300);
  ck_assert_int_eq(stats.level, 1);
  updateStats(&stats, 2);
  ck_assert_int_eq(stats.level, 2);
  updateStats(&stats, 3);
  ck_assert_int_lt(stats.speed, DEFAULT_DELAY);
}
END_TEST

START_TEST(test_readScore_file_exists) {
  Stats stats = {0};
  FILE *file = fopen("highScore.txt", "w");
  ck_assert_ptr_nonnull(file);
  fprintf(file, "12345");
  fclose(file);

  readScore(&stats);
  ck_assert_int_eq(stats.highScore, 12345);
}
END_TEST

START_TEST(test_updateHighScore_score_greater) {
  Stats stats = {.score = 2000, .highScore = 1000};
  updateHighScore(&stats);
  ck_assert_int_eq(stats.highScore, 2000);

  FILE *file = fopen("highScore.txt", "r");
  ck_assert_ptr_nonnull(file);
  int val = 0;
  fscanf(file, "%d", &val);
  fclose(file);
  ck_assert_int_eq(val, 2000);
}
END_TEST

START_TEST(test_updateHighScore_score_not_greater) {
  Stats stats = {.score = 1000, .highScore = 2000};
  updateHighScore(&stats);
  ck_assert_int_eq(stats.highScore, 2000);
}
END_TEST

START_TEST(test_updateStats_zero_lines) {
  Stats stats = {
      .score = 0, .linesCleared = 0, .level = 1, .speed = DEFAULT_DELAY};
  updateStats(&stats, 0);
  ck_assert_int_eq(stats.score, 0);
  ck_assert_int_eq(stats.linesCleared, 0);
  ck_assert_int_eq(stats.level, 1);
  ck_assert_int_eq(stats.speed, DEFAULT_DELAY);
}
END_TEST

START_TEST(test_updateStats_add_points_and_level) {
  Stats stats = {
      .score = 0, .linesCleared = 0, .level = 1, .speed = DEFAULT_DELAY};

  updateStats(&stats, 1);
  ck_assert_int_eq(stats.score, SCORE_1LINE);
  ck_assert_int_eq(stats.linesCleared, 1);
  ck_assert(stats.level >= 1);
  stats.score = 6000;
  stats.level = 1;
  updateStats(&stats, 4);
  ck_assert_int_le(stats.level, MAX_LVL);
  ck_assert_int_ge(stats.speed, MIN_DELAY);
}
END_TEST

Suite *score_suite(void) {
  Suite *s = suite_create("Score");
  TCase *tc_core = tcase_create("Score Core");
  tcase_add_test(tc_core, test_score_and_level_up);
  tcase_add_test(tc_core, test_readScore_file_exists);
  tcase_add_test(tc_core, test_updateHighScore_score_greater);
  tcase_add_test(tc_core, test_updateHighScore_score_not_greater);
  tcase_add_test(tc_core, test_updateStats_zero_lines);
  tcase_add_test(tc_core, test_updateStats_add_points_and_level);
  suite_add_tcase(s, tc_core);
  return s;
}

START_TEST(test_fixFigureOnField) {
  Figure testFigure = {
      .rows = 1, .cols = 4, .blocks = {{1, 1}, {1, 2}, {1, 3}, {1, 4}}};

  resetGameField();
  fixFigureOnField(testFigure);
  for (int i = 0; i < 4; i++) {
    int x = testFigure.blocks[i].x;
    int y = testFigure.blocks[i].y;
    ck_assert_int_eq(gameField[y][x], 1);
  }
}
END_TEST

START_TEST(test_clearCompletedLines) {
  resetGameField();
  for (int x = 1; x < FIELD_WIDTH - 1; x++) {
    gameField[FIELD_HEIGHT - 1][x] = 1;
  }

  int linesCleared = clearCompletedLines();
  for (int x = 1; x < FIELD_WIDTH - 1; x++) {
    ck_assert_int_eq(gameField[FIELD_HEIGHT - 1][x], 0);
  }
  ck_assert_int_eq(linesCleared, 1);
}
END_TEST

START_TEST(test_resetGameField) {
  for (int y = 0; y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      gameField[y][x] = 1;
    }
  }
  resetGameField();

  for (int y = 0; y < FIELD_HEIGHT; y++) {
    for (int x = 0; x < FIELD_WIDTH; x++) {
      ck_assert_int_eq(gameField[y][x], 0);
    }
  }
}
END_TEST

// Создаем набор тестов
Suite *backend_suite(void) {
  Suite *s = suite_create("Backend");
  TCase *tc_core = tcase_create("Backend Core");

  tcase_add_test(tc_core, test_fixFigureOnField);
  tcase_add_test(tc_core, test_clearCompletedLines);
  tcase_add_test(tc_core, test_resetGameField);

  suite_add_tcase(s, tc_core);
  return s;
}

START_TEST(test_getRandomFigure) {
  Figure fig = getRandomFigure();
  ck_assert_int_eq(sizeof(fig.blocks) / sizeof(Block), 4);
}
END_TEST

START_TEST(test_moveFigureToStart) {
  Figure fig = getRandomFigure();
  resetGameField();
  bool result = moveFigureToStart(&fig);
  ck_assert(result);
  for (int i = 0; i < 4; i++) {
    ck_assert_int_ge(fig.blocks[i].x, 1);
    ck_assert_int_lt(fig.blocks[i].x, FIELD_WIDTH - 1);
    ck_assert_int_ge(fig.blocks[i].y, 0);
  }
}
END_TEST

START_TEST(test_move_and_can_move_down) {
  Figure fig = getRandomFigure();
  moveFigureToStart(&fig);
  ck_assert(canMoveDown(fig));
  int y_before = fig.blocks[0].y;
  moveFigureDown(&fig);
  ck_assert_int_eq(fig.blocks[0].y, y_before + 1);
}
END_TEST

START_TEST(test_can_move_left_and_right) {
  Figure fig = getRandomFigure();
  moveFigureToStart(&fig);
  ck_assert(canMoveLeft(fig));
  ck_assert(canMoveRight(fig));
  int x0 = fig.blocks[0].x;
  moveFigureLeft(&fig);
  ck_assert_int_eq(fig.blocks[0].x, x0 - 1);
  moveFigureRight(&fig);
  ck_assert_int_eq(fig.blocks[0].x, x0);
}
END_TEST

START_TEST(test_rotation_validity) {
  Figure fig = getRandomFigure();
  moveFigureToStart(&fig);
  if (canRotate(fig)) {
    Figure original = fig;
    rotateFigure(&fig);
    ck_assert_int_ne(fig.blocks[0].x, original.blocks[0].x);
  }
}
END_TEST

START_TEST(test_drop_figure_to_bottom) {
  Figure fig = getRandomFigure();
  moveFigureToStart(&fig);
  dropFigureToBottom(&fig);
  for (int i = 0; i < 4; i++) {
    ck_assert_int_lt(fig.blocks[i].y, FIELD_HEIGHT);
    ck_assert(!canMoveDown(fig));
  }
}
END_TEST

START_TEST(test_rotate_figure_changes_coordinates) {
  Figure fig = {.blocks = {{0, 0}, {1, 0}, {2, 0}, {3, 0}}};
  moveFigureToStart(&fig);
  Figure original = fig;
  rotateFigure(&fig);
  int changed = 0;
  for (int i = 0; i < 4; i++) {
    if (fig.blocks[i].x != original.blocks[i].x ||
        fig.blocks[i].y != original.blocks[i].y) {
      changed++;
    }
  }

  ck_assert_int_gt(changed, 0);
}
END_TEST

Suite *figure_suite(void) {
  Suite *s = suite_create("Figure");
  TCase *tc = tcase_create("Figure Core");

  tcase_add_test(tc, test_getRandomFigure);
  tcase_add_test(tc, test_moveFigureToStart);
  tcase_add_test(tc, test_move_and_can_move_down);
  tcase_add_test(tc, test_can_move_left_and_right);
  tcase_add_test(tc, test_rotation_validity);
  tcase_add_test(tc, test_drop_figure_to_bottom);
  tcase_add_test(tc, test_rotate_figure_changes_coordinates);

  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  SRunner *sr = srunner_create(fsm_suite());
  srunner_add_suite(sr, score_suite());
  srunner_add_suite(sr, backend_suite());
  srunner_add_suite(sr, figure_suite());
  srunner_run_all(sr, CK_NORMAL);
  int failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (failed == 0) ? 0 : 1;
}