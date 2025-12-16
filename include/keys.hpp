#pragma once
#include "styleguide.hpp"
#include <string>

#define FONT_SIZE 40
#define FONT_SPACING 2

// Forms a key in the keyboard, has states depending on whether given key is part of/not part of the answer
class Key{
private:
    char keyChar;
    Font keyFont;
    Rectangle activeArea;

    std::string label;
    int status;

public:
    void initialise(char ch, Rectangle area);
    void initialise(char ch, Vector2 posn);
    void resize(Rectangle newarea);
    void relabel(std::string newLabel);
    Rectangle getArea();
    char getClick();
    int getStatus();
    void setStatus(int st);

    void Draw();
    void close();
};

// In-game keyboard, is mouse-clickable and does the same thing as an actual physical keyboard
class Keyboard{
private:
    std::vector<Key> keys;  // 26 keys in qwertyuiop order, plus \n and \b
    Vector2 posn;

public:
    void initialise(Vector2 pos);
    void initialise();
    char getClicks();
    std::vector<int> getStats();
    void changeStats(std::vector<std::pair<int,int>> stats);
    Key& getKey(int index);

    void Draw();
    void close();
};