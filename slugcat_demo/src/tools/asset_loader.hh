#ifndef ASSET_LOADER_HH
#define ASSET_LOADER_HH 1

#include <esat/sprite.h>

#include "../core/global.hh"
#include "../core/math.hh"
#include "../core/index_sprite.hh"

struct Assets_t{
    ISprite_t Face;
    ISprite_t Head;
    ISprite_t Body;
    ISprite_t Hips;

    Font_t Font;
    Font_t SmallFont;
};
extern Assets_t g_assets;

Font_t FontFromFile(const char *path, Color_t margin_color = {70,70,70,255});

void LoadAssets();

#endif // ASSET_LOADER_HH