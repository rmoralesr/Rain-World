#ifndef GLOBAL_HH
#define GLOBAL_HH 1

#include <stdio.h>
#include <esat/sprite.h>

#include "types.hh"
#include "math.hh"

const int kPixelScale = 3;
const int kTargetFps = 60;

const int kCellSize = 8;

const int kGridSizeX = 30, kGridSizeY = 32;
const Vector2_t kGridSize = {kGridSizeX, kGridSizeY};

const int kWindowSizeX = kCellSize*kGridSizeX, kWindowSizeY = kCellSize*kGridSizeY;
const Vector2_t kWindowSize = {kWindowSizeX, kWindowSizeY};

const int kColorPaletteSize = 5;
extern Color_t g_color_palette[kColorPaletteSize+1];

extern Vector2_t RealWindowSize;
extern esat::SpriteTransform WindowST;

const int kFloorY = 200;

struct Game_t{
    unsigned char text[kGridSizeX*kGridSizeY];
    bool paused = false;

    Slugcat_t slugcat;
};

extern Game_t g_game; 
extern long long int g_tick;
extern unsigned char g_menu_option_index;

Vector2_t CellFromPosition(Vector2_t pos);
Vector2_t PositionFromCell(Vector2_t cell);
int GridIndexFromCell(Vector2_t cell);
int GridIndexFromPosition(Vector2_t pos);
Vector2_t CellCenter(Vector2_t cell);

bool IsPositionAlignedInGrid(Vector2_t pos);
bool IsCellInGrid(Vector2_t cell);

bool IsWithinScreen(Vector2_t v);


#endif // GLOBAL_HH