
#include <iostream>
#include <string>
#include <vector>

#include "..//FileUtils.h"

//const char* kInputFile = "debuginput2.txt";
//const char* kInputFile = "debuginput30.txt";
const char* kInputFile = "input.txt";

int main(int argc, char* argv[])
{
    std::vector<std::string> input_map;
    if (!FileUtils::ReadWholeFile(kInputFile, input_map))
    {
        std::cout << "Failed to read input file:" << kInputFile << std::endl;
        return 1;
    }
    
    const int map_height = static_cast<int>(input_map.size());
    const int map_width = static_cast<int>(input_map[0].size());
    
    //we will store for each line the columns that have a tree in them, so we can easily check if there is a tree at a given position
    std::vector<std::vector<int>> tree_positions(map_height);
    for (int row = 0; row < map_height; ++row)
    {
        for (int col = 0; col < map_width; ++col)
        {
            if (input_map[row][col] == '#')
            {
                tree_positions[row].push_back(col);
            }
        }
    }
    
    //now we go over all the trees check the distance to the next tree, and then check if in that distance below us is also a tree, and if so if below the next tree is also a tree in that distance, because than we have a sqaure of trees, and we can count that square.
    //if not we check the next tree (so the next larger square) and check if that is a valid tree square, and so on until we reach the end of the row, then we go to the next row and do the same.
    unsigned int total_tree_squares = 0;
    for (int row = 0; row < map_height; ++row)
    {
        const int num_trees = static_cast<int>(tree_positions[row].size());
        //we go over all the trees in this row (-1 because we need at least 2 trees to form a square)        
        for (int tree_index = 0; tree_index < num_trees - 1; ++tree_index)
        {
            const int tree_col = tree_positions[row][tree_index];
            //we check the distance to the next tree
            for (int next_tree_index = tree_index + 1; next_tree_index < num_trees; ++next_tree_index)
            {
                const int next_tree_col = tree_positions[row][next_tree_index];
                const int distance = next_tree_col - tree_col;
                // okay, so we have the length of the square, now we just need to check in that distance below us if there is also a tree, and if so if below the next tree is also a tree in that distance, because than we have a sqaure of trees, and we can count that square.
                //we need to check if we have enough rows below us to form a square (if not we can skip this tree and check the next one)
                if (row + distance >= map_height)
                {
                    break; // square would be out of bounds, so we can skip this tree and check the next one
                }
                //okay, not out of bounds so lets check if there is a tree in that row
                if (input_map[row + distance][tree_col] == '#')
                {
                    //okay, we have a triangle of trees, now we need to check if below the next tree is also a tree in that distance, because than we have a sqaure of trees, and we can count that square.
                    if (input_map[row + distance][next_tree_col] == '#')
                    {
                        //okay, we have a square of trees, so we can count that square.
                        total_tree_squares++;
                    }
                }
            }
        }
    }
     
    std::cout << total_tree_squares << std::endl;                
    
    return 0;
}
