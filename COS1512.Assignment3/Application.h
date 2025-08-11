#pragma once
#include "ExamCalculator.h"
#include "TuitionCalculator.h"

class Application {
private:
    ExamCalculator examCalc;
    TuitionCalculator tuitionCalc;

    int getMenuChoice();
    bool waitForUserInput();

public:
    void run();
};