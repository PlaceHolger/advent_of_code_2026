#include <cassert>
#include <vector>
#include "../FileUtils.h"

//const char* kInputFile = "debuginput.txt";
//const char* kInputFile = "debuginput2.txt";
const char* kInputFile = "input.txt";

enum class TileType
{
    Empty,
    Obstacle,
    Cable,
};

    std::vector<std::string> s_input_map;
    size_t s_MapWidth;
    size_t s_MapHeight;

struct Neighbors
{
    TileType up;
    TileType down;
    TileType left;
    TileType right;
    
    int getNumCableNeighbors() const
    {
        int count = 0;
        if (up == TileType::Cable)
            count++;
        if (down == TileType::Cable)
            count++;
        if (left == TileType::Cable)
            count++;
        if (right == TileType::Cable)
            count++;
        return count;
    }
    
    int getNumObstacleNeighbors() const
    {
        int count = 0;
        if (up == TileType::Obstacle)
            count++;
        if (down == TileType::Obstacle)
            count++;
        if (left == TileType::Obstacle)
            count++;
        if (right == TileType::Obstacle)
            count++;
        return count;
    }
    
    //based on the neighbors, we might be able to determine which part the centerpiece needs to have.
    char getDeterminedTileType() const
    {
        if (getNumCableNeighbors() == 2)
        {
            //if we have two cables entries than we know we need to connect these two, so we can determine the tile type based on the two neighbors that are cables
            if (up == TileType::Cable && down == TileType::Cable)
                return '|';
            if (left == TileType::Cable && right == TileType::Cable)
                return '-';
            if (up == TileType::Cable && right == TileType::Cable)
                return 'L';
            if (up == TileType::Cable && left == TileType::Cable)
                return 'J';
            if (down == TileType::Cable && right == TileType::Cable)
                return 'F';
            if (down == TileType::Cable && left == TileType::Cable)
                return '7';
        }

        if (getNumObstacleNeighbors() == 2) //if we have two obstacles entries than we know we need to pipe the cable around the obstacles, so we can determine the tile type based on the two neighbors that are obstacles
        {
            if (up == TileType::Obstacle && down == TileType::Obstacle)
                return '-';
            if (left == TileType::Obstacle && right == TileType::Obstacle)
                return '|';
            if (up == TileType::Obstacle && right == TileType::Obstacle)
                return '7';
            if (up == TileType::Obstacle && left == TileType::Obstacle)
                return 'F';
            if (down == TileType::Obstacle && right == TileType::Obstacle)
                return 'J';
            if (down == TileType::Obstacle && left == TileType::Obstacle)
                return 'L';
        }
        return '?'; //we cannot determine the tile type based on the neighbors, so we return a question mark
    }
};

TileType getTileType(char tile, char facing) //each tile has based on the facing direction a different type, so we need to check the facing direction as well
{
    if (tile == '.')
        return TileType::Empty; //well okay, not every type has a facing direction... empty stays empty, and obstacle stays obstacle
    if (tile == '#')
        return TileType::Obstacle;

    bool connectsToCurrent;
    switch (tile)
    {
    case '|':
        connectsToCurrent = facing == 'N' || facing == 'S';
        break;
    case '-':
        connectsToCurrent = facing == 'E' || facing == 'W';
        break;
    case 'F':
        connectsToCurrent = facing == 'S' || facing == 'E';
        break;
    case '7':
        connectsToCurrent = facing == 'S' || facing == 'W';
        break;
    case 'L':
        connectsToCurrent = facing == 'N' || facing == 'E';
        break;
    case 'J':
        connectsToCurrent = facing == 'N' || facing == 'W';
        break;
    default:
        assert(false && "Unknown tile type");
        return TileType::Obstacle;
    }

    return connectsToCurrent ? TileType::Cable : TileType::Obstacle;
}

TileType getNeighborType(size_t neighborX, size_t neighborY, char facing)
{
    //check if the neighbor is out of bounds, if so, we treat it as an obstacle
    if (neighborX >= s_MapWidth || neighborY >= s_MapHeight)
    {
        return TileType::Obstacle;
    }

    return getTileType(s_input_map[neighborY][neighborX], facing);
}

Neighbors getNeighborTypes(size_t x, size_t y)
{
    return Neighbors{
        getNeighborType(x, y - 1, 'S'),  //remark: x & y might be 0, but since its usigned, it will be a very large number so it will be out of bounds and treated as an obstacle
        getNeighborType(x, y + 1, 'N'),
        getNeighborType(x - 1, y, 'E'),
        getNeighborType(x + 1, y, 'W')
    };
}

void printMap()
{
    for (const auto& row : s_input_map)
    {
        std::cout << row << "\n";
    }
    std::cout << std::endl;
}

uint64_t calcMapScore()
{
    uint64_t score = 0;
    for (size_t y = 0; y < s_input_map.size(); ++y)
    {
        for (size_t x = 0; x < s_input_map[y].size(); ++x)
        {
            uint64_t basePrintTime;
            switch (s_input_map[y][x])
            {
            case '|':
                basePrintTime = 2;
                break;
            case '-':
                basePrintTime = 3;
                break;
            case 'F':
                basePrintTime = 5;
                break;
            case '7':
                basePrintTime = 7;
                break;
            case 'L':
                basePrintTime = 11;
                break;
            case 'J':
                basePrintTime = 13;
                break;
            case '#':
            case '.':
                continue;
            default:
                assert(false && "Unknown tile type");
                continue;
            }

            const uint64_t positionFactor = 1 + y + 1000 * x;
            score += basePrintTime * positionFactor;
        }
    }
    return score;
}

int main(int argc, char* argv[])
{
    if (!FileUtils::ReadWholeFile(kInputFile, s_input_map))
    {
        std::cout << "Failed to read input file:" << kInputFile << std::endl;
        return 1;
    }
    s_MapWidth = s_input_map[0].size();
    s_MapHeight = s_input_map.size();
    
    bool changed = true;

    while (changed)
    {
        changed = false; //todo: optimize, only check the neighbors of the changed tiles, but for now we just check the whole map each time, since the map is small enough that it doesn't matter
        //okay, lets start with the straight appraoch, iterate over the board check each position for a set of fixed rules depending on the four neighbors, then repeat until we have a stable state
        for (int row = 0; row < s_MapHeight; ++row)
        {
            for (int col = 0; col < s_MapWidth; ++col)
            {
                if (s_input_map[row][col] == '.')  //we only need to check empty fields
                {
                    Neighbors neighbors = getNeighborTypes(col, row);
                    char determinedTileType = neighbors.getDeterminedTileType();
                    if (determinedTileType != '?') //if we can determine the tile type based on the neighbors, we set it and mark that we have changed something
                    {
                        s_input_map[row][col] = determinedTileType;
                        changed = true;
                    }
                }        
            }
        }
    }
    
    printMap();
    std::cout << "Map score: " << calcMapScore() << " microseconds\n";
        
    return 0;
}
