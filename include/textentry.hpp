#pragma once

#include <string>
#include <vector>
#include "styleguide.hpp"

#define TEXT_SPACING_X 80
#define TEXT_SPACING_Y 80
#define TEXT_BUFFER_X (WINDOW_WIDTH-TEXT_SPACING_X*5)/2
#define TEXT_BUFFER_Y 70
#define TEXT_FONT_SIZE 50
#define BOX_OFFSET_X TEXT_FONT_SIZE*0.4f
#define BOX_OFFSET_Y TEXT_FONT_SIZE*0.13f
#define TEXT_OFFSET_X TEXT_FONT_SIZE*0.4f
#define TEXT_OFFSET_Y TEXT_FONT_SIZE*0.13f

#define TEXT_LIGHT_GREY {120,120,120,255}
#define TEXT_DARK_GREY {45,45,45,255}
#define TEXT_YELLOW {240,150,100,255}
#define TEXT_GREEN {60,255,60,255}

char GetLetterKeyPress();

// Class to handle entry of text letter-by-letter
class TextEntry {
private:
    std::string text;
    Vector2 posn;
    std::vector<int> status;
    Font font;
    int fontsize;
    int spacing;
    int cursor;
    bool isActive;
    Color colour;

public:
    void initialise(int length, Vector2 Posn, int Fontsize, int Spacing, Color Colour);
    bool toggleActive();
    void getInputs(char ch);
    void getInputs();
    std::string getString();
    void updateBoxStatus(std::vector<int> newStatus);

    void Draw();
    void close();
};