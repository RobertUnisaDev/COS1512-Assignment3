#include "ExamCalculator.h"
#include "InputValidator.h"
#include <iostream>
#include <string>

void ExamCalculator::inputMarks() {
    int size = InputValidator::getValidatedInteger("Enter the number of exam marks: ");
    if (size <= 0) {
        std::cout << "Invalid size. No marks will be recorded.\n";
        return;
    }

    marks.clear();
    marks.reserve(size);

    for (int i = 0; i < size; ++i) {
        std::string prompt = "Enter mark for exam " + std::to_string(i + 1) + ": ";
        double mark = InputValidator::getValidatedDouble(prompt);
        marks.push_back(mark);
    }
}

double ExamCalculator::calculateAverage() const {
    if (marks.empty()) {
        return 0.0;
    }

    double sum = 0.0;
    for (double mark : marks) {
        sum += mark;
    }
    return sum / marks.size();
}

void ExamCalculator::displayResults() const {
    if (marks.empty()) {
        std::cout << "No exam marks recorded.\n";
        return;
    }

    double average = calculateAverage();
    std::cout << "Average exam mark: " << average << "\n";
}

bool ExamCalculator::isEmpty() const {
    return marks.empty();
}