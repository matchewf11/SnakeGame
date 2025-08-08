#ifndef GAME_H
#define GAME_H

#define ScreenSize 855
#define BarSize 30
#define GridSize 15
#define CellSize ((ScreenSize - BarSize) / GridSize)
#define InitCellX (GridSize / 3)
#define InitCellY (GridSize / 2)
#define TargetFPS 20
#define DeltaTime 0.1f

void StartGame();

#endif
