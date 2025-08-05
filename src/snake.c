#include "snake.h"
#include <stdlib.h>

SnakePart *NewSnakePart(const int x, const int y, SnakePart *const next) {
  SnakePart *const new_part = malloc(sizeof(SnakePart));
  new_part->x = x;
  new_part->y = y;
  new_part->next = next;
  return new_part;
}
