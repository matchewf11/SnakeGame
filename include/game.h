#ifndef GAME_H
#define GAME_H

#define GridSize 15
#define ScreenSize 800
#define TargetFPS 20
#define InitCellX (GridSize / 3)
#define InitCellY (GridSize / 2)
#define CellSize (ScreenSize / GridSize)
#define DeltaTime 0.1f

void StartGame();

#endif
