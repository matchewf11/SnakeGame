#include "draw_game.h"
#include "new_game.h"
#include "raylib.h"
#include "update_game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {

  srand(time(NULL));
  SetTargetFPS(TargetFPS);
  InitWindow(ScreenSize - BarSize, ScreenSize, "Snake Game");

  GameState *game_state = NewGameState();
  if (!game_state) {
    printf("Could not start game state.\n");
    return 1;
  }

  while (!WindowShouldClose() && game_state->game_active) {
    UpdateState(game_state);
    BeginDrawing();
    DrawState(game_state);
    EndDrawing();
  }

  FreeGameState(game_state);
  CloseWindow();

  return 0;
}
