#include "keys.hpp"

// Initialise the posns of the keys in the keyboard
std::vector<Vector2> keyPosns(28);
void styleInit() {
    for (int i = 0; i < 28; i++) {
        int halfOffset = (keyoffsets[i][1]==0) ? 0 : 1;
        keyPosns[i] = {(float)KEY_DEFAULT_WIDTH/2*halfOffset+(KEY_DEFAULT_WIDTH+KEY_BUFFER_X)*keyoffsets[i][0], (float)(KEY_DEFAULT_HEIGHT+KEY_BUFFER_Y)*keyoffsets[i][1]};
    }
}

// Initialise the key to be a "ch" key, on "area" space
void Key::initialise(char ch, Rectangle area) {
    keyChar = ch;
    label = ch;
    keyFont = LoadFontEx("resources/SansSerifBold.ttf", FONT_SIZE, 0, 0);
    activeArea = area;
    status=0;
}

// Initialise with default dimensions
void Key::initialise(char ch, Vector2 posn) {
    initialise(ch, {posn.x, posn.y, KEY_DEFAULT_WIDTH, KEY_DEFAULT_HEIGHT});
}

// Change the dimensions of the key
void Key::resize(Rectangle newarea) { activeArea=newarea; }

// Relabel the key, changing the string to be displayed on-screen
void Key::relabel(std::string newLabel) { label = newLabel; }

// Getter for the active area of the key
Rectangle Key::getArea() { return activeArea; }

// Check for clicks to the key
char Key::getClick() {
    Vector2 mposn = GetMousePosition();
    if (CheckCollisionPointRec(mposn, activeArea)==1 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return keyChar; 
    return 0x00;    // No input received
}

// Get the key's status
int Key::getStatus() { return status; }

// Set the key's status
void Key::setStatus(int st) { status = std::max(status,st); }

// Draw the key (colour being status-dependent) with the label
void Key::Draw() {
    DrawRectangleRec(activeArea, statusColours[status]);
    Vector2 fontDims = MeasureTextEx(keyFont, label.c_str(), FONT_SIZE, FONT_SPACING);
    DrawTextEx(keyFont, label.c_str(), {activeArea.x+(activeArea.width-fontDims.x)/2,activeArea.y+(activeArea.height-fontDims.y)/2}, FONT_SIZE, FONT_SPACING, WHITE);
}

// Unload the font used by the key
void Key::close() { UnloadFont(keyFont); }



// Initialise the keyboard class with the 28 keys
void Keyboard::initialise(Vector2 pos) {
    styleInit();
    
    posn=pos;
    keys.resize(28);
    for (int i = 0; i < 26; i++) keys[i].initialise('A'+i, (Vector2){keyPosns[i].x+pos.x,keyPosns[i].y+pos.y});
    keys[26].initialise('\n', (Vector2){keyPosns[26].x+posn.x, keyPosns[26].y+posn.y});
    keys[27].initialise('\b', (Vector2){keyPosns[27].x+posn.x, keyPosns[27].y+posn.y});
}

// Initialise with default position
void Keyboard::initialise() { 
    initialise({KEY_DEFAULT_BEGIN_X+KEY_BUFFER_X/2, KEY_DEFAULT_BEGIN_Y}); 
    keys[26].resize({keys[26].getArea().x-KEY_DEFAULT_WIDTH/2,keys[26].getArea().y, keys[26].getArea().width+KEY_DEFAULT_WIDTH/2, keys[26].getArea().height});
    keys[27].resize({keys[27].getArea().x, keys[27].getArea().y, keys[27].getArea().width+(KEY_DEFAULT_WIDTH)/2+KEY_BUFFER_X, keys[27].getArea().height});
}

// Receive clicks from each key in the keyboard
char Keyboard::getClicks() {
    for (auto& key : keys) {
        char click = key.getClick();
        if (click!=0x00) return click;
    }

    return 0x00;
}

// Get the statuses of the keys in the keyboard
std::vector<int> Keyboard::getStats() {
    std::vector<int> res(28);
    for (int i = 0; i < 28; i++) res[i]=keys[i].getStatus();
    return res;
}

// Change the stats of the keys, in {keyIndex,newStat} pairs
void Keyboard::changeStats(std::vector<std::pair<int, int>> stats) {
    for (const auto& stat : stats) keys[stat.first].setStatus(stat.second);
}

// Pass a key by reference
Key& Keyboard::getKey(int index) {
    //if (index<0||index>=keys.size()) return (Key());

    return keys[index];
}

// Draw the keyboard
void Keyboard::Draw() {
    for (int i = 0; i < keys.size(); i++) keys[i].Draw();
}

// Unload the fonts on all keys
void Keyboard::close() {
    for (auto& key : keys) key.close();
}