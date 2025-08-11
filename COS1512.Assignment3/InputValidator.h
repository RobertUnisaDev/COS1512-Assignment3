#pragma once
#include <string>
#include <iostream>
#include <cctype>

class InputValidator {
public:
    static bool caseInsensitiveCompare(const std::string& str1, const std::string& str2);
    static bool isValidNumericInput(const std::string& str, bool allowDecimal = false);
    static int getValidatedInteger(const std::string& prompt);
    static double getValidatedDouble(const std::string& prompt);
    static bool getYesNoInput(const std::string& prompt);
};