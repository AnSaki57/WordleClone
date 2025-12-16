#include "list.hpp"

// Initialise the list data structure from the word list in the text file
void List::initialise() {
    list.resize(26);

    std::ifstream wordfile("resources/words.txt");

    // Read input line-by-line, insert the word into the data structure
    std::string line;
    while (std::getline(wordfile, line)) {
        int letr1 = line[0]-'a';
        std::string res = line.substr(1,4);
        for (int i=0;i<4;i++) res[i]+='A'-'a';
        list[letr1].first.push_back(res);  // Insert the 4 letters into a vector for easy random selection
        list[letr1].second.insert(res);    // Insert the 4 letters into a uset for easy checking of membership 
    }

    wordfile.close();
}

// Get a random word from the list
std::string List::giveRandWord() {
    std::random_device rd;  // Create random device and seed
    std::mt19937 gen(rd());  // Mersenne Twister engine

    // Choose random indices (first letter equally probable to be any of the 26)
    std::uniform_int_distribution<> intDist(0, 25);      // Ints [0, 25]
    int randind = intDist(gen);
    std::uniform_int_distribution<> intDist2(0, list[randind].first.size()-1);      // Ints [0, size of list[randind]]
    int randind2 = intDist2(gen);

    // Return the answer in std::string form
    std::string res=""; 
    res += ((char)randind+'A');
    res += list[randind].first[randind2];

    return res;
}

// Check if "word" is a part of the list
bool List::isValidWord(std::string word) {
    for (int i = 0; i < word.length(); i++) {
        if (word[i]<'A'||word[i]>'Z') return false;
    }

    int letr1 = word[0]-'A';
    word = word.substr(1, 4);   // Get letters 2-5
    if (list[letr1].second.count(word)==1) return true;
    return false; 
}