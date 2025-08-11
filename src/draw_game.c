#include "new_game.h"
#include "raylib.h"
#include <stdio.h>

void DrawState(const GameState *const game_state) {
  ClearBackground(WHITE);
  for (int i = 0; i < GridSize; i++) {
    for (int j = 0; j < GridSize; j++) {
      Color color;
      switch (game_state->grid[i][j]) {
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

  if (game_state->is_paused) {
    DrawText("Game Paused", ScreenSize / 2, ScreenSize / 2, 50, DARKGRAY);
  }

  DrawFPS((ScreenSize - BarSize) * 2 / 3, CellSize * GridSize);
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "High Score: %d", game_state->high_score);
  DrawText(buffer, (ScreenSize - BarSize) / 3, CellSize * GridSize, 20,
           DARKGRAY);
  snprintf(buffer, sizeof(buffer), "Score: %d", game_state->score);
  DrawText(buffer, 5, CellSize * GridSize, 20,
           DARKGRAY); // ex or pro // magic nums
}
