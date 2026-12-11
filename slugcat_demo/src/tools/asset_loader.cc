#include "asset_loader.hh"

Assets_t g_assets;

Font_t FontFromFile(const char *path, Color_t margin_color){
    Font_t NewFont;
    NewFont.char_size = SpritesheetCellSize(path, margin_color);

    esat::SpriteHandle source_spr = esat::SpriteFromFile(path);
    //Se suma uno a char_size para tener en cuenta el grosor de las lineas de margen divisorias
    //que separan cada celda del spritesheet
    int columns = esat::SpriteWidth(source_spr)/(NewFont.char_size.x+1);
    int rows = esat::SpriteHeight(source_spr)/(NewFont.char_size.y+1);
    esat::SpriteRelease(source_spr);

    for (int i = 0; i<columns*rows; i++){
        NewFont.sprites[i] = ISpriteFromSpritesheet(path, {i%columns, i/columns}, NewFont.char_size);
    }
    return NewFont;
}

void LoadAssets(){
    g_assets.Face = ISpriteFromFile("../../assets/face.png");
    g_assets.Head = ISpriteFromFile("../../assets/head.png");
    g_assets.Body = ISpriteFromFile("../../assets/body.png");
    g_assets.Hips = ISpriteFromFile("../../assets/hips.png");
}