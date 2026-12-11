#ifndef DRAW_HH
#define DRAW_HH 1

#include <esat/draw.h>

#include "types.hh"
#include "index_sprite.hh"
#include "global.hh"

#include "..\main\render.hh"

void DrawPixel(Vector2_t position, unsigned char color_index);
void DrawRectangle(Rect_t r, unsigned char color_index);

void DrawLine(Vector2_t p1, Vector2_t p2, unsigned char color_index);
void DrawCircle(Vector2_t center, int radius, unsigned char color_index);
void DrawTiltedRect(Vector2_t p1, Vector2_t p2, Vector2_t p3, Vector2_t p4, unsigned char color_index, unsigned char fill_index);
void DrawTangents(Vector2_t center1, float radius1, Vector2_t center2, float radius2, unsigned char color_index, unsigned char fill_index);
void DrawFill(Rect_t region, unsigned char limit_index, unsigned char color_index);

void Draw(ISprite_t spr, Vector2_t pos);

void TintColor(unsigned char c1, unsigned char c2);

#endif // DRAW_HH