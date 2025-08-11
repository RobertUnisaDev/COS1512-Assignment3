#include "Application.h"
#include "InputValidator.h"
#include <iostream>

Application::Application() {
    examCalc = new ExamCalculator();
    tuitionCalc = new TuitionCalculator();
}

Application::~Application() {
    cleanup();
}

void Application::cleanup() {
    if (examCalc != nullptr) {
        delete examCalc;
        examCalc = nullptr;
    }
    
    if (tuitionCalc != nullptr) {
        delete tuitionCalc;
        tuitionCalc = nullptr;
    }
}

int Application::getMenuChoice() {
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
    return choice;
}

bool Application::waitForUserInput() {
    bool restart = InputValidator::getYesNoInput("Would you like to restart the program? ([Y|y]es/[N|n]o): ");

    if (!restart) {
        std::cout << "Preparing to exit program...\n";
        cleanup();  // Explicitly cleanup before exit
    }

    return restart;
}

void Application::run() {
    bool continueProgram = true;

    while (continueProgram) {
        int choice = getMenuChoice();

        if (choice == 1) {
            examCalc->inputMarks();
            examCalc->displayResults();
        }
        else if (choice == 2) {
            tuitionCalc->inputData();
            tuitionCalc->displayResults();
        }

        continueProgram = waitForUserInput();
    }
}