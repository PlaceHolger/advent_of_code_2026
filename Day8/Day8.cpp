
#include <cstdint>
#include <cmath>
#include <iostream>
#include <string>

//test data
// const std::string seed = "abcde";
// constexpr int password_start = 60;
// constexpr int password_length = 8;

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
    
    std::cout << "Part 1: " << current_value.substr(password_start-1, password_length) << std::endl;
    
    // part2: the string is far too big to build, so we trace each wanted (1-based) position backwards until it lands in the seed.
    // Step N appends N letters, so after step N the length is seed + N*(N+1)/2.
    // The k-th letter appended in step N is a copy of position 2N - k.
    // Return the character at a 1-based position without building the full string.
    const auto char_at = [](uint64_t pos) -> char
    {
        const uint64_t seed_len = seed.length(); // Positions within the seed need no lookup.
        while (pos > seed_len)
        {
            const uint64_t added = pos - seed_len; // Count appended characters up to this position.
            const uint64_t step = static_cast<uint64_t>(
                std::ceil((std::sqrt(1.0 + 8.0 * added) - 1.0) / 2.0)); // Invert the triangular-number formula.
            const uint64_t offset = added - (step - 1) * step / 2; // Find its index within this step's block.
            pos = 2 * step - offset; // Jump to the earlier position this character was copied from.
        }
        return seed[pos - 1]; // Convert the 1-based position to a string index.
    };
    
    const uint64_t password_start2 = 100000000000000ull + password_start; // Apply the part-two start offset.
    std::string password2;
    for (int i = 0; i < password_length; ++i)
        password2 += char_at(password_start2 + i); // Resolve each password character independently.
    std::cout << "Part 2: " << password2 << std::endl;


    return 0;
}
