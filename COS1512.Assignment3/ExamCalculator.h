#pragma once
#include <vector>

class ExamCalculator {
private:
    std::vector<double> marks;

public:
    void inputMarks();
    double calculateAverage() const;
    void displayResults() const;
    bool isEmpty() const;
};