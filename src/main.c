#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TargetFPS 20
#define ScreenSize 800
#define GridSize 15
#define InitCellX (GridSize / 3)
#define InitCellY (GridSize / 2)
#define CellSize (ScreenSize / GridSize)

typedef struct SnakePart {
  const int x, y;
  const struct SnakePart *const next;
} SnakePart;

typedef struct {
  const SnakePart *head;
  const SnakePart *tail;
} Snake;

typedef enum { CellFood, CellSnake, CellNone } CellType;

typedef struct {
  CellType grid[GridSize][GridSize];
  const Snake snake;
} GameState;

void MakeFood(CellType grid[GridSize][GridSize]) {
  int count = 0;
  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      if (grid[i][j] == CellNone) {
        count++;
      }
    }
  }
  if (count == 0) {
    printf("You won!\n");
    return;
  }
  int rand_int = rand() % count;
  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      if (grid[i][j] == CellNone && rand_int == 0) {
        grid[i][j] = CellFood;
        return;
      } else if (grid[i][j] == CellNone) {
        rand_int--;
      }
    }
  }
}

void UpdateState() {}

void DrawState(const CellType grid[GridSize][GridSize]) {
  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      Color color;
      switch (grid[i][j]) {
      case CellFood:
        color = RED;
        break;
      case CellSnake:
        color = BLUE;
        break;
      case CellNone:
        color = LIME;
        break;
      }
      DrawRectangle(i * CellSize, j * CellSize, CellSize, CellSize, color);
    }
  }
}

int main(void) {
  srand(time(NULL));

  SetTargetFPS(TargetFPS);
  InitWindow(ScreenSize, ScreenSize, "Snake Game");

  GameState game_state;
  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      game_state.grid[i][j] = CellNone;
    }
  }

  game_state.grid[InitCellX][InitCellY] = CellSnake;
  game_state.grid[InitCellX - 1][InitCellY] = CellSnake;
  MakeFood(game_state.grid);

  // set up the snake struct

  while (!WindowShouldClose()) {
    UpdateState();
    BeginDrawing();
    DrawState(game_state.grid);
    EndDrawing();
  }
  CloseWindow();
  return 0;
}
