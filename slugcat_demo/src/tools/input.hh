#ifndef INPUT_HH
#define INPUT_HH 1

#include "stdio.h"
#include "conio.h"

#include <esat/input.h>
#include "../core/types.hh"
#include "../core/global.hh"

struct Input_t
{
    bool insert_credit;
    bool up_button;
    bool down_button;
    bool action_button;
    bool action_button_DOWN;
    bool one_player_button;
    bool two_player_button;

    char character;

    bool debug;
    bool pause;

    bool F1,F2,F3,F4,F5,F6;
};

extern Input_t g_input;

void UpdateInput();
Vector2_t GetMousePosition();
char GetCharInput();

bool GetBoolFromConsole(const char *message);
int GetNumFromConsole(const char *message);

#endif // INPUT_HH