// Exceptions.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <exception>
#include <stdexcept>

// Custom exception from std::exception.
class ApplicationLogicException : public std::exception
{
public:
    const char* what() const noexcept override
    {
        return "The application could not continue after the operation failed.";
    }
};

bool do_even_more_custom_application_logic()
{
    // Throw a standard exception when Custom Application Logic processing fails.
    throw std::runtime_error("The requested operation could not be completed.");

    std::cout << "Running Even More Custom Application Logic." << std::endl;

    return true;
}

void do_custom_application_logic()
{
    //  Wrap the call to do_even_more_custom_application_logic()
    //  with an exception handler that catches std::exception, displays
    //  a message and the exception.what(), then continues processing
    std::cout << "Running Custom Application Logic." << std::endl;

    try
    {
        if (do_even_more_custom_application_logic())
        {
            std::cout << "Even More Custom Application Logic Succeeded." << std::endl;
        }
    }
    catch (const std::exception& exception)
    {
        // Display the error message and allow the function to continue.
        std::cout << "Application error: "
            << exception.what() << std::endl;
    }

    // Throw the custom exception so it can be handled in main.
    throw ApplicationLogicException();

    std::cout << "Leaving Custom Application Logic." << std::endl;

}

float divide(float num, float den)
{
    if (den == 0.0f)
    {
        // Throw a standard exception because division by zero is invalid. mathematically undefinined.
        throw std::invalid_argument("The denominator cannot be zero.");
    }

    return num / den;
}

void do_division() noexcept
{
    //  Exception handler to capture ONLY the exception thrown
    //  by divide.

    float numerator = 10.0f;
    float denominator = 0;

    try
    {
        auto result = divide(numerator, denominator);

        std::cout << "divide(" << numerator << ", " << denominator
            << ") = " << result << std::endl;
    }
    catch (const std::invalid_argument& exception)
    {
        // Catch only the type of exception thrown by divide().
        std::cout << "Division error: "
            << exception.what() << std::endl;
    }
}

int main()
{
    try
    {
        std::cout << "Exceptions Tests!" << std::endl;

        // Run application functions inside the main exception handler.
        do_division();
        do_custom_application_logic();
    }
    catch (const ApplicationLogicException& exception)
    {
        // Catch the custom exception before the general standard exception.
        std::cout << "Application logic error: "
            << exception.what() << std::endl;
    }
    catch (const std::exception& exception)
    {
        // Catch any other exception derived from std::exception.
        std::cout << "Unexpected application error: "
            << exception.what() << std::endl;
    }
    catch (...)
    {
        // Prevent an unknown exception from terminating the application abruptly.
        std::cout << "An unknown unexpected error occurred."  << std::endl;
    }

    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu