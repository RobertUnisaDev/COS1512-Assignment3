// COS1512.Assignment3.cpp : This file contains the 'main' function. Program execution begins and ends there.
// 

#include <iostream>
#include <limits>
#include <string>
#include <cctype>

double calcFees(int numberOfNewModules, double newModuleFee) {
    return numberOfNewModules * newModuleFee;
}

double calcFees(int numberOfNewModules, double newModuleFee, int numberOfRepeatModules, double repeatModuleFee) {
    return (numberOfNewModules * newModuleFee) + (numberOfRepeatModules * repeatModuleFee);
}

bool caseInsensitiveCompare(const std::string& str1, const std::string& str2) {
    if (str1.length() != str2.length()) {
        return false;
    }

    return std::equal(str1.begin(), str1.end(), str2.begin(),
        [](char a, char b) {
            return std::tolower(a) == std::tolower(b);
        });
}

bool isValidNumericInput(const std::string& str, bool allowDecimal = false) {
    if (str.empty()) {
        return false;
    }
    
    bool hasDecimalPoint = false;
    
    for (size_t i = 0; i < str.length(); ++i) {
        char c = str[i];
        
        if (std::isdigit(c)) {
            continue;
        } else if (c == '.' && allowDecimal && !hasDecimalPoint) {
            hasDecimalPoint = true;
        } else {
            return false;
        }
    }
    
    if (allowDecimal && hasDecimalPoint) {
        return str.front() != '.' && str.back() != '.';
    }
    
    return true;
}

int main() {
    int choice;
    do {
        std::cout << "Select an option:\n";
        std::cout << "1. Calculate exam grade average\n";
        std::cout << "2. Calculate tuition fees\n";
        std::cout << "Enter your choice (1 or 2): ";
        std::cin >> choice;

        if (choice != 1 && choice != 2) {
            std::cout << "Invalid choice. Please enter 1 or 2.\n\n";
        }
    } while (choice != 1 && choice != 2);

    if (choice == 1) {
        int size;
        std::string input;
        do {
            std::cout << "Enter the number of exam marks: ";
            std::cin >> input;
            if (isValidNumericInput(input, false)) {
                size = std::stoi(input);
                if (size <= 0) {
                    std::cout << "Invalid size. Please enter a positive number.\n";
                }
            } else {
                std::cout << "Invalid input. Please enter digits only (0-9).\n";
                size = -1;
            }
        } while (size <= 0);

        double* marks = new double[size];
        for (int i = 0; i < size; ++i) {
            double examMark;
            do {
                std::cout << "Enter mark for exam " << (i + 1) << ": ";
                std::cin >> input;
                if (isValidNumericInput(input, true)) {
                    examMark = std::stod(input);
                    if (examMark < 0) {
                        std::cout << "Invalid mark. Please enter a non-negative number.\n";
                    }
                } else {
                    std::cout << "Invalid input. Please enter digits only (0-9) and decimal point.\n";
                    examMark = -1;
                }
            } while (examMark < 0);
            marks[i] = examMark;
        }

        double sum = 0.0;
        for (int i = 0; i < size; ++i) {
            sum += marks[i];
        }
        double average = sum / size;
        std::cout << "Average exam mark: " << average << "\n";

        delete[] marks;

    } else if (choice == 2) {
        std::string repeating;
        bool validInput = false;
        do {
            std::cout << "Is the student repeating any modules? ([Y|y]es/[N|n]o): ";
            std::cin >> repeating;

            if (caseInsensitiveCompare(repeating, "y") || caseInsensitiveCompare(repeating, "yes") ||
                caseInsensitiveCompare(repeating, "n") || caseInsensitiveCompare(repeating, "no")) {
                validInput = true;
            }
            else {
                std::cout << "Invalid input. Please enter 'y', 'n', 'yes', or 'no'.\n";
            }
        } while (!validInput);

        int numRepeatModules = 0, numNewModules = 0;
        double repeatModuleFee = 0.0, newModuleFee = 0.0;

        if (caseInsensitiveCompare(repeating, "y") || caseInsensitiveCompare(repeating, "yes")) {
            std::string input;
            do {
                std::cout << "Enter the number of modules being repeated: ";
                std::cin >> input;
                if (isValidNumericInput(input, false)) {
                    numRepeatModules = std::stoi(input);
                    if (numRepeatModules < 0) {
                        std::cout << "Invalid input. Please enter a non-negative number.\n";
                    }
                } else {
                    std::cout << "Invalid input. Please enter digits only (0-9).\n";
                    numRepeatModules = -1;
                }
            } while (numRepeatModules < 0);
        }

        std::string input;
        do {
            std::cout << "Enter the number of modules being taken for the first time: ";
            std::cin >> input;
            if (isValidNumericInput(input, false)) {
                numNewModules = std::stoi(input);
                if (numNewModules < 0) {
                    std::cout << "Invalid input. Please enter a non-negative number.\n";
                }
            } else {
                std::cout << "Invalid input. Please enter digits only (0-9).\n";
                numNewModules = -1;
            }
        } while (numNewModules < 0);

        do {
            std::cout << "Enter the fee per module for modules taken for the first time: ";
            std::cin >> input;
            if (isValidNumericInput(input, true)) {
                newModuleFee = std::stod(input);
                if (newModuleFee < 0) {
                    std::cout << "Invalid input. Please enter a non-negative number.\n";
                }
            } else {
                std::cout << "Invalid input. Please enter digits only (0-9) and decimal point.\n";
                newModuleFee = -1;
            }
        } while (newModuleFee < 0);

        if (numRepeatModules > 0) {
            do {
                std::cout << "Enter the fee per module for repeated modules: ";
                std::cin >> input;
                if (isValidNumericInput(input, true)) {
                    repeatModuleFee = std::stod(input);
                    if (repeatModuleFee < 0) {
                        std::cout << "Invalid input. Please enter a non-negative number.\n";
                    }
                } else {
                    std::cout << "Invalid input. Please enter digits only (0-9) and decimal point.\n";
                    repeatModuleFee = -1;
                }
            } while (repeatModuleFee < 0);
        }

        double totalFee = 0.0;
        if (numRepeatModules > 0) {
            totalFee = calcFees(numNewModules, newModuleFee, numRepeatModules, repeatModuleFee);
        } else {
            totalFee = calcFees(numNewModules, newModuleFee);
        }

        std::cout << "Total tuition fees: " << totalFee << "\n";
        return 0;
    } else {
        std::cout << "Invalid choice. Exiting.\n";
        return 0;
    }

    std::cout << "Press Enter to exit the program...";
    std::cin.ignore();
    std::cin.get();

    std::cout << "Exiting program.\n";
    return 0;
}