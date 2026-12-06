#include <assert.h>
#include <iostream>
#include <ostream>
#include <set>
#include <string>
#include <unordered_set>

//available commands: (the buttons that can be pressed on the fancy microwave)
//std::vector<std::string> input_possible_actions = {"[9]", "[*9]", "[/2]", "[1->9]", "[oct]", "[bksp]"}; //testdata
std::vector<std::string> input_possible_actions = {"[*6]", "[4]", "[oct]", "[7]", "[bksp]", "[*9]", "[1->9]", "[/2]", "[0->9]"}; //realdata

//explanation of the commands: (A = 0-9, B = 0-9)
// [A]: When pressed, appends A to the displayed value. (If the displayed value was 0, it is replaced with A instead.) So, if the screen currently shows 0, pushing [3] once would change the value to 3, and pushing it a second time would change the value to 33.
// [*A]: When pressed, multiplies the displayed value by A. If the screen currently shows 0, pushing [*11] once would leave the value as 0; if the screen currently shows 123, pushing [*11] would change the value to 1353.
// [/A]: When pressed, divides the displayed value by A, rounded down. If the screen currently shows 118, pushing [/7] would change the value to 16; pushing [/7] again would change the value to 2.
// [A->B]: When pressed, replaces all instances of A in the displayed value with B. If the screen currently shows 101, pushing [1->8] would change the value to 808. If the screen currently shows 0, pushing [0->8] would change the value to 8.
// [oct]: When pressed, replaces the displayed value with the digits of its octal representation. If the screen currently shows 123, pushing [oct] would change the value to 173; pushing [oct] a second time would change the value to 255.
// [bksp]: When pressed, removes the rightmost digit of the displayed value. (If the displayed value only had one digit, the value becomes 0 instead.) If the screen currently shows 26, pushing [bksp] would change the value to 2; pushing [bksp] a second time would change the value to 0, and pushing [bksp] again would leave the value as 0.

constexpr bool IS_PART2 = true; //for part 2 we allow unlimited button presses, but only results with 4 digits or less.

enum eOperation
{
    op_append,
    op_multiply,
    op_divide,
    op_replace,
    op_octal,
    op_backspace
};

int press_button(eOperation operation, int current_value, int A = 0, int B = 0)
{
    switch (operation)
    {
    case op_append:
        if (current_value == 0)
            return A;
        return current_value * 10 + A;
    case op_multiply:
        return current_value * A;
    case op_divide:
        return current_value / A;
    case op_replace:
        {
            if (current_value == 0)
                return (A == 0) ? B : 0;

            int result = 0;
            int position = 1;

            while (current_value > 0)
            {
                int digit = current_value % 10;
                if (digit == A)
                    digit = B;
                result += digit * position;
                current_value /= 10;
                position *= 10;
            }
            return result;
        }
    case op_octal:
        {
            int result = 0;
            int position = 1;

            while (current_value > 0)
            {
                result += (current_value % 8) * position;
                current_value /= 8;
                position *= 10;
            }

            return result;
        }
    case op_backspace:
        return current_value / 10; //remove the rightmost digit
    default:
        std::cerr << "Unknown operation" << std::endl;
        return current_value; //no operation
    }
};

struct Action
{
    eOperation operation;
    int A;
    int B;
    Action() : operation(op_append), A(0), B(0) {}
};

Action parseAction(const std::string& action_str)
{
    Action action;
    //brackets are already removed from the string, so we can just check the first character to determine the operation
    if (action_str == "oct")
    {
        action.operation = op_octal;
    }
    else if (action_str == "bksp")
    {
        action.operation = op_backspace;
    }
    else if (action_str[0] == '*')
    {
        action.operation = op_multiply;
        action.A = std::stoi(action_str.substr(1));
    }
    else if (action_str[0] == '/')
    {
        action.operation = op_divide;
        action.A = std::stoi(action_str.substr(1));
    }
    else if (action_str.find("->") != std::string::npos)
    {
        size_t arrow_pos = action_str.find("->");
        action.operation = op_replace;
        action.A = std::stoi(action_str.substr(0, arrow_pos));
        action.B = std::stoi(action_str.substr(arrow_pos + 2));
    }
    else //just a number, so we append it to the current value
    {
        assert(action_str.size() == 1 && "Invalid action string");
        action.operation = op_append;
        action.A = std::stoi(action_str);
    }
    return action;
}

int main(int argc, char* argv[])
{
    //we will iterate through all the possible combinations of 3 button presses, and calculate the result for each combination, so sounds like a classic graph traversal problem, lets use bfs for that
    //we start with the initial value of 0, and for each button press, we will calculate the new value and add it to the queue of values to process, until we have processed all possible combinations of 3 button presses
    
    std::unordered_set<int> results{0}; //we start with the initial value of 0, and we will store all the unique results in this set
    std::vector<Action> actions;
    //iterate through the possible actions and parse them into Action structs
    for (const auto& action_str : input_possible_actions)
    {
        Action action = parseAction(action_str.substr(1, action_str.size() - 2));
        actions.push_back(action);
    }
    
    if (!IS_PART2)
    { 
        constexpr int num_button_presses = 3;
        
        for (int press = 0; press < num_button_presses; ++press)
        {
            std::unordered_set<int> next;

            for (int value : results)
            {
                for (const auto& action : actions)
                {
                    next.insert(press_button(action.operation, value, action.A, action.B));
                }
            }

            results = std::move(next);
        }
        
        // std::cout << "Unique results: ";
        // //sort by using a set, since we want to print the results in ascending order (only for better readability, not required for the solution)
        // std::set<int> sorted_results(results.begin(), results.end());
        // for (const int result : sorted_results)
        // {
        //     std::cout << result << ", ";
        // }
    }
    else
    {
        //mostly the same as part 1, but we will allow unlimited button presses, but only results with 4 digits or less.
        bool changed = true;
        while (changed)
        {
            std::unordered_set<int> next;

            for (int value : results)
            {
                for (const auto& action : actions)
                {
                    int new_value = press_button(action.operation, value, action.A, action.B);
                    if (new_value <= 9999) //only allow results with 4 digits or less
                        next.insert(new_value);
                }
            }

            changed = (next.size() != results.size());
            results = std::move(next);
        }
    }
    
    uint64_t sumOfResults = 0;   
    for (const int result : results)
    {
        sumOfResults += result;
    }
   
    std::cout << "\nSum of unique results: " << sumOfResults << ". Num of unique results: " << results.size() << std::endl;
    
    return 0;
}
