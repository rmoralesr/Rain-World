#include "draw.hh"

void DrawPixel(Vector2_t position, unsigned char color_index){
    if (IsWithinScreen(position)){
        if (color_index != 255) g_screen[position.y*kWindowSizeX + position.x] = color_index;
    }
}

void DrawRectangle(Rect_t r, unsigned char color_index){
    for (int i = 0; i < r.size.y; i++){
        for (int j = 0; j < r.size.x; j++){
            DrawPixel( {r.position.x + j, r.position.y + i}, color_index);
        }
    }
}

void DrawCircle(Vector2_t center, int radius, unsigned char color_index){
    for (int i = -radius+1; i < radius; i++){
        for (int j = -radius+1; j < radius; j++){
            if (Length(Vector2_t({i,j})) <= radius) DrawPixel(Sum(center, {i,j}), color_index);
        }
    }
}

void DrawLine(Vector2_t p1, Vector2_t p2, unsigned char color_index){
    Vector2f_t delta = Normalized(Sub(p2, p1));
    Vector2f_t draw_on = ToFloat(p1);
    DrawPixel(p1, color_index);
    do{
        draw_on = Sum(draw_on, delta);
        DrawPixel(ToInt(draw_on), color_index);
    } while(Length(Sub(p2, p1)) > Length(Sub(ToInt(draw_on), p1)));
}

void DrawTiltedRect(Vector2_t p1, Vector2_t p2, Vector2_t p3, Vector2_t p4, unsigned char color_index, unsigned char fill_index){
    DrawLine(p1, p2, color_index);
    DrawLine(p3, p4, color_index);
    DrawLine(p1, p3, color_index);
    DrawLine(p2, p4, color_index);

    Vector2_t max_corner = {Max(Max(Max(p1.x, p2.x), p3.x), p4.x), Max(Max(Max(p1.y, p2.y), p3.y), p4.y)};
    Vector2_t min_corner = {Min(Min(Min(p1.x, p2.x), p3.x), p4.x), Min(Min(Min(p1.y, p2.y), p3.y), p4.y)};
    DrawFill({min_corner, Sub(max_corner, min_corner)}, color_index, fill_index);
}

void DrawTangents(Vector2_t center1, float radius1, Vector2_t center2, float radius2, unsigned char color_index, unsigned char fill_index){
    Vector2f_t delta = Normalized(Sub(center2, center1));
    Vector2_t perp1 = ToInt( Mult( Perpendicular(delta), radius1) );
    Vector2_t perp2 = ToInt( Mult( Perpendicular(delta), radius2) );

    Vector2_t p1 = Sum(center1, perp1);
    Vector2_t p2 = Sum(center2, perp2);
    Vector2_t p3 = Sub(center1, perp1);
    Vector2_t p4 = Sub(center2, perp2);

    DrawTiltedRect(p1,p2,p3,p4, color_index, fill_index);
}

void DrawFill(Rect_t region, unsigned char limit_index, unsigned char color_index){
    int start, end;
    Vector2_t pos;
    for (int i = 0; i < region.size.y; i++){

        start = -1;
        end = -1;
        for (int j = 0; j < region.size.x; j++){
            pos = {region.position.x+j, region.position.y+i};
            if (IsWithinScreen(pos)) if (start == -1 && g_screen[pos.y*kWindowSizeX + pos.x] == limit_index) start = j+1;
        }

        for (int j = region.size.x; j > start; j--){
            pos = {region.position.x+j, region.position.y+i};
            if (IsWithinScreen(pos)) if (end == -1 && g_screen[pos.y*kWindowSizeX + pos.x] == limit_index) end = j;
        }

        if (start != -1 && end != -1 && start < end){
            DrawRectangle({{region.position.x + start, region.position.y+i}, {end-start,1}}, color_index);
        }
    }
}

void Draw(ISprite_t spr, Vector2_t pos){
    for (int x = 0; x < spr.size.x; x++){
        for (int y = 0; y < spr.size.y; y++){
            unsigned char color_index = spr.data[y*spr.size.x + x];
            if (color_index != 0) DrawPixel( {pos.x + x, pos.y + y}, color_index);
        }
    }
}

void TintColor(unsigned char c1, unsigned char c2){
    for (int i = 0; i < kWindowSizeX*kPixelScale*kWindowSizeY*kPixelScale; i++) {
        if (g_screen[i] == c1) g_screen[i] = c2;
    }
}