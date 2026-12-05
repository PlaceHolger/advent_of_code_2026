
#include <iostream>
#include <string>
#include <vector>
#include "../FileUtils.h"

//const char* kInputFile = "debuginput.txt";
const char* kInputFile = "input.txt";

constexpr bool IS_PART2 = false;

int main(int argc, char* argv[])
{
    std::vector<std::string> input_map;
    if (!FileUtils::ReadWholeFile(kInputFile, input_map))
    {
        std::cout << "Failed to read input file:" << kInputFile << std::endl;
        return 1;
    }
    
    if (IS_PART2)
    {
        //in part 2 we need to combine all the input codes into one string, since we need to find the shortest repeating pattern that matches all the codes in the input
        std::string combinedInput;
        for (const auto& currentCode : input_map)
        {
            combinedInput += currentCode;
        }
        input_map.clear();
        input_map.push_back(combinedInput);
    }
    const size_t kMaxPatternLength = (IS_PART2) ? input_map[0].size() : 8; //the maximum length of the repeating pattern is 5, since there are only 5 letters in the input (roygbv)
    
    unsigned totalCost = 0;
    //we need to find the shortest repeating pattern of the input letters (roygbv) that when repeated until end of the string, matches all gives letters in the input string, '?' can match any letter, so we can ignore them when checking for a match
    //actually we don't need to find the actual pattern, we just need to find the length of the shortest repeating pattern
    char* lastFoundLetter = new char[kMaxPatternLength]; //we will store the last found letter at each position in the pattern, if we find a different letter at the same position, then the pattern must be longer
    for (const auto& currentCode : input_map)
    {
        // we do this by checking for the position of all specified (not '?') letters in the input string. if at one position (0,1,2,3,4) we find different letters, then the pattern must be longer.
        for (size_t patternLength = 1; patternLength <= currentCode.size(); ++patternLength)
        {
            bool patternMatches = true;
            memset(lastFoundLetter, 0, kMaxPatternLength);            
            for (size_t i = 0; i < currentCode.size(); ++i)
            {
                if (currentCode[i] != '?')
                {
                    const char expectedLetter = currentCode[i];
                    const size_t positionInPattern = i % patternLength;
                    if (lastFoundLetter[positionInPattern] == 0) //if we have not found a letter at this position yet, we store the current letter
                    {
                        lastFoundLetter[positionInPattern] = expectedLetter;
                    }
                    else if (lastFoundLetter[positionInPattern] != expectedLetter) //if we have found a different letter at this position, then the pattern must be longer
                    {
                        patternMatches = false;
                        break;
                    }
                }
            }
            if (patternMatches)
            {
                std::cout << "length of shortest repeating pattern for code " << currentCode << " is " << patternLength << "\n";
                totalCost += patternLength;
                break; //we found a pattern that matches the current code, so we can stop checking for longer patterns
            }
        }
    }
    
    std::cout << "Total cost: " << totalCost << std::endl;
    
    delete[] lastFoundLetter;
    
    return 0;
}
