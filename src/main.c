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
#define DeltaTime 0.25

typedef struct SnakePart {
  int x, y;
  struct SnakePart *next;
} SnakePart;

typedef struct {
  SnakePart *head;
  SnakePart *tail;
} Snake;

typedef enum { CellFood, CellSnake, CellNone } CellType;
typedef enum { Up, Down, Right, Left } Dir;

typedef struct {
  float frame_time;
  Dir dir;
  CellType grid[GridSize][GridSize];
  Snake snake;
} GameState;

SnakePart *NewSnakePart(const int x, const int y, SnakePart *const next) {
  SnakePart *const new_part = malloc(sizeof(SnakePart));
  new_part->x = x;
  new_part->y = y;
  new_part->next = next;
  return new_part;
}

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

void UpdateState(GameState *const game_state) {

  // get current keyboard input

  // compare it to the last input

  // set it to current input if not conflicting

  game_state->frame_time += GetFrameTime();
  if (game_state->frame_time < DeltaTime) {
    return;
  }

  printf("Updating:\n");

  // when makeing a snake part don't forget to free
  // check if null when returning a malloc
  // set up the snake struct

  game_state->frame_time = 0;
}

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

  GameState game_state = {0, Right};
  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      game_state.grid[i][j] = CellNone;
    }
  }

  // head
  game_state.grid[InitCellX][InitCellY] = CellSnake;
  SnakePart *head_part = NewSnakePart(InitCellX, InitCellY, NULL);
  if (!head_part) {
    printf("couldnt malloc snake");
    return 1;
  }

  // tail
  game_state.grid[InitCellX - 1][InitCellY] = CellSnake;
  SnakePart *tail_part = NewSnakePart(InitCellX - 1, InitCellY, head_part);
  if (!tail_part) {
    printf("couldnt malloc snake");
    return 1;
  }

  game_state.snake = (Snake){head_part, tail_part};
  MakeFood(game_state.grid);

  while (!WindowShouldClose()) {
    UpdateState(&game_state);
    BeginDrawing();
    DrawState(game_state.grid);
    EndDrawing();
  }

  SnakePart *curr = game_state.snake.tail;
  while (curr) {
    SnakePart *next = curr->next;
    free(curr);
    curr = next;
  }

  CloseWindow();
  return 0;
}
