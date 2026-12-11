#ifndef INDEX_SPRITE_HH
#define INDEX_SPRITE_HH 1

#include <esat/sprite.h>

#include "types.hh"
#include "math.hh"
#include "global.hh"

ISprite_t ISpriteFromFile(const char *path, Rect_t region = {0});

ISprite_t HFlip(ISprite_t spr);
ISprite_t VFlip(ISprite_t spr);

Vector2_t SpritesheetCellSize(const char *path, Color_t margin_color = {70,70,70,255});
ISprite_t ISpriteFromSpritesheet(const char *path, Vector2_t cell, Vector2_t cell_size);

#endif // INDEX_SPRITE_HH