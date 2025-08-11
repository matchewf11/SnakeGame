#ifndef UPDATEGAME_H
#define UPDATEGAME_H

#include "new_game.h"

void MakeFood(CellType grid[GridSize][GridSize]);
void UpdateState(GameState *const game_state);

#endif
