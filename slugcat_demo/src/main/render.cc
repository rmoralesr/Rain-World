#include "render.hh"

unsigned char g_screen[kWindowSizeX*kWindowSizeY] = {0};

esat::SpriteHandle g_screen_sprite;
unsigned char screen_RGBA[4*kWindowSizeX*kPixelScale*kWindowSizeY*kPixelScale] = {0};

void RenderRectangle(Rect_t r, Color_t c){
    esat::DrawSetFillColor(c.r, c.g, c.b, c.a);

    float points[10] = {

        r.position.x * kPixelScale * WindowST.scale_x + WindowST.x,
        r.position.y * kPixelScale * WindowST.scale_y + WindowST.y,

        (r.position.x + r.size.x) * kPixelScale * WindowST.scale_x + WindowST.x,
        r.position.y * kPixelScale * WindowST.scale_y + WindowST.y,

        (r.position.x + r.size.x) * kPixelScale * WindowST.scale_x + WindowST.x,
        (r.position.y + r.size.y) * kPixelScale * WindowST.scale_y + WindowST.y,

        r.position.x * kPixelScale * WindowST.scale_x + WindowST.x,
        (r.position.y + r.size.y) * kPixelScale * WindowST.scale_y + WindowST.y,

        r.position.x * kPixelScale * WindowST.scale_x + WindowST.x,
        r.position.y * kPixelScale * WindowST.scale_y + WindowST.y,
    };

    esat::DrawSolidPath(points, 5);
}

void RenderScreen(){
    //Borra los datos de los pixeles de la pantalla del frame anterior
    for (int i = 0; i < 4*kWindowSizeX*kPixelScale*kWindowSizeY*kPixelScale; i++) screen_RGBA[i] = 0;

    int tick_delta = g_tick%(kWindowSizeX+kWindowSizeY);

    unsigned char color_index;
    Color_t color;
    Color_t subpixel_color;

    Vector2_t pixel_coords;

    unsigned int screen_RGBA_index;

    for (int i = 0; i < kWindowSizeY; i++){
        for (int j = 0; j < kWindowSizeX; j++){

            color_index = g_screen[i*kWindowSizeX + j];
            color = g_color_palette[ color_index ];
            
            //Dibuja el pixel (se dibujan subpixeles atendiendo a kPixelScale)
            for(int l = 0; l < kPixelScale; l++){
                for (int m = 0; m < kPixelScale; m++){
                    subpixel_color = color;
                    screen_RGBA_index = 4*((i*kPixelScale+l)*kWindowSizeX*kPixelScale + j*kPixelScale+m);
                    
                    screen_RGBA[screen_RGBA_index] = subpixel_color.r;
                    screen_RGBA[screen_RGBA_index + 1] = subpixel_color.g;
                    screen_RGBA[screen_RGBA_index + 2] = subpixel_color.b;
                    screen_RGBA[screen_RGBA_index + 3] = subpixel_color.a;
                }
            }

            //Limpia la informacion de indice de color del pixel para el siguiente frame
            g_screen[i*kWindowSizeX + j] = 0;
        }
    }
    
    esat::SpriteUpdateFromMemory(g_screen_sprite, screen_RGBA);
    esat::DrawSprite(g_screen_sprite, WindowST);
}

void GameRender(){
    if (g_input.debug) DrawDebug();

    Draw(&g_game.slugcat);

    DrawRectangle({{0,kFloorY},{kWindowSizeX,kWindowSizeY-kFloorY}}, 2);

    RenderScreen();
    RenderOverScreen();
}

void DrawDebug(){
    //Se emplean para calculos de posicion de los elementos a dibujar
    int smf_sp = g_assets.SmallFont.spacing;
    Vector2_t smf_sz = g_assets.SmallFont.char_size;

    //Tick actual
    Draw(g_tick, {kWindowSizeX-smf_sz.x, 0}, g_assets.SmallFont, true);

    //Actualizaciones en cola
    for (int i = 0; i < kUpdateQueueCapacity; i++){
        Vector2_t position = {kWindowSizeX-smf_sp*i-smf_sz.x*(i+1), smf_sz.y+smf_sp};
        
        if (g_update_queue[i].active) Draw(g_update_queue[i].id, position, g_assets.SmallFont, true);
        else DrawRectangle({position, smf_sz}, 1);
    }

    //Mouse
    Draw(GetMousePosition(),{kWindowSizeX-5*(smf_sp+smf_sz.x)+smf_sp,3*(smf_sz.y+smf_sp)}, g_assets.SmallFont);
    Draw(CellFromPosition(GetMousePosition()),{kWindowSizeX-5*(smf_sp+smf_sz.x)+smf_sp,4*(smf_sz.y+smf_sp)}, g_assets.SmallFont);
}

void RenderOverScreen(){

}