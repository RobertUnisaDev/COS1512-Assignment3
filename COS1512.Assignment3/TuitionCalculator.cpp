#include "TuitionCalculator.h"
#include "InputValidator.h"
#include <iostream>

TuitionCalculator::TuitionCalculator() : numNewModules(0), numRepeatModules(0), newModuleFee(0.0), repeatModuleFee(0.0) {}

double TuitionCalculator::calcFees(int numberOfNewModules, double newModuleFee) const {
    return numberOfNewModules * newModuleFee;
}

double TuitionCalculator::calcFees(int numberOfNewModules, double newModuleFee, int numberOfRepeatModules, double repeatModuleFee) const {
    return (numberOfNewModules * newModuleFee) + (numberOfRepeatModules * repeatModuleFee);
}

void TuitionCalculator::inputData() {
    bool hasRepeatModules = InputValidator::getYesNoInput("Is the student repeating any modules? ([Y|y]es/[N|n]o): ");

    if (hasRepeatModules) {
        numRepeatModules = InputValidator::getValidatedInteger("Enter the number of modules being repeated: ");
    }
    else {
        numRepeatModules = 0;
    }

    numNewModules = InputValidator::getValidatedInteger("Enter the number of modules being taken for the first time: ");
    newModuleFee = InputValidator::getValidatedDouble("Enter the fee per module for modules taken for the first time: ");

    if (numRepeatModules > 0) {
        repeatModuleFee = InputValidator::getValidatedDouble("Enter the fee per module for repeated modules: ");
    }
    else {
        repeatModuleFee = 0.0;
    }
}

double TuitionCalculator::calculateTotalFees() const {
    if (numRepeatModules > 0 && repeatModuleFee > 0) {
        return calcFees(numNewModules, newModuleFee, numRepeatModules, repeatModuleFee);
    }
    else {
        return calcFees(numNewModules, newModuleFee);
    }
}

void TuitionCalculator::displayResults() const {
    double totalFee = calculateTotalFees();
    std::cout << "Total tuition fees: " << totalFee << "\n";
}