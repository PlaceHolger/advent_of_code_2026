#include <array>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "../FileUtils.h"

#ifdef _WIN32
#include <windows.h>
#endif

//const char* kInputFile = "debuginput.txt";
//const char* kInputFile = "debuginput2.txt";
const char* kInputFile = "input.txt";

struct Pos
{
    int x = 0;
    int y = 0;

    Pos operator+(Pos o) const { return {x + o.x, y + o.y}; }
    bool operator==(Pos o) const { return x == o.x && y == o.y; }
    bool operator!=(Pos o) const { return !(*this == o); }
};

struct Candidates
{
    char items[6];
    int count = 0;
};

// Flat 1D grid so copying the grid during backtracking is a single memcpy.
class Grid
{
    public:

    Grid() = default;
    explicit Grid(const std::vector<std::string>& lines)
        : w(lines.empty() ? 0 : static_cast<int>(lines[0].size()))
        , h(static_cast<int>(lines.size()))
    {
        cells.reserve(w * h);
        for (const auto& line : lines)
            cells += line;
    }

    int width() const  { return w; }
    int height() const { return h; }

    bool inBounds(Pos p) const
    {
        return p.x >= 0 && p.y >= 0 && p.x < w && p.y < h;
    }

    char& at(Pos p)       { return cells[p.y * w + p.x]; }
    char  at(Pos p) const { return cells[p.y * w + p.x]; }

    // Safe bounds-checked comparison (returns false if out of bounds).
    bool is(Pos p, char c) const
    {
        return inBounds(p) && at(p) == c;
    }

    void print() const
    {
        constexpr const char* kBlue  = "\033[94m";
        constexpr const char* kGray  = "\033[90m";
        constexpr const char* kReset = "\033[0m";

        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                char c = at({x, y});
                switch (c)
                {
                case '|': std::cout << kBlue << "\xE2\x94\x82"; break; // │
                case '-': std::cout << kBlue << "\xE2\x94\x80"; break; // ─
                case 'F': std::cout << kBlue << "\xE2\x94\x8C"; break; // ┌
                case '7': std::cout << kBlue << "\xE2\x94\x90"; break; // ┐
                case 'L': std::cout << kBlue << "\xE2\x94\x94"; break; // └
                case 'J': std::cout << kBlue << "\xE2\x94\x98"; break; // ┘
                case '.': std::cout << kGray << '.';            break;
                default:  std::cout << kReset << c;             break; // '#'
                }
            }
            std::cout << kReset << "\n";
        }
        std::cout << std::endl;
    }
    
    private:
    std::string cells;
    int w = 0;
    int h = 0;
};

// Bit flags for the 4 connection sides of a pipe tile.
enum Dir { UP = 1, DOWN = 2, LEFT = 4, RIGHT = 8 };

// Returns a 4-bit mask of which sides a pipe connects to (e.g. 'F' -> DOWN | RIGHT).
// Returns 0 for non-pipe tiles ('.', '#').
int pipeMask(char tile)
{
    switch (tile)
    {
    case '|': return UP | DOWN;
    case '-': return LEFT | RIGHT;
    case 'F': return DOWN | RIGHT;
    case '7': return DOWN | LEFT;
    case 'L': return UP | RIGHT;
    case 'J': return UP | LEFT;
    default:  return 0;
    }
}

// Returns the two exit directions of a pipe tile (e.g. 'F' -> DOWN, RIGHT).
std::array<Pos, 2> getPipeExits(char tile)
{
    switch (tile)
    {
    case '|': return {{{ 0, -1}, { 0,  1}}};
    case '-': return {{{-1,  0}, { 1,  0}}};
    case 'F': return {{{ 0,  1}, { 1,  0}}};
    case '7': return {{{ 0,  1}, {-1,  0}}};
    case 'L': return {{{ 0, -1}, { 1,  0}}};
    case 'J': return {{{ 0, -1}, {-1,  0}}};
    default:
        assert(false && "Expected a pipe tile");
        return {{{0, 0}, {0, 0}}};
    }
}

// Returns all pipe shapes compatible with the 4 neighbors around pos.
Candidates getValidCandidates(const Grid& grid, Pos pos)
{
    struct NeighborCheck { Pos offset; Dir dir; Dir opposite; };
    constexpr NeighborCheck kChecks[4] = {
        {{ 0, -1}, UP,    DOWN},
        {{ 0,  1}, DOWN,  UP},
        {{-1,  0}, LEFT,  RIGHT},
        {{ 1,  0}, RIGHT, LEFT},
    };

    int required = 0;  // Sides we MUST connect to (neighbor already points at us)
    int forbidden = 0; // Sides we CANNOT connect to (wall, '#', or neighbor facing away)

    for (const auto& check : kChecks)
    {
        Pos n = pos + check.offset;
        if (!grid.inBounds(n) || grid.is(n, '#'))
        {
            forbidden |= check.dir;
        }
        else if (!grid.is(n, '.'))
        {
            if (pipeMask(grid.at(n)) & check.opposite)
                required |= check.dir;
            else
                forbidden |= check.dir;
        }
    }

    Candidates result;
    for (char c : {'|', '-', 'F', '7', 'L', 'J'})
    {
        int mask = pipeMask(c);
        if ((mask & required) == required && (mask & forbidden) == 0)
            result.items[result.count++] = c;
    }
    return result;
}

