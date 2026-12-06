#include <array>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "../FileUtils.h"

//const char* kInputFile = "testinput.txt";
const char* kInputFile = "input.txt";

constexpr bool IS_PART2 = true;

static std::unordered_map<int, std::vector<int>> lightConnections;  //we will store the connections for each light, up to 4 connections per light, remark if a->b, then b->a is also a connection, so we will need to add the reverse connection as well
static std::unordered_set<int> placed_light_connections; //we will store each light that we have already placed in the square

class LightSquare
{
public:
    LightSquare(int square_length) : square_length(square_length)
    {
        light_square.resize(square_length, std::vector<int>(square_length, -1));
    }
    
    void print()
    {
        for (const auto& row : light_square)
        {
            for (const auto& light_id : row)
            {
                printf("%4d ", light_id);
            }
            std::cout << "\n";
        }
    }

    int get_light(int row, int col) const
    {
        assert(row >= 0 && row < square_length && "row is out of range");
        assert(col >= 0 && col < square_length && "col is out of range");
        return light_square[row][col];
    }

    void set_light(int row, int col, int light_id)
    {
        assert(lightConnections.find(light_id) != lightConnections.end() && "light_id is not in the connection map");
        assert(light_square[row][col] == -1 && "light_square entry was already set");
    
        light_square[row][col] = light_id;
        placed_light_connections.insert(light_id);
    }
    
    //needed for part2
    void rotate90() 
    {
        std::vector<std::vector<int>> res(square_length, std::vector<int>(square_length));
        for (size_t r = 0; r < square_length; ++r)
            for (size_t c = 0; c < square_length; ++c)
                res[c][square_length - 1 - r] = light_square[r][c];
        light_square = std::move(res);
    }

    void flipHorizontal() 
    {
        for (auto& row : light_square)
            std::reverse(row.begin(), row.end());
    }
    
    bool checkIfOrientationIsCorrect() const
    {
        // The light with ID 1 goes at coordinates 47,30.
        // The light with ID 2 goes at coordinates 29,59.
        // The light with ID 3 goes at coordinates 56,35.
        // but seems like the grid does not start at 0,0 so we cannot directly check the cords, but we can check the delta between the cords.
                
        //we lookup coords for light 1,2,3
        std::pair<int, int> coords1 = getCoordinates(1);
        std::pair<int, int> coords2 = getCoordinates(2);
        std::pair<int, int> coords3 = getCoordinates(3);
        
        //we check the delta between the cords, if they match the expected delta, then we have the correct orientation
        int deltaX12 = coords2.first - coords1.first;
        int deltaY12 = coords2.second - coords1.second;
        int deltaX13 = coords3.first - coords1.first;
        int deltaY13 = coords3.second - coords1.second;
        
        constexpr int expectedDeltaX12 = 29 - 47;
        constexpr int expectedDeltaY12 = 59 - 30;
        constexpr int expectedDeltaX13 = 56 - 47;
        constexpr int expectedDeltaY13 = 35 - 30;
        
        return (deltaX12 == expectedDeltaX12 && deltaY12 == expectedDeltaY12 &&
                deltaX13 == expectedDeltaX13 && deltaY13 == expectedDeltaY13);
    }
    
    std::pair<int, int> getCoordinates(int light_id) const
    {
        for (int r = 0; r < square_length; ++r)
        {
            for (int c = 0; c < square_length; ++c)
            {
                if (light_square[r][c] == light_id)
                {
                    return {r, c};
                }
            }
        }
        return {-1, -1}; // not found
    }

private:
    std::vector<std::vector<int>> light_square;
    int square_length;
}; 


//light helpers
bool isCorner(int lightId)
{
    const auto& connectedLights = lightConnections[lightId];
    return connectedLights.size() == 2;
}
    
bool isEdge(int lightId)
{
    const auto& connectedLights = lightConnections[lightId];
    return connectedLights.size() == 3;
}

bool isInner(int lightId)
{
    const auto& connectedLights = lightConnections[lightId];
    return connectedLights.size() == 4;
}

bool isUnused(int lightId)
{
    return placed_light_connections.find(lightId) == placed_light_connections.end();
}

