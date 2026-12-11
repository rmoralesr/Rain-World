#include "stdlib.h"

#include <esat/window.h>
#include <esat/draw.h>
#include <esat/input.h>
#include <esat/sprite.h>
#include <esat/time.h>

#include "../core/global.hh"

#include "../tools/asset_loader.hh"

#include "update.hh"
#include "render.hh"

void FrameWait(double last_time);

void ConsoleInit(){
    RealWindowSize = {kWindowSizeX*kPixelScale,kWindowSizeY*kPixelScale};
    esat::SpriteTransformInit(&WindowST);

    if (false){//!GetBoolFromConsole("Default init? (Y/N): ")){

        do{
            RealWindowSize.x = GetNumFromConsole("Enter screen x resolution (720-1920): ");
        } while(RealWindowSize.x < kWindowSizeX*kPixelScale ||  RealWindowSize.x > 1920);

        do{
            RealWindowSize.y = GetNumFromConsole("Enter screen y resolution (768-1080): ");
        } while(RealWindowSize.y < kWindowSizeY*kPixelScale ||  RealWindowSize.y > 1080);

        if (GetBoolFromConsole("Extend image? (Y/N): ")){
            WindowST.scale_x = RealWindowSize.x / (kPixelScale*kWindowSizeX + 0.0f);
            WindowST.scale_y = RealWindowSize.y / (kPixelScale*kWindowSizeY + 0.0f);
        } else {
            if (RealWindowSize.x > RealWindowSize.y){
                WindowST.scale_y = RealWindowSize.y / (kPixelScale*kWindowSizeY + 0.0f);
                WindowST.scale_x = WindowST.scale_y;
                WindowST.x = (RealWindowSize.x - WindowST.scale_x*kPixelScale*kWindowSizeX)/2;
            } else {
                WindowST.scale_x = RealWindowSize.x / (kPixelScale*kWindowSizeX + 0.0f);
                WindowST.scale_y = WindowST.scale_x;
                WindowST.y = (RealWindowSize.y - WindowST.scale_y*kPixelScale*kWindowSizeY)/2; 
            }
        }

    }
}

void GameInit() {
    srand( esat::Time() );
    g_tick = 0;

    LoadAssets();
    g_screen_sprite = esat::SpriteFromMemory(kWindowSizeX*kPixelScale,kWindowSizeY*kPixelScale, 0);
    esat::SpriteSetInterpolation(g_screen_sprite, esat::kInterpolation_Nearest);

    Initialize(&g_game.slugcat);
}


void CleanUp(){
    esat::SpriteRelease(g_screen_sprite);
}

int esat::main(int argc, char **argv) {

    ConsoleInit();

    esat::WindowInit(RealWindowSize.x, RealWindowSize.y);
    WindowSetMouseVisibility(true);

    GameInit();
    
    while(esat::WindowIsOpened() && !esat::IsSpecialKeyDown(esat::kSpecialKey_Escape)) {
        double last_time = esat::Time();

        GameUpdate();

        esat::DrawBegin();
        esat::DrawClear(g_color_palette[0].r,g_color_palette[0].g,g_color_palette[0].b);
        esat::DrawSetStrokeColor(0,0,0,0);

        GameRender();

        esat::DrawEnd();
        esat::WindowFrame();

        FrameWait(last_time);
    }

    CleanUp();
    esat::WindowDestroy();
    return 0;
}


void FrameWait(double last_time) {
    double current_time;
    do{
        current_time = esat::Time();
    } while(current_time - last_time <= 1000.0 / kTargetFps);
}