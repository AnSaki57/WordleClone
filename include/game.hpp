#pragma once

#include "textentry.hpp"
#include "list.hpp"
#include "keys.hpp"
#include <vector>

#define BACKGROUND_COLOUR {20,20,20,255}

#define ATTEMPT_COUNT 6

// Main class, runs a game by calling on the other modules
class Game{
private:
    List words;
    std::vector<TextEntry> inputs;
    Keyboard keyboard;
    std::string answer;
    int currAttempt;
    int state;
    int frameCount;

public:
    void initialise();
    void run();
    void handleInputs();
    void checkGuess(std::string guess);
    void Draw();
    void close();
};