# BrickGame v1.0 aka Tetris

BrickGame v1.0 is a console-based version of the classic Tetris game, developed in C using the ncurses library. It offers traditional Tetris gameplay along with additional features such as scoring, level progression, and high score tracking.

## Features

* Classic Tetris gameplay including:
  * Rotation of tetrominoes
  * Horizontal movement of tetrominoes
  * Accelerated falling of tetrominoes by holding the down arrow key
  * Preview of the next tetromino
  * Line clearing
  * Game over when a tetromino reaches the top of the game field
* Support for all physical console buttons:
  * Start game: Enter
  * Pause: P
  * End game: Esc
  * Left arrow: Move tetromino left
  * Right arrow: Move tetromino right
  * Down arrow: Accelerate tetromino falling
  * Up arrow: Rotate tetromino
* Matrix-based game field sized to the console dimensions (10x20 pixels)
* Proper stopping of tetrominoes upon reaching the bottom or colliding with another tetromino
* Unit tests for the game logic library with at least 90% code coverage

## Additional Mechanics

### Score Calculation

* 1 line cleared: 100 points
* 2 lines cleared: 300 points
* 3 lines cleared: 700 points
* 4 lines cleared: 1500 points

### High Score Tracking

* Display of the player's current score and highest score achieved
* Highest score is stored in a file or embedded database and persists between game sessions

### Level Progression

* Level progression every 600 points
* Increasing levels raise the speed of tetromino falling
