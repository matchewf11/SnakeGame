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
#define DeltaTime 0.1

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
  bool game_active;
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
  const Dir curr_dir = game_state->dir;
  Dir next_dir = curr_dir;
  switch (GetKeyPressed()) {
  case KEY_W:
    next_dir = Up;
    break;
  case KEY_A:
    next_dir = Left;
    break;
  case KEY_S:
    next_dir = Down;
    break;
  case KEY_D:
    next_dir = Right;
    break;
  }
  const bool oppositeDir = (curr_dir == Up && next_dir == Down) ||
                           (curr_dir == Down && next_dir == Up) ||
                           (curr_dir == Left && next_dir == Right) ||
                           (curr_dir == Right && next_dir == Left);
  if (!oppositeDir) {
    game_state->dir = next_dir;
  }

  game_state->frame_time += GetFrameTime();
  if (game_state->frame_time < DeltaTime) {
    return;
  }

  // get new head
  SnakePart *new_head;
  const int x = game_state->snake.head->x;
  const int y = game_state->snake.head->y;
  switch (game_state->dir) {
  case Up:
    new_head = NewSnakePart(x, y - 1, NULL);
    break;
  case Left:
    new_head = NewSnakePart(x - 1, y, NULL);
    break;
  case Down:
    new_head = NewSnakePart(x, y + 1, NULL);
    break;
  case Right:
    new_head = NewSnakePart(x + 1, y, NULL);
    break;
  }
  if (!new_head) {
    printf("Couldnt malloc\n");
    return;
  }

  const int nx = new_head->x;
  const int ny = new_head->y;

  // handle collision with wall
  if (nx < 0 || nx >= GridSize || ny < 0 || ny >= GridSize) {
    free(new_head);
    printf("You lost\n");
    game_state->game_active = false;
    return;
  }

  const bool move_over_food = game_state->grid[nx][ny] == CellFood;

  const bool is_tail =
      game_state->snake.tail->x == nx && game_state->snake.tail->y == ny;
  const bool hit_self =
      (game_state->grid[nx][ny] == CellSnake) && (!is_tail || move_over_food);
  if (hit_self) {
    free(new_head);
    printf("You lost\n");
    game_state->game_active = false;
    return;
  }

  // set new head
  game_state->grid[nx][ny] = CellSnake;
  game_state->snake.head->next = new_head;
  game_state->snake.head = new_head;

  // remove the tail
  if (!move_over_food) {
    game_state->grid[game_state->snake.tail->x][game_state->snake.tail->y] =
        CellNone;
    SnakePart *new_tail = game_state->snake.tail->next;
    free(game_state->snake.tail);
    game_state->snake.tail = new_tail;
  }

  if (move_over_food) {
    MakeFood(game_state->grid);
  }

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

  GameState game_state = {0, Right, true};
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

  while (!WindowShouldClose() && game_state.game_active) {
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
