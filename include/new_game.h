#ifndef NEWGAME_H
#define NEWGAME_H

#include "snake.h"
#include <stdbool.h>

#define ScreenSize 855
#define BarSize 30
#define GridSize 15
#define CellSize ((ScreenSize - BarSize) / GridSize)
#define InitCellX (GridSize / 3)
#define InitCellY (GridSize / 2)
#define TargetFPS 20
#define DeltaTime 0.1f

typedef enum { CellFood, CellSnake, CellNone } CellType;
typedef enum { Up, Down, Right, Left } Dir;

typedef struct {
  float frame_time;
  Dir dir;
  bool game_active;
  int score;
  bool is_paused;
  CellType grid[GridSize][GridSize];
  Snake snake;
  int high_score;
} GameState;

GameState *NewGameState();
void FreeGameState(GameState *);

#endif