int main(int argc, char* argv[])
{
    std::vector<std::string> input_map;
    if (!FileUtils::ReadWholeFile(kInputFile, input_map))
    {
        std::cout << "Failed to read input file:" << kInputFile << std::endl;
        return 1;
    }
    
    //first we build up a map, with mapping from each light (id) to the up to 4 connected lights (ids)
    //the format we get is 1629-184,767,1421,445, this would mean that light 1629 is connected to lights 184, 767, 1421 and 445
    std::istringstream iss;
    for (const std::string& line : input_map)
    {
        iss.clear();   // reset eof/fail flags from the previous line
        iss.str(line); // load the new line

        int lightId = 0;
        char sep = 0;
        if (!(iss >> lightId >> sep) || sep != '-')
        {
            std::cerr << "Invalid input line: " << line << std::endl;
            return 1; // or 'continue;' if you want to keep checking the rest
        }

        int neighbor = 0;
        while (iss >> neighbor)
        {
            lightConnections[lightId].push_back(neighbor);
            lightConnections[neighbor].push_back(lightId);  // beware: the ids are not continuously...
            if (iss >> sep && sep != ',')
            {
                std::cerr << "Expected ',' in line: " << line << std::endl;
                return 1;
            }
        }
    }    
    
    //now we have a map of all the lights and their connections, now we search for any corner, and then we can hopefully build up the whole square from there, since the corners are the only lights that have 2 connections, and the edges have 3 connections, and the inner lights have 4 connections
    //so first we find a corner light, which is a light that has 2 connections
    int corner_light_id = -1;
    for (const auto& pair : lightConnections)
    {
        if (pair.second.size() == 2) //this is a corner light, since it has 2 connections
        {
            corner_light_id = pair.first;
            break;
        }
    }
    
    //the square length can be calucalutaed based on the number of lights, since the square is a perfect square, so the length of one side is the square root of the total number of lights
    const int square_length = static_cast<int>(std::sqrt(lightConnections.size()));
    //we now allocate a 2d array that we will starting from our corner light, and then we will fill in the rest of the square based on the connections, since we know that the lights are connected in a grid pattern, so we can use the connections to find the next light in the square
    LightSquare lightSquare(square_length);
    lightSquare.set_light(0, 0, corner_light_id); //we place the corner light in the top left corner of the square, and then we will fill in the rest
    //and we add the down and right nieghbors as well, since these are special
    lightSquare.set_light(0, 1, lightConnections[corner_light_id].back());
    lightSquare.set_light(1, 0, lightConnections[corner_light_id].front());
    
    //starting from the corner, we will now iterate over the connected lights and write it to the grid, and mark the placed lights as used (so we don't place them again)
    //for the first corner, we dont not the rotation, but also does not matter, it would just rotate the square. so one nieghbor right, and one neighbor down
    //then we first finish the first row, write the next edge or corner neightbor to the right, and the second (unused) connection to the down
    //for the next row, its easier, since the first light is already placed, and for the next light, in the square with 4 connections, we already know the LEFT, the UP and the RIGHT neighbour, so just the below one is unused and needs to be set
    
    //do the first row
    int row = 0;
    for (int col = 1; col < square_length; ++col)
    {
        int current_light_id = lightSquare.get_light(row, col);
        const auto& connectedLights = lightConnections[current_light_id];
        for (int neighbor : connectedLights)
        {
            if (!isUnused(neighbor)) continue;

            if (col < square_length - 1 && !isInner(neighbor))  //if we are not corner and the neighbor is an edge, then it must be the right neighbor
                lightSquare.set_light(row, col + 1, neighbor);
            else //else its the down neighbor (no top neightbor since we are in the first row, and left neighbor is already placed)
                lightSquare.set_light(row + 1, col, neighbor);
        }
    }

   //now for the next rows its easier, since most of the neighbors are already placed, so we just need to find the one that is not placed yet, and place it below the current light
    for (row = 1; row < square_length -1; ++row)
    {
        for (int col = 0; col < square_length; ++col)
        {
            int current_light_id = lightSquare.get_light(row, col);
            const auto& connectedLights = lightConnections[current_light_id];
            for (int neighbor : connectedLights)
            {
                if (isUnused(neighbor))
                {
                    lightSquare.set_light(row+1, col, neighbor); //place the neighbor below the current light, since we are iterating over the square in order, we will always place the next light below the current light
                }
            }
        }
    }
    
    // //sanity check, are all lights placed in the square, and are all lights used
    // if (placed_light_connections.size() != lightConnections.size())
    // {
    //     std::cerr << "Not all lights are placed in the square, placed: " << placed_light_connections.size() << ", total: " << lightConnections.size() << std::endl; 
    //     return 1;
    // }
    
    lightSquare.print();
    
    if (IS_PART2 && square_length > 40) //part2 does not work with testdata
    {
        bool found = false;
        for (int flip = 0; flip < 2 && !found; ++flip)  //we rotate up to 4 times, then we flip the square and rotate up to 4 times again, so we have 8 orientations in total, and we check if the orientation is correct based on the coordinates of light 1,2,3
        {
            for (int rot = 0; rot < 4; ++rot)
            {
                if (lightSquare.checkIfOrientationIsCorrect())
                {
                    found = true;
                    break;
                }
                lightSquare.rotate90();
            }
            if (!found)
            {
                lightSquare.flipHorizontal();
            }
        }
        
        //now we have the correct orientation, and we can print the the coordinates of light with id 2026
        //damn it... its still not correct, because we need this random offset of the grid. but if we catch light1, and compare the coordinates of light1 with the expected coordinates, we can calculate the offset and apply it to the coordinates of light2026
        std::pair<int, int> light1_coords = lightSquare.getCoordinates(1);
        std::pair<int, int> expected_light1_coords = {47, 30};
        int offsetX = expected_light1_coords.first - light1_coords.first;
        int offsetY = expected_light1_coords.second - light1_coords.second;
        std::pair<int, int> coordinates_of_2026 = lightSquare.getCoordinates(2026);
        coordinates_of_2026.first += offsetX;
        coordinates_of_2026.second += offsetY;
        std::cout << "Coordinates of light 2026: (" << coordinates_of_2026.first << ", " << coordinates_of_2026.second << ")" << std::endl;
    }
    else
    {
        // now we have the whole square and can print the middle one (lets assume its always odd, since the square is a perfect square, and the number of lights is always odd)
        int middle_light_id = lightSquare.get_light(square_length/2, square_length/2);
        std::cout << "Middle light id: " << middle_light_id << std::endl;
    }
    
    return 0;
}
