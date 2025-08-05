#ifndef SNAKE_H
#define SNAKE_H

typedef struct SnakePart {
  int x, y;
  struct SnakePart *next;
} SnakePart;

typedef struct {
  SnakePart *head;
  SnakePart *tail;
} Snake;

SnakePart *NewSnakePart(const int x, const int y, SnakePart *const next);

#endif
