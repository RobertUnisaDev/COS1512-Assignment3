#include "InputValidator.h"
#include <algorithm>

bool InputValidator::caseInsensitiveCompare(const std::string& str1, const std::string& str2) {
    if (str1.length() != str2.length()) {
        return false;
    }

    return std::equal(str1.begin(), str1.end(), str2.begin(),
        [](char a, char b) {
            return std::tolower(a) == std::tolower(b);
        });
}

bool InputValidator::isValidNumericInput(const std::string& str, bool allowDecimal) {
    if (str.empty()) {
        return false;
    }

    bool hasDecimalPoint = false;

    for (size_t i = 0; i < str.length(); ++i) {
        char c = str[i];

        if (std::isdigit(c)) {
            continue;
        }
        else if (c == '.' && allowDecimal && !hasDecimalPoint) {
            hasDecimalPoint = true;
        }
        else {
            return false;
        }
    }

    if (allowDecimal && hasDecimalPoint) {
        return str.front() != '.' && str.back() != '.';
    }

    return true;
}

int InputValidator::getValidatedInteger(const std::string& prompt) {
    int value;
    std::string input;
    do {
        std::cout << prompt;
        std::cin >> input;
        if (isValidNumericInput(input, false)) {
            value = std::stoi(input);
            if (value < 0) {
                std::cout << "Invalid input. Please enter a non-negative number.\n";
            }
        }
        else {
            std::cout << "Invalid input. Please enter digits only (0-9).\n";
            value = -1;
        }
    } while (value < 0);
    return value;
}

double InputValidator::getValidatedDouble(const std::string& prompt) {
    double value;
    std::string input;
    do {
        std::cout << prompt;
        std::cin >> input;
        if (isValidNumericInput(input, true)) {
            value = std::stod(input);
            if (value < 0) {
                std::cout << "Invalid input. Please enter a non-negative number.\n";
            }
        }
        else {
            std::cout << "Invalid input. Please enter digits only (0-9) and decimal point.\n";
            value = -1;
        }
    } while (value < 0);
    return value;
}

bool InputValidator::getYesNoInput(const std::string& prompt) {
    std::string input;
    bool validInput = false;
    do {
        std::cout << prompt;
        std::cin >> input;

        if (caseInsensitiveCompare(input, "y") || caseInsensitiveCompare(input, "yes") ||
            caseInsensitiveCompare(input, "n") || caseInsensitiveCompare(input, "no")) {
            validInput = true;
        }
        else {
            std::cout << "Invalid input. Please enter 'y', 'n', 'yes', or 'no'.\n";
        }
    } while (!validInput);

    return caseInsensitiveCompare(input, "y") || caseInsensitiveCompare(input, "yes");
}