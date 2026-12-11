#include "global.hh"

Game_t g_game;

Vector2_t RealWindowSize;
esat::SpriteTransform WindowST;

long long int g_tick;
unsigned char g_menu_option_index;

Color_t g_color_palette[kColorPaletteSize+1] = {
    {100,100,100,255},
    {255,255,255,255},
    {0,0,0,255},
    {255,0,0,255},
    {0,255,0,255},
    {0,0,255,255}
};

Vector2_t CellFromPosition(Vector2_t pos){
    int x = pos.x/kCellSize;
    if (pos.x < 0) x -= 1;
    int y = pos.y/kCellSize;
    if (pos.y < 0) y -= 1;
    return {x,y};
}
Vector2_t PositionFromCell(Vector2_t cell){
    return {cell.x*kCellSize, cell.y*kCellSize};
}
int GridIndexFromCell(Vector2_t cell){
    if (IsCellInGrid(cell)) return cell.y*kGridSizeX + cell.x;
    else return -1;
}
int GridIndexFromPosition(Vector2_t pos){
    return GridIndexFromCell(CellFromPosition(pos));
}
Vector2_t CellCenter(Vector2_t cell){
    return Sum( PositionFromCell(cell), Div({kCellSize,kCellSize},2) );
}

bool IsPositionAlignedInGrid(Vector2_t pos){
    return pos.x % kCellSize == 0 && pos.y % kCellSize == 0;
}
bool IsCellInGrid(Vector2_t cell){
    return cell.x >= 0 && cell.x < kGridSizeX && cell.y >= 0 && cell.y < kGridSizeY;
}

bool IsWithinScreen(Vector2_t v){
    return v.x >= 0 && v.x < kWindowSizeX && v.y >= 0 && v.y < kWindowSizeY;
}