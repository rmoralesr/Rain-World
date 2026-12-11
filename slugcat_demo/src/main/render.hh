#ifndef RENDER_HH
#define RENDER_HH 1

#include "../core/draw.hh"
#include "../core/global.hh"

#include "../tools/asset_loader.hh"
#include "../tools/input.hh"

#include "../entities/text.hh"
#include "../entities/slugcat.hh"

#include "../main/update.hh"

extern unsigned char g_screen[kWindowSizeX*kWindowSizeY];
extern esat::SpriteHandle g_screen_sprite;

void GameRender();

void RenderRectangle(Rect_t r, Color_t c);
void RenderScreen();
void RenderOverScreen();

void DrawDebug();

#endif // RENDER_HH