// Walks in one direction from a newly placed tile.
// Returns true if it closes a loop that doesn't include every trace tile.
bool closesPrematureLoop(const Grid& grid, Pos start, size_t totalTraceTiles)
{
    Pos prev = start;
    Pos cur = start + getPipeExits(grid.at(start))[0];
    size_t steps = 1;

    while (cur != start)
    {
        if (!grid.inBounds(cur) || grid.is(cur, '.') || grid.is(cur, '#'))
            return false;

        auto exits = getPipeExits(grid.at(cur));
        Pos next = (cur + exits[0] == prev) ? (cur + exits[1]) : (cur + exits[0]);

        prev = cur;
        cur = next;
        ++steps;
    }

    return steps < totalTraceTiles;
}

// Processes a dirty-queue of '.' tiles, filling any that have only 1 valid shape left.
// Returns false if a contradiction or premature sub-loop occurs.
bool fillForcedTiles(Grid& grid, std::vector<Pos> queue, size_t totalTraceTiles)
{
    constexpr Pos kOffsets[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

    while (!queue.empty())
    {
        Pos pos = queue.back();
        queue.pop_back();
        if (!grid.is(pos, '.'))
            continue;

        Candidates cands = getValidCandidates(grid, pos);
        if (cands.count == 0)
            return false;

        if (cands.count == 1)
        {
            grid.at(pos) = cands.items[0];
            if (closesPrematureLoop(grid, pos, totalTraceTiles))
                return false;

            for (Pos d : kOffsets)
                if (grid.is(pos + d, '.'))
                    queue.push_back(pos + d);
        }
    }
    return true;
}

// Backtracking solver for Part 2:
// 1. Pick the remaining '.' tile with the fewest options.
// 2. Try each option and propagate forced tiles from its neighbors.
bool solvePart2(Grid& grid, size_t totalTraceTiles)
{
    constexpr Pos kOffsets[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};

    Pos bestPos = {-1, -1};
    Candidates bestCands;

    for (int y = 0; y < grid.height(); ++y)
    {
        for (int x = 0; x < grid.width(); ++x)
        {
            Pos pos{x, y};
            if (!grid.is(pos, '.'))
                continue;

            Candidates cands = getValidCandidates(grid, pos);
            if (cands.count == 0)
                return false;

            if (bestPos.x == -1 || cands.count < bestCands.count)
            {
                bestPos = pos;
                bestCands = cands;
                if (bestCands.count == 2)
                    break;
            }
        }
        if (bestPos.x != -1 && bestCands.count == 2)
            break;
    }

    if (bestPos.x == -1)
        return true;

    std::vector<Pos> neighborQueue;
    neighborQueue.reserve(4);
    for (Pos d : kOffsets)
        if (grid.is(bestPos + d, '.'))
            neighborQueue.push_back(bestPos + d);

    for (int i = 0; i < bestCands.count; ++i)
    {
        Grid next = grid;
        next.at(bestPos) = bestCands.items[i];

        if (fillForcedTiles(next, neighborQueue, totalTraceTiles) &&
            solvePart2(next, totalTraceTiles))
        {
            grid = std::move(next);
            return true;
        }
    }

    return false;
}

uint64_t calcMapScore(const Grid& grid)
{
    uint64_t score = 0;
    for (int y = 0; y < grid.height(); ++y)
    {
        for (int x = 0; x < grid.width(); ++x)
        {
            uint64_t basePrintTime = 0;
            switch (grid.at({x, y}))
            {
            case '|': basePrintTime = 2;  break;
            case '-': basePrintTime = 3;  break;
            case 'F': basePrintTime = 5;  break;
            case '7': basePrintTime = 7;  break;
            case 'L': basePrintTime = 11; break;
            case 'J': basePrintTime = 13; break;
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
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::vector<std::string> lines;
    if (!FileUtils::ReadWholeFile(kInputFile, lines))
    {
        std::cout << "Failed to read input file: " << kInputFile << std::endl;
        return 1;
    }

    //convert input into a grid that can be easier copied and manipulated during backtracking
    Grid grid(lines);

    size_t totalTraceTiles = 0;
    std::vector<Pos> allEmpty;
    for (int y = 0; y < grid.height(); ++y)
    {
        for (int x = 0; x < grid.width(); ++x)
        {
            char c = grid.at({x, y});
            if (c != '#') ++totalTraceTiles;
            if (c == '.') allEmpty.push_back({x, y});
        }
    }

    // Part 1
    fillForcedTiles(grid, allEmpty, totalTraceTiles);
    grid.print();
    std::cout << "Part 1 score: " << calcMapScore(grid) << " microseconds\n\n";

    // Part 2
    if (solvePart2(grid, totalTraceTiles))
    {
        grid.print();
        std::cout << "Part 2 score: " << calcMapScore(grid) << " microseconds\n";
    }
    else
    {
        std::cout << "No valid single-loop solution found.\n";
    }

    return 0;
}