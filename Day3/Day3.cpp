#include <cassert>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "../FileUtils.h"

//const char* kInputFile = "debuginput2.txt";
//const char* kInputFile = "debuginput30.txt";
const char* kInputFile = "input.txt";

constexpr bool IS_PART2 = false; //for part 2 we also want to count rotated squares, so we will need to check all the trees that are below the top corner tree as well, not just the ones in the same row

struct Tree
{
    int row;
    int col;
};

int main()
{
    std::vector<std::string> input_map;
    if (!FileUtils::ReadWholeFile(kInputFile, input_map))
    {
        std::cout << "Failed to read input file:" << kInputFile << std::endl;
        return 1;
    }
    
    const int map_height = static_cast<int>(input_map.size());
    const int map_width = static_cast<int>(input_map[0].size());
    assert(map_height == map_width && map_height > 0 && map_width > 0 && "Input map must be square and non-empty");
    
    // Find all the trees in the map. This makes it easier to iterate through all the trees and find the squares they form.
    std::vector<Tree> trees;
    for (int row = 0; row < map_height; ++row)
    {
        for (int col = 0; col < map_width; ++col)
        {
            if (input_map[row][col] == '#')
            {
                trees.push_back({ row, col });
            }
        }
    }

    unsigned total_tree_squares = 0;
    // now we iterate through all the trees and...
    for (size_t i = 0; i < trees.size(); ++i)
    {
        const Tree topCornerTree = trees[i]; // this is the top corner of the square we are trying to find
        for (size_t j = i + 1; j < trees.size(); ++j)  //any tree that is the same row or below the top corner tree can be the right corner of the square
        {
            // now we are looking for the right corner of the square same row or below the top corner, so we can calculate the other corners of the square
            const int dx = trees[j].col - topCornerTree.col;
            const int dy = trees[j].row - topCornerTree.row;
            if (!IS_PART2 && dy > 0)
            {
                break; // we just need to check the trees that are in the same row. the upper line must be horizontal, so the right corner must be in the same row as the top corner
            }
            if (dx <= 0)
            {
                continue; // we only want to check trees that are to the right of the top corner tree, since we are looking for the right corner of the square
            }
            if (dy > topCornerTree.col || trees[j].row >= map_height - 1)  // dy is too large (to the left or bottom) and it will only get larger with the next lines, so we can break
            {
                break;
            }

            // Rotate the top-to-right side clockwise to find the other corners.
            const int left_col = topCornerTree.col - dy;
            const int left_row = topCornerTree.row + dx;
            const int bottom_col = trees[j].col - dy;
            const int bottom_row = trees[j].row + dx;
            if (/*left_col < 0 || bottom_col < 0 ||*/ //already checked
                left_row >= map_height || bottom_row >= map_height) // outside the map
            {
                continue;
            }
            if (input_map[left_row][left_col] == '#' &&
                input_map[bottom_row][bottom_col] == '#') // does a tree exist at the other two corners of the square?
            {
                ++total_tree_squares;
            }
        }
    }

    std::cout << total_tree_squares << std::endl;
    return 0;
}
