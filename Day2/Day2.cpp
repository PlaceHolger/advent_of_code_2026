
#include <cstring>
#include <iostream>
constexpr char letters[] = "roygbv";

constexpr bool IS_PART2 = true;  //remove for part 1

//constexpr char input[] = "obbvb";  //test1 -> should be 16
//constexpr char input[] = "roygbv";  //test2 -> should be 11
//constexpr char input[] = "vbgyor";  //test3 -> should be 30
//constexpr char input[] = "vvvvvv";  //test4 -> should be 35
//constexpr char input[] = "rybryb";  //optimized path should be "rryybb" -> should be 32
//constexpr char input[] = "roygbvroygbvroygbv";  //optimized path should be "?" -> should be 103
constexpr char input[] = "vgovogorroggbbgoobovbrgbvggrbvoggbvorbvbvovvovorogbrvrvrogggogoggvggrgrrbgogbborbbgbbrbrorgvgrvgbggrrbrrvvggovogvgrborbobrbogovroogvggrgrorbrovrogroggbvgggbgoorrrbrvogvbvvoooogrvvvbbvggoroggrvbogrrvorvbrbovbgvborogrgrbgbggrrrrvvrrbgorgborbvgrvrrogrggrrggrbbbbvovrorrrrvbvorgrvogbvgoorbvggggrogobvbgvgvoogrgvoggbbvogogbrgggvbvovvvbvrogorvbrbrrrrvovggrrvogoggrovvgggggbrbbbvbvgbogobbvrgvobvbgvbbvvgorvgrgogoobgvrvbvggorrrogrrbgbvgooggggoogogbgrrvoorrvgvbrgorgggbgvgovrrvrbgvgrrrvgogrvrgobggvbrgbgrvoggggovogorovvvorrgrorvorbvvrrgbbrgbrggbvggbbrorggboggvrobvbrgoorgvgrrbrovgrgbrgrobbgvvgbbooogovogvgovrbrogvrrvoborggvrvrvvrrgvvggvgbvogggrvgoogvrgrvrroggbrgvgbgorbgorrgbbvgbbbgovrvvgorrbvgvbvovvoovvgvgggbooovrvrrrgogbbogbgogrbrbbgrvbbrbvbgvrbgobgrobgggggorgggrrgoggrgrgvrrbgbobggbvrbrbggrogrborvvvbrbbrogrrggrovgrgvovgvorrrogobgogrvogvrgrgvovrgvgrrrrgobgvrvrbbgrgoorgrgbggrrobbgborbogbbvrvobgbbggbggogorrgoovoggobgggvvovbrogggvbgogobobgvbgbgogrvvbrgvrgrgbovbogrobogbogoogorbrgbrrbrrgroogggrbbggrbbggvborgroogrvrgvovvvooobbggrogvobogvgobooogoooggrogooggvvborogrgbbooorgvgovb";

//we want to store the cost of each letter to reach each other letter in a 2D array
//so the letters are always in the same order and there are only 6 letters used: roygbv, r->i = 1, r->o = 2, r->y = 3... r->r = 6 (the next r in the always same sequence of letters)
//for easier lookup, we will use the index of the letter in the string "roygbv" as the index in the array
int cost[6][6] = { 
            { 6, 1, 2, 3, 4, 5 }, // r
            { 5, 6, 1, 2, 3, 4 }, // o
            { 4, 5, 6, 1, 2, 3 }, // y
            { 3, 4, 5, 6, 1, 2 }, // g
            { 2, 3, 4, 5, 6, 1 }, // b
            { 1, 2, 3, 4, 5, 6 } }; // v

static int letterIndex(const char c) // probably there is a better way to do this, but this is simple and works for now
{
    switch (c)
    {
    case 'r': return 0;
    case 'o': return 1;
    case 'y': return 2;
    case 'g': return 3;
    case 'b': return 4;
    case 'v': return 5;
    default:  return -1;
    }
}

//part2
std::string optimized_path(const char* p_input, size_t inputLength)
{
    //we are trying to get the path that takes the most steps to complete
    //we always start at 'r', the longest away next waypoint is again 'r' if that is still in the input, otherwise we take the next longest away waypoint that is still in the input which would be 'v', then 'b', then 'g', then 'y', then 'o'
    //actually we can just sort the input string, since the letters are always in the same order and we always use up all the furthest away next waypoints first, the result will always be the same for the same input string
    //the result will always be the format (x times)r,(y times)v,(z times)b,(a times)g,(b times)y,(c times)o, where x,y,z,a,b,c are the number of times each letter appears in the input string (example vrvbvg -> rvvvbg)
    int count[6] = { 0 }; // we will store the counts of each letter in the input string
    for (size_t i = 0; i < inputLength; ++i)
    {
        const int index = letterIndex(p_input[i]);
        if (index != -1)
        {
            count[index]++;
        }
    }
    std::string result; 
    result.reserve(inputLength); //reserve the size of the input string to avoid reallocations
    //add first all the 'r', then in reverse order all the other letters, since the longest away next waypoint is always the last letter in the sorted string
    result.append(count[0], letters[0]);
    for (int i = 5; i > 0; --i)
    {
        result.append(count[i], letters[i]);
    }
    return result;
}

int main(int argc, char* argv[])
{
    int totalCost = 0;
    constexpr auto strLen = std::size(input) - 1;

    const std::string usedInput = IS_PART2 ? optimized_path(input, strLen) : input;
    
    int currentField = letterIndex('r'); //we start at the first letter in the sequence, which is r
    
    for (size_t i = 0; i < strLen; ++i)
    {
        const int next_waypoint = letterIndex(usedInput[i]);
        int costOfMove = cost[currentField][next_waypoint];
        //std::cout << "cost to move from " << letters[currentField] << " to " << usedInput[i] << " is " << costOfMove << "\n";
        totalCost += costOfMove;
        currentField = next_waypoint;
    }
    std::cout << totalCost << std::endl;
        
    return 0;
}
