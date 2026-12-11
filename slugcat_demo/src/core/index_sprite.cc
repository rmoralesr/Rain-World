#include "index_sprite.hh"

ISprite_t ISpriteFromFile(const char *path, Rect_t region){

    esat::SpriteHandle sprite = esat::SpriteFromFile(path);

    if (IsZero(region)){
        region.position = {0,0};
        region.size = {esat::SpriteWidth(sprite), esat::SpriteHeight(sprite)};
    }

    ISprite_t new_ispr;
    
    if (region.size.x*region.size.y <= kMaxISpriteData){
        new_ispr.size = region.size;
        unsigned char RGBA[4] = {0};

        for (int x = 0; x < region.size.x; x++){
            for (int y = 0; y < region.size.y; y++){
                //Toma el color de pixel de la imagen
                esat::SpriteGetPixel(sprite, x+region.position.x,y+region.position.y, RGBA);
                //Busca coincidencias entre el color de pixel y la paleta de color y
                //las escribe como indices de la paleta en los datos de new_ispr
                new_ispr.data[y*region.size.x + x] = 0;
                for (int i = 1; i < kColorPaletteSize+1; i++){
                    if ( Equal( ColorFromArray(RGBA), g_color_palette[i] ) ) new_ispr.data[y*region.size.x + x] = i;
                }
            }
        }

    } else {
        printf("SPRITE IS TOO BIG!!!");
    }

    esat::SpriteRelease(sprite);

    return new_ispr;
}

ISprite_t HFlip(ISprite_t spr){
    ISprite_t new_spr = {0};
    new_spr.size = spr.size;
    for (int x = 0; x < spr.size.x; x++){
        for (int y = 0; y < spr.size.y; y++){
            new_spr.data[y*spr.size.x + x] = spr.data[y*spr.size.x + (spr.size.x-1-x)];
        }
    }
    return new_spr;
}

ISprite_t VFlip(ISprite_t spr){
    ISprite_t new_spr = {0};
    new_spr.size = spr.size;
    for (int x = 0; x < spr.size.x; x++){
        for (int y = 0; y < spr.size.y; y++){
            new_spr.data[y*spr.size.x + x] = spr.data[ (spr.size.y-1-y)*spr.size.x + x];
        }
    }
    return new_spr;
}

Vector2_t SpritesheetCellSize(const char *path, Color_t margin_color){

    esat::SpriteHandle source_spr = esat::SpriteFromFile(path);
    unsigned char RGBA[4];

    int width = 0;
    do{
        esat::SpriteGetPixel(source_spr, width, 0, RGBA);
        width++;
    } while( !Equal(ColorFromArray(RGBA), margin_color) );
    //Reajusta para no contar el pixel de margen como ancho de celda
    width--;

    int height = 0;
    do{
        esat::SpriteGetPixel(source_spr, 0, height, RGBA);
        height++;
    } while( !Equal(ColorFromArray(RGBA), margin_color) );
    //Reajusta para no contar el pixel de margen como alto de celda
    height--;

    esat::SpriteRelease(source_spr);
    return {width, height};
}

ISprite_t ISpriteFromSpritesheet(const char *path, Vector2_t cell, Vector2_t cell_size){
    return ISpriteFromFile(path, {cell.x*(cell_size.x+1),cell.y*(cell_size.y+1),cell_size.x,cell_size.y});
}