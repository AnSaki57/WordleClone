#include "game.hpp"

// Initialise inputs, the keyboard, and the list of words, along with starting a window
void Game::initialise() {
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Wordle Clone");

	const int FPS = 30;
	SetTargetFPS(FPS);

    words.initialise();

    // Input typing area for attempts
    inputs.resize(ATTEMPT_COUNT);
    for (int i = 0; i < ATTEMPT_COUNT; i++) {
        inputs[i].initialise(5, {TEXT_BUFFER_X, (float)TEXT_BUFFER_Y+i*TEXT_SPACING_Y}, TEXT_FONT_SIZE, TEXT_SPACING_X, WHITE);
    }

    keyboard.initialise();
    keyboard.getKey(26).relabel("ENT");
    keyboard.getKey(27).relabel("Back");

    currAttempt = 0;
    state = 0;
    frameCount = 0;
    
    // Pick a random word in the list of valid words, as the answer
    answer = words.giveRandWord();
}

// Run the game frame-by-frame
void Game::run() {
    while (!WindowShouldClose()) {
        handleInputs();
        Draw();
        frameCount++;
    }
}

// Handle key presses
void Game::handleInputs() {
    if (IsKeyPressed(KEY_ENTER) || keyboard.getClicks()=='\n') {
        std::string ans = inputs[currAttempt].getString();

        if (words.isValidWord(ans)) {
            // Take in attempt
            checkGuess(ans);
            currAttempt++;

            if (currAttempt>=ATTEMPT_COUNT) state = 2;  // Defeat :(
        } else {
            // Incorrect formatting, or invalid word

            // Add error messages here
        }
    }

    // Get letter inputs from both the on-screen and the physical keyboard
    inputs[currAttempt].getInputs();
    inputs[currAttempt].getInputs(keyboard.getClicks());
}

// Check if a given guess is valid, then update the input area and keyboard accordingly
void Game::checkGuess(std::string guess) {
    std::vector<int> newStatus(5,0);
    std::vector<std::pair<int,int>> stats(5);
    
    for (int i = 0; i < 5; i++) {
        // Previous state value, atleast "attempted" state assigned
        int oldval = std::max(keyboard.getStats()[guess[i]-'A'],1);

        // If letter is in answer (with and without correct placement)
        for (int j = 0; j < 5; j++) {
            if (guess[i]==answer[j]) {
                if (i==j) newStatus[i]=3;
                else newStatus[i]=2;
            }
        }

        inputs[currAttempt].updateBoxStatus(newStatus);          // Update inputs
        stats[i] = {guess[i]-'A', std::max(newStatus[i],oldval)};   // Get new letter status for keyboard
    }
    keyboard.changeStats(stats);    // Update stats of keyboard

    if (guess==answer) state = 1;   // Victory!
}

// Draw the game on the window
void Game::Draw() {
    BeginDrawing();
    ClearBackground(BACKGROUND_COLOUR);

    for (auto& input : inputs) input.Draw();

    keyboard.Draw();

    // Cheats for debugging
    if (IsKeyDown(KEY_ZERO)) {
        // Show the 4 different states' colours
        for (int i = 0; i < 4; i++) DrawText(std::to_string(i).c_str(), 200+30*i, 900, 20, statusColours[i]);
        
        // Show mouse posn
        Vector2 mpos = GetMousePosition();
        DrawText(std::to_string(mpos.x).c_str(), 20,20,20,WHITE);
        DrawText(std::to_string(mpos.y).c_str(), 20,50,20,WHITE);
        
        // Show answer
        if (CheckCollisionPointRec(mpos, {200, 950, (float)MeasureText(("Answer: "+answer).c_str(),20), 20}))
            DrawText(("Answer: "+answer).c_str(), 200, 950, 20, WHITE);
        else
            DrawText("Answer: ", 200, 950, 20, WHITE);
    }

    EndDrawing();
}

// Invoke close calls for other classes, and close the window as well
void Game::close() {
    for (int i = 0; i < ATTEMPT_COUNT; i++) inputs[i].close();
    keyboard.close();

    CloseWindow();
}