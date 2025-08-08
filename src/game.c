#include "game.h"
#include "raylib.h"
#include "snake.h"
#include <stdio.h>
#include <stdlib.h>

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

int LoadHighScore(void) {
  FILE *file = fopen("hs.txt", "r");
  int high_score = 0;
  if (file) {
    fscanf(file, "%d", &high_score);
    fclose(file);
  }
  return high_score;
}

void WriteHighScore(const int high_score) {
  FILE *file = fopen("hs.txt", "w");
  if (!file) {
    printf("could not write to file\n");
    return;
  }
  fprintf(file, "%d", high_score);
  fclose(file);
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
  case KEY_P:
    game_state->is_paused = !game_state->is_paused;
    break;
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

  // break out of function if paused
  if (game_state->is_paused) {
    return;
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
    printf("You lost: score = %d\n", game_state->score);
    if (game_state->score > game_state->high_score) {
      game_state->high_score = game_state->score;
    }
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
    printf("You lost: score = %d\n", game_state->score);
    if (game_state->score > game_state->high_score) {
      game_state->high_score = game_state->score;
    }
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
    game_state->score++;
  }

  game_state->frame_time = 0;
}

void DrawState(const CellType grid[GridSize][GridSize], const int score,
               const int high_score, const bool is_paused) {
  ClearBackground(WHITE);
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

  if (is_paused) {
    DrawText("Game Paused", ScreenSize / 2, ScreenSize / 2, 50, DARKGRAY);
  }

  DrawFPS((ScreenSize - BarSize) * 2 / 3, CellSize * GridSize);
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "High Score: %d", high_score);
  DrawText(buffer, (ScreenSize - BarSize) / 3, CellSize * GridSize, 20,
           DARKGRAY);
  snprintf(buffer, sizeof(buffer), "Score: %d", score);
  DrawText(buffer, 5, CellSize * GridSize, 20,
           DARKGRAY); // ex or pro // magic nums
}

void StartGame() {
  SetTargetFPS(TargetFPS);
  InitWindow(ScreenSize - BarSize, ScreenSize, "Snake Game");

  GameState game_state = {0, Right, true, 0, false};
  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      game_state.grid[i][j] = CellNone;
    }
  }

  // head
  game_state.grid[InitCellX][InitCellY] = CellSnake;
  SnakePart *head_part = NewSnakePart(InitCellX, InitCellY, NULL);
  if (!head_part) {
    printf("couldnt malloc snake\n");
    return;
  }

  // tail
  game_state.grid[InitCellX - 1][InitCellY] = CellSnake;
  SnakePart *tail_part = NewSnakePart(InitCellX - 1, InitCellY, head_part);
  if (!tail_part) {
    printf("couldnt malloc snake\n");
    return;
  }

  game_state.snake = (Snake){head_part, tail_part};
  MakeFood(game_state.grid);

  game_state.high_score = LoadHighScore();

  while (!WindowShouldClose() && game_state.game_active) {
    UpdateState(&game_state);
    BeginDrawing();
    DrawState(game_state.grid, game_state.score, game_state.high_score,
              game_state.is_paused);
    EndDrawing();
  }

  SnakePart *curr = game_state.snake.tail;
  while (curr) {
    SnakePart *next = curr->next;
    free(curr);
    curr = next;
  }

  WriteHighScore(game_state.high_score);

  CloseWindow();
}

// add a music / sound effects
// customize things (in between games)
// new game and replay game
