#include "Input.h"
#include <iostream>
#include <stdexcept>

int Input::GetNumber(const std::string& prompt, int min, int max)
{
    std::string line;

    while (true)
    {
        std::cout << prompt;
        if (!std::getline(std::cin, line))
        {
            throw std::runtime_error("Input stream closed.");
        }

        try
        {
            std::size_t used = 0;
            int number = std::stoi(line, &used);

            if (line.find_first_not_of(" \t\r", used) != std::string::npos)
            {
                std::cout << "Please enter a whole number.\n";
                continue;
            }

            if (number < min || number > max)
            {
                std::cout << "Please enter a number from "
                    << min << " to " << max << ".\n";
                continue;
            }

            return number;
        }
        catch (const std::invalid_argument&)
        {
            std::cout << "Please enter a whole number.\n";
        }
        catch (const std::out_of_range&)
        {
            std::cout << "That number is too large or too small.\n";
        }
    }
}