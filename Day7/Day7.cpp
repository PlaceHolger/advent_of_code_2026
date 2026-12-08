#include <sstream>
#include <unordered_map>
#include <vector>
#include "../FileUtils.h"

//const char* kInputFile = "testinput.txt";
const char* kInputFile = "input.txt";

struct Pos
{
    int x = -1;
    int y = -1;
};

struct Coordinate;
static std::unordered_map<std::string, Coordinate> s_Cordinates;  //we will store all coordinates by name for easy access

struct Coordinate
{
    enum  eOperation
    {
        op_at,
        op_between,
        op_offset
    };
    
    const Pos& CalcAndGetPos()
    {
        switch (op) {
        case op_at:
            break; //nothing to calculate, we already have our pos, so we can just return it
        case op_between:
            {
                //we dont know yet our pos, but we can ask the other two coordinates for their pos, and then we can calculate our pos based on the two other coordinates
                const Pos& pos1 = s_Cordinates.at(reference1).CalcAndGetPos();
                const Pos& pos2 = s_Cordinates.at(reference2).CalcAndGetPos();
                pos.x = (pos1.x + pos2.x) / 2;
                pos.y = (pos1.y + pos2.y) / 2;
                //since we now know our pos, we can change our operation to 'at' so that we dont need to calculate it again next time
                op = op_at;                        
                break;  
            }
        case op_offset:
            //we dont know yet our pos, but we can ask the other coordinate for its pos, and then we can calculate our pos based on the other coordinate and the offset
            {
                const Pos& posRef = s_Cordinates.at(reference1).CalcAndGetPos();
                pos.x = posRef.x + pos.x;
                pos.y = posRef.y + pos.y;
                //since we now know our pos, we can change our operation to 'at' so that we dont need to calculate it again next time
                op = op_at;
                break;     
            }
        }
        return pos;
    }
    
    std::string name;
    Pos pos;
    eOperation op;
    
    std::string reference1; //for between and offset operations, we need to store the references to other coordinated
    std::string reference2; //for between operations, we need to store the second reference to another coordinate
};

int main(int argc, char* argv[])
{
    std::vector<std::string> input_map;
    if (!FileUtils::ReadWholeFile(kInputFile, input_map))
    {
        std::cout << "Failed to read input file:" << kInputFile << std::endl;
        return 1;
    }
    
    // A is at 10606,13707
    // B is +17,-161 from A
    // C is -91,+60 from D
    // E is at 10379,13888
    // G is +0,-0 from H
    // SHOVEL is between F and C
    // F is at 9960,13817
    // D is between E and B
    //input looks like this. so we can split it by space [0] is the name, [1] is not needed 'is', [2] is the operation (between, at, +, -)
    //based on the operation we can parse the rest of the line. if its 'at' we can just store the coordinates, if its 'between' we can store the two lights that it is between, and if its '+' or '-' we can store the offset from the other light
    std::string unused;
    std::istringstream iss;
    for (const std::string& line : input_map)
    {
        iss.clear();   // reset eof/fail flags from the previous line
        iss.str(line); // load the new line
        std::string name;
        std::string operation;
        iss >> name >> unused >> operation; //we can ignore the 'is' part, since we don't need it
        Coordinate coord;
        coord.name = name;
        if (operation == "at") //e.g.: A is at 10606,13707
        {
            coord.op = Coordinate::op_at;
            char comma;
            iss >> coord.pos.x >> comma >> coord.pos.y; //parse the coordinates
        }
        else if (operation == "between")  ///e.g.: D is between E and B
        {
            coord.op = Coordinate::op_between;
            iss >> coord.reference1 >> unused >> coord.reference2; //parse the two references (and we can ignore the 'and' part, since we don't need it)
        }
        else if (operation[0] == '+' || operation[0] == '-') //e.g.: B is +17,-161 from A
        {
            coord.op = Coordinate::op_offset;
            const auto commaPos = operation.find(',');
            coord.pos.x = std::stoi(operation.substr(0, commaPos));
            coord.pos.y = std::stoi(operation.substr(commaPos + 1));
            iss >> unused >> coord.reference1; //parse the reference (and we can ignore the 'from' part, since we don't need it)
        }
        s_Cordinates[name] = std::move(coord); //store the coordinate in the map
    }
    
    //now we can calculate the position of the SHOVEL coordinate, which will also calculate the positions of all other coordinates that are needed to calculate the position of the SHOVEL coordinate
    const Pos& shovelPos = s_Cordinates.at("SHOVEL").CalcAndGetPos();
    std::cout << "SHOVEL is at: " << shovelPos.x << "," << shovelPos.y << std::endl;
    
    // //part 2. not yet working, its not as simple as this, because this can create loops
    // //if we have a line like TBVPGS is -102,-17 from GQMHC, then this can also be used to calculate GQMHC from TBVPGS, since we can just invert the offset
    // //so lets iterate through all coordinates and check if we have references to coordinates that are not existing in the map, and if so, we can create a new coordinate with the inverted offset
    // for (const auto& pair : s_Cordinates)
    // {
    //     const Coordinate& coord = pair.second;
    //     if (coord.op == Coordinate::op_offset)
    //     {
    //         if (coord.name != "X" && s_Cordinates.find(coord.reference1) == s_Cordinates.end()) //if the reference coordinate does not exist, we can create a new coordinate with the inverted offset
    //         {
    //             Coordinate newCoord;
    //             newCoord.name = coord.reference1;
    //             newCoord.op = Coordinate::op_offset;
    //             newCoord.pos.x = -coord.pos.x;
    //             newCoord.pos.y = -coord.pos.y;
    //             newCoord.reference1 = coord.name;
    //             s_Cordinates[newCoord.name] = std::move(newCoord);
    //         }
    //     }
    // }
    //
    // const Pos& treasurePos = s_Cordinates.at("X").CalcAndGetPos();
    // std::cout << "TREASURE is at: " << treasurePos.x << "," << treasurePos.y << std::endl;
    
    return 0;
}
