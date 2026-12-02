
#include <iostream>
#include <vector>
#include <unordered_map>

#include "..//FileUtils.h"

const char* kInputFile = "input.txt";

//#define IS_PART1  //remove for part 2

int main(int argc, char* argv[])
{
    std::vector<unsigned> indices;

    if (!FileUtils::ReadWholeFile(kInputFile, indices))
    {
        std::cout << "Failed to read input file:" << kInputFile << std::endl;
        return 1;
    }
    
    std::unordered_map<unsigned, unsigned> numberCount;
    
    std::cout << "Day 1 Part 1" << std::endl;
    // count appearances of each number in the input
    for (std::size_t i = 0; i < indices.size(); ++i)
    {
        numberCount[indices[i]]++;
    }
    
    constexpr int NumIndices = 3; // we want the 3 indices that appear most often / least often
    unsigned count[NumIndices] = { 0 }; // we will store the counts of the NumNumbers numbers that appear most often / least often
    unsigned index[NumIndices] = { 0 }; // we will store the indices of the NumNumbers numbers that appear most often / least often
    
#ifndef IS_PART1
    for (unsigned int& i : count)
    {
        i = std::numeric_limits<unsigned>::max();
    }
#endif
    
    //we iterate through the map and find the NumNumbers numbers that appear most often
    for (const auto& pair : numberCount)
    {
        for (int i = 0; i < NumIndices; ++i)
        {
            //if the current number appears more often than the current count, we replace it and shift the rest down
#ifndef IS_PART1
            if (pair.second < count[i])
#else
            if (pair.second > count[i])
#endif
            {
                for (int j = NumIndices - 1; j > i; --j)
                {
                    count[j] = count[j - 1];
                    index[j] = index[j - 1];
                }
                count[i] = pair.second;
                index[i] = pair.first;
                break;
            }
        }
    }
    
    //print the counts of the NumNumbers numbers that appear most often
    unsigned product = 1;
    for (int i = 0; i < NumIndices; ++i)
    {
        std::cout << "Count " << i + 1 << ": " << count[i] << " (Index: " << index[i] << ") \n";
        product *= index[i];
    }
    
    std ::cout << "Solution: " << product << std::endl;

    return 0;
}
