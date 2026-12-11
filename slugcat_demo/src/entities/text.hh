#ifndef TEXT_HH
#define TEXT_HH 1

#include "../core/global.hh"
#include "../core/draw.hh"
#include "../core/math.hh"

#include "../tools/asset_loader.hh"

unsigned char TranslateCharToIndex(char c);

void Write(char c, Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY]);
void Write(const char *text, Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY]);
void Write(int value, Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY], bool grow_left = false);

void Clear(unsigned char grid[kGridSizeX*kGridSizeY]);
void Erase(int length,Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY]);
void EraseBottom(unsigned char grid[kGridSizeX*kGridSizeY]);
void EraseContent(unsigned char grid[kGridSizeX*kGridSizeY]);

void Draw(int value, Vector2_t position, Font_t font, bool grow_left = false);
void Draw(const char *text, Vector2_t position, Font_t font);
void Draw(Vector2_t v, Vector2_t position, Font_t font);
void DrawHeader(unsigned char text[kGridSizeX*kGridSizeY]);
void Draw(unsigned char text[kGridSizeX*kGridSizeY]);

bool HasText(Vector2_t cell);

#endif // TEXT_HH