#include "input.hh"

Input_t g_input;

void UpdateInput(){
    g_input.insert_credit = esat::IsSpecialKeyDown(esat::kSpecialKey_Enter);
    g_input.action_button = esat::IsSpecialKeyPressed(esat::kSpecialKey_Space);
    g_input.one_player_button = esat::IsKeyDown('1');
    g_input.two_player_button = esat::IsKeyDown('2');

    g_input.character = GetCharInput();
    g_input.up_button = esat::IsSpecialKeyDown(esat::kSpecialKey_Up);
    g_input.down_button = esat::IsSpecialKeyDown(esat::kSpecialKey_Down);
    g_input.action_button_DOWN = esat::IsSpecialKeyDown(esat::kSpecialKey_Space);

    g_input.debug = esat::IsSpecialKeyPressed(esat::kSpecialKey_F2);
    g_input.pause = esat::IsSpecialKeyDown(esat::kSpecialKey_Tab);

    if (esat::IsKeyDown('1')) g_input.F1 = !g_input.F1;
    if (esat::IsKeyDown('2')) g_input.F2 = !g_input.F2;
    if (esat::IsKeyDown('3')) g_input.F3 = !g_input.F3;
    if (esat::IsKeyDown('4')) g_input.F4 = !g_input.F4;
    if (esat::IsKeyDown('5')) g_input.F5 = !g_input.F5;
    if (esat::IsKeyDown('6')) g_input.F6 = !g_input.F6;

    if (esat::IsSpecialKeyPressed(esat::kSpecialKey_F2)){
        g_input.F1 = true;
        g_input.F2 = true;
        g_input.F3 = true;
        g_input.F4 = true;
        g_input.F5 = true;
        g_input.F6 = true;
    } else if (esat::IsSpecialKeyPressed(esat::kSpecialKey_F1)){
        g_input.F1 = false;
        g_input.F2 = false;
        g_input.F3 = false;
        g_input.F4 = false;
        g_input.F5 = false;
        g_input.F6 = false;
    }

}

Vector2_t GetMousePosition(){
    //Ajusta la posicion del raton segun la transformacion de la pantalla y la
    //limita al area de juego (pantalla completa quitando bandas negras)
    return {
        Min( Max( (esat::MousePositionX() - WindowST.x)/(WindowST.scale_x*kPixelScale), 0),  kWindowSizeX-1),
        Min( Max( (esat::MousePositionY() - WindowST.y)/(WindowST.scale_y*kPixelScale), 0),  kWindowSizeY-1)
    };
}

char GetCharInput(){
    char c = 0;
    for (int i = 0; i < 26; i++){
        if (esat::IsKeyDown('A'+i)) c = 'a'+i;
    }
    return c;
}

bool GetBoolFromConsole(const char *message){
    char ans;
    do{
        printf(message);
        ans = getche();
        printf("\n");
    }while(ans != 'Y' && ans != 'N');
    if (ans == 'Y') return true;
    else return false;
}

int GetNumFromConsole(const char *message){
    int n = 0;
    char input_char;
    do{
        printf(message);
        do{
            input_char = getch();
            if (input_char >= '0' && input_char <= '9'){
                n *= 10;
                n += input_char - '0';
                printf("%d", input_char - '0');
            } else if (input_char != 13){
                input_char = 13;
                n = 0;
            }
        } while (input_char != 13); //Enter
        
        if (n == 0) printf("\n");

    } while(n == 0);

    printf("\n");
    
    return n;
}