#include "new_game.h"
#include "snake.h"
#include "update_game.h"
#include <stdio.h>
#include <stdlib.h>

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

GameState *NewGameState() {
  GameState *game_state = malloc(sizeof(GameState));
  game_state->frame_time = 0;
  game_state->dir = Right;
  game_state->game_active = true;
  game_state->score = 0;
  game_state->is_paused = true;

  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      game_state->grid[i][j] = CellNone;
    }
  }

  game_state->grid[InitCellX][InitCellY] = CellSnake;
  SnakePart *head_part = NewSnakePart(InitCellX, InitCellY, NULL);
  if (!head_part) {
    printf("couldnt malloc snake\n");
    return NULL;
  }

  // tail
  game_state->grid[InitCellX - 1][InitCellY] = CellSnake;
  SnakePart *tail_part = NewSnakePart(InitCellX - 1, InitCellY, head_part);
  if (!tail_part) {
    printf("couldnt malloc snake\n");
    return NULL;
  }

  game_state->snake = (Snake){head_part, tail_part};
  MakeFood(game_state->grid);

  game_state->high_score = LoadHighScore();

  return game_state;
}

void FreeGameState(GameState *game_state) {
  SnakePart *curr = game_state->snake.tail;
  while (curr) {
    SnakePart *next = curr->next;
    free(curr);
    curr = next;
  }
  WriteHighScore(game_state->high_score);
  free(game_state);
}
