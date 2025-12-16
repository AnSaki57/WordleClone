#pragma once

#include <vector>
#include <unordered_set>
#include <string>
#include <fstream>
#include <random>

// List of valid words, gives fast validity checking and random member selection
class List{
private:
    std::vector<
        std::pair<
            std::vector<std::string>, 
            std::unordered_set<std::string>
        >
    > list;

public:
    void initialise();
    std::string giveRandWord();
    bool isValidWord(std::string word);
};