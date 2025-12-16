#include "textentry.hpp"

// Convert raylib IsKeyPressed input values into chars
char GetLetterKeyPress() {
	for (int key = 65; key<65+26; key++)
		if (IsKeyPressed(key)) 
			return key+'A'-65;

	if (IsKeyPressed(KEY_BACKSPACE)) return '\b';

	return '0';
}

// Initialise the input text entry class
void TextEntry::initialise(int length, Vector2 Posn, int Fontsize, int Spacing, Color Colour) {
    text="";
    for (int i = 0; i < length; i++) text+=' ';
    posn = Posn;
    status.resize(length,0);
    font = LoadFontEx("resources/SansSerifBold.ttf", TEXT_FONT_SIZE, 0, 0);
    fontsize = Fontsize;
    spacing = TEXT_SPACING_X;
    colour = Colour;
    cursor=0;
    isActive = false;
}

// Activate/deactivate the class with respect to typing
bool TextEntry::toggleActive() {
    isActive=~isActive;
    return isActive;
}

// Display new inputs and appropriately change the active character box
void TextEntry::getInputs(char ch) {
    const int length = text.length();
	if (ch=='\b') {
        if (cursor>0) {
            cursor--;
			text[cursor]=' ';
		}
	} else if (ch!='0'&&ch!=0x00) { 
        if (cursor<length) {
            text[cursor]=ch;
			cursor++;
		}
	}
}

// Get inputs from physical keyboard presses
void TextEntry::getInputs() {
    char change = GetLetterKeyPress();
    getInputs(change);
}

// Return the text filled in
std::string TextEntry::getString() { return text; }

// Change the statuses of the boxes upon entering a word
void TextEntry::updateBoxStatus(std::vector<int> newStatus) {
    for (int i = 0; i < 5; i++) status[i]=newStatus[i];
}

// Draw the boxes and the text based on the status of the boxes
void TextEntry::Draw() {
    const int length = text.length();
    
    for (int i = 0; i < length; i++) {
        if (status[i]==0)   // Not yet entered
        DrawRectangleLinesEx({posn.x+i*spacing, posn.y, fontsize*1.3f, fontsize*1.3f}, 2, {50,50,50,255});
        else                // Entered value
        DrawRectangle(posn.x+i*spacing, posn.y, fontsize*1.3f, fontsize*1.3f, statusColours[status[i]]);
        DrawTextEx(font,text.substr(i,1).c_str(), {posn.x+i*spacing+TEXT_OFFSET_X, posn.y+TEXT_OFFSET_Y}, fontsize, spacing, colour);
    }
}

// Unload the typing font
void TextEntry::close() {
    UnloadFont(font);
}