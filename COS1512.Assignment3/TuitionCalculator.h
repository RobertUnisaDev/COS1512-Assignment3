#pragma once

class TuitionCalculator {
private:
    int numNewModules;
    int numRepeatModules;
    double newModuleFee;
    double repeatModuleFee;

    double calcFees(int numberOfNewModules, double newModuleFee) const;
    double calcFees(int numberOfNewModules, double newModuleFee, int numberOfRepeatModules, double repeatModuleFee) const;

public:
    TuitionCalculator();
    void inputData();
    double calculateTotalFees() const;
    void displayResults() const;
};