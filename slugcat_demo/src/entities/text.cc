#include "text.hh"


unsigned char TranslateCharToIndex(char c){
    if (c >= '0' && c <= '9') c -= '0' - 1;
    else if (c >= 'a' && c <= 'z') c -= 'a' - 10 - 1;
    else switch(c){
        case ' ' : c = 0; break;
        case ':' : c = 10+26 + 1; break;
        case 'C' : c = 10+26 + 2; break;
        case 'P' : c = 10+26 + 3; break;
        case 'L' : c = 10+26 + 4; break;
    }
    return c;
}

void Write(char c, Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY]){
    if (IsCellInGrid(cell)){
        grid[cell.y*kGridSizeX + cell.x] = TranslateCharToIndex( c );
    }
}
void Write(const char *text, Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY]){
    int i = 0;
    while(text[i] != '\0'){
        if (text[i] != ' ') Write(text[i], Sum(cell, {i,0}), grid);
        i++;
    }
}

void Write(int value, Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY], bool grow_left) {

    int digits = Digits(value);
    
    int number;
    for (int i = 0; i < digits; i++) {
        number = value / Pow(10, digits - 1 - i);

        int increment; 
        if (grow_left) increment = i - digits + 1;
        else  increment = i;

        Write((char)('0'+number), Sum(cell, {increment,0}), grid);

        value %= Pow(10, digits - 1 - i);
    }
}
void Draw(int value, Vector2_t position, Font_t font, bool grow_left) {

    int digits = Digits(value);
    
    int number;
    for (int i = 0; i < digits; i++) {
        number = value / Pow(10, digits - 1 - i);

        int delta; 
        if (grow_left) delta = (i - digits + 1)*(font.char_size.x + font.spacing);
        else  delta = i*(font.char_size.x + font.spacing);

        Draw(font.sprites[number], Sum(position, {delta,0}));

        value %= Pow(10, digits - 1 - i);
    }
}
void Draw(const char *text, Vector2_t position, Font_t font) {
    int i = 0;
    while(text[i] != '\0'){
        if (text[i] != ' ') Draw(font.sprites[TranslateCharToIndex(text[i])-1], Sum(position, {i*(font.char_size.x+font.spacing),0}));
        i++;
    }
}


void Clear(unsigned char grid[kGridSizeX*kGridSizeY]){
    for (int i = 0; i < kGridSizeX*kGridSizeY; i++) grid[i] = 0;
}
void Erase(int length, Vector2_t cell, unsigned char grid[kGridSizeX*kGridSizeY]){
    for (int i = 0; i < length; i++){
        int index = cell.y*kGridSizeX + cell.x + i;
        if (index < kGridSizeX*kGridSizeY && index >= 0) grid[index] = 0;
    }
}
void EraseBottom(unsigned char grid[kGridSizeX*kGridSizeY]){
    Erase(kGridSizeX, {0,kGridSizeY-1}, grid);
}
void EraseContent(unsigned char grid[kGridSizeX*kGridSizeY]){
    for (int i = 1; i < kGridSizeY-1; i++) Erase(kGridSizeX, {0,i}, grid);
}

void DrawHeader(unsigned char text[kGridSizeX*kGridSizeY]){
    for (int i = 0; i < kGridSizeX; i++){
        if (text[i] != 0) Draw(g_assets.Font.sprites[text[i]-1], Mult({i%kGridSizeX, i/kGridSizeX}, kCellSize));
    }
}
void Draw(unsigned char text[kGridSizeX*kGridSizeY]){
    for (int i = 0; i < kGridSizeX*kGridSizeY; i++){
        if (text[i] != 0) Draw(g_assets.Font.sprites[text[i]-1], Mult({i%kGridSizeX, i/kGridSizeX}, kCellSize));
    }
}
void Draw(Vector2_t v, Vector2_t position, Font_t font){
    Draw("x", {position.x,position.y}, font);
    Draw(v.x, {position.x - font.char_size.x - font.spacing, position.y}, font, true);
    Draw(v.y, {position.x + font.char_size.x + font.spacing, position.y}, font);
}


bool HasText(Vector2_t cell){
    int grid_i = GridIndexFromCell(cell);
    if (grid_i == -1) return false;
    else return g_game.text[GridIndexFromCell(cell)] > 0;
}
