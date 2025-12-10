#pragma once
#include <iostream>
#include <string>

namespace Debug
{
    const std::string ERROR = "\033[0;31m";
    const std::string WARNING = "\033[0;33m";
    const std::string MESSAGE = "\033[0;32m";
    const std::string RESET = "\033[0m";

    inline void OutputMessage(const std::string& color, const std::string& msg)
    {
        std::cout << color
                  << "================================== "
                  << msg
                  << " =================================="
                  << RESET << std::endl;
    }
}
