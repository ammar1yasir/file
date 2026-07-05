#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <limits>
#include <algorithm>

namespace Utils {
    // ANSI color codes
    const std::string RESET     = "\033[0m";
    const std::string RED       = "\033[31m";
    const std::string GREEN     = "\033[32m";
    const std::string YELLOW    = "\033[33m";
    const std::string BLUE      = "\033[34m";
    const std::string MAGENTA   = "\033[35m";
    const std::string CYAN      = "\033[36m";
    const std::string WHITE     = "\033[37m";
    const std::string BOLD      = "\033[1m";
    const std::string UNDERLINE = "\033[4m";

    // Safe integer input with range validation
    inline int getIntInput(const std::string& prompt,
                            int minVal = std::numeric_limits<int>::min(),
                            int maxVal = std::numeric_limits<int>::max()) {
        int val;
        while (true) {
            std::cout << prompt;
            if (std::cin >> val) {
                if (val >= minVal && val <= maxVal) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return val;
                }
                std::cout << RED << "  Error: Enter a value between "
                          << minVal << " and " << maxVal << ".\n" << RESET;
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << RED << "  Error: Invalid input. Try again.\n" << RESET;
            }
        }
    }

    // Safe double input
    inline double getDoubleInput(const std::string& prompt, double minVal = 0.0) {
        double val;
        while (true) {
            std::cout << prompt;
            if (std::cin >> val) {
                if (val >= minVal) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return val;
                }
                std::cout << RED << "  Error: Value must be >= " << minVal << ".\n" << RESET;
            } else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << RED << "  Error: Invalid decimal input. Try again.\n" << RESET;
            }
        }
    }

    // Safe string input (handles spaces, optional empty)
    inline std::string getStringInput(const std::string& prompt, bool allowEmpty = false) {
        std::string val;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, val);
            // Trim whitespace
            val.erase(val.begin(), std::find_if(val.begin(), val.end(),
                      [](unsigned char ch){ return !std::isspace(ch); }));
            val.erase(std::find_if(val.rbegin(), val.rend(),
                      [](unsigned char ch){ return !std::isspace(ch); }).base(), val.end());
            if (!val.empty() || allowEmpty) return val;
            std::cout << RED << "  Error: Input cannot be empty.\n" << RESET;
        }
    }

    // Print a styled section header
    inline void printHeader(const std::string& title) {
        std::cout << "\n" << BOLD << CYAN << std::string(65, '=') << RESET << "\n";
        std::cout << BOLD << MAGENTA << "    " << title << RESET << "\n";
        std::cout << BOLD << CYAN << std::string(65, '=') << RESET << "\n\n";
    }

    // Pause for user
    inline void pause() {
        std::cout << "\n" << YELLOW << "  Press Enter to continue..." << RESET;
        std::cin.get();
    }
}

#endif // UTILS_H
