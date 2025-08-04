#include "raylib.h"

#define ScreenSize 800

typedef struct SnakePart {
  int x, y;
  struct SnakePart *next;
} SnakePart;

typedef struct {
  SnakePart *head;
  SnakePart *tail;
} Snake;

typedef struct {
  Snake snake;
} GameState;

int main(void) {

  InitWindow(ScreenSize, ScreenSize, "Snake Game");

  while (!WindowShouldClose()) {

    // Update

    // Drawing
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText("Hello, Raylib!", 350, 200, 20, DARKGRAY);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
