#include "game.h"
#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
  srand(time(NULL));
  StartGame();
  return 0;
}
