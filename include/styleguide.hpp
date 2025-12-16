#pragma once

#include "raylib.h"
#include <vector>

// Colours for different states of a letter, on keyboard or input boxes
/** 0 - unguessed 
 *  1 - wrong guess 
 *  2 - correct guess, wrong place
 *  3 - correct guess, correct place
 */
static const std::vector<Color> statusColours = {
    {120,120,120,255},
    {45,45,45,255},
    {235,190,0,255},
    {60,155,60,255}
};

#define BOX_BORDER_LIGHT_GREY {100,100,100,255}

#define WINDOW_WIDTH 900
#define WINDOW_HEIGHT 1000

#define KEY_DEFAULT_WIDTH 65
#define KEY_DEFAULT_HEIGHT 90
#define KEY_BUFFER_X 10
#define KEY_BUFFER_Y 10
#define KEY_DEFAULT_BEGIN_X (WINDOW_WIDTH-(KEY_DEFAULT_WIDTH+KEY_BUFFER_X)*10)/2
#define KEY_DEFAULT_BEGIN_Y 600

// Key placement for keyboard by letter (26 letters and \n, \b)
static const std::vector<std::vector<int>> keyoffsets = {
    {0,1},  // a
    {5,2},
    {3,2},
    {2,1},
    {2,0},
    {3,1},  // f
    {4,1},
    {5,1},
    {7,0},
    {6,1},
    {7,1},  // k
    {8,1},
    {7,2},
    {6,2},
    {8,0},
    {9,0},  // p
    {0,0},
    {3,0},
    {1,1},
    {4,0},
    {6,0},  // u
    {4,2},
    {1,0},
    {2,2},
    {5,0},
    {1,2},  // z
    {0,2},  // \n
    {8,2}   // \b
};