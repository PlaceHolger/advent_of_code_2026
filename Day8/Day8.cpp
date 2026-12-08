
#include <cstdint>
#include <iostream>
#include <string>

//test data
// const std::string seed = "abcde";
// const int password_start = 60;
// const int password_length = 8;

//real data
const std::string seed = "kpscdgjf";
constexpr int password_start = 1449;
constexpr int password_length = 16;

int main(int argc, char* argv[])
{
    std::string current_value = seed;  //Start value
    current_value.reserve(password_length + password_start);
    int step = 1;
    
    while (current_value.length() < password_length + password_start) //We do steps until we reached the password length
    {
        //On each step N (starting with N=1), find the N letters that start from the Nth letter in the string, and copy those letters in the reverse order to the end of the string. So, step 1 would use just the first letter of the string, step 2 would use the 2 letters starting with the 2nd letter in the string, step 3 would use the 3 letters starting with the 3rd letter in the string, and so on.
        //example:
        // Step 1:
        // abcde
        // ^    v
        // abcdea
        //
        // Step 2:
        // abcdea
        //  ^^   vv
        // abcdeacb
        //
        // Step 3:
        // abcdeacb
        //   ^^^   vvv
        // abcdeacbedc
        
        // part1, copy the steps-amount letters in reverse order to the end of the string
        const size_t copy_start = step - 1; //the first letter to copy is the Nth letter
        const size_t copy_end = copy_start + step; //the last letter start + the amount of letters to copy (which is step)
        for (size_t i = copy_end; i > copy_start; --i) //we copy the letters in reverse order, so we start at the end and go to the start
        {
            const char letter_to_copy = current_value[i - 1]; //we need to subtract 1 from the index, since the end index is exclusive
            current_value += letter_to_copy; //append the letter to the end of the string
        }
        ++step;
    }
    
    std::cout << current_value.substr(password_start-1, password_length) << std::endl;


    return 0;
}
