// BufferOverflow.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iomanip>
#include <iostream>
#include <limits>

int main()
{
    std::cout << "Buffer Overflow Example" << std::endl;

    const std::string account_number = "CharlieBrown42";
    char user_input[20];
    std::cout << "Enter a value: ";

    // Limit input to the size of the character array to prevent writing past the buffer.
    std::cin.width(20);
    std::cin >> user_input;
    if (std::cin.peek() != '\n')
    {
        std::cout << "Error: You entered too many characters. Maximum allowed is 19 characters." << std::endl;

        // Remove the remaining characters from the input buffer.
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // End the program because the entered value is invalid.
        return 1;
    }

    std::cout << "You entered: " << user_input << std::endl;
    std::cout << "Account Number = " << account_number << std::endl;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu
