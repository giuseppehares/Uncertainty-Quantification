#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include "utils/plotter.hpp"
#include "benchmarks.hpp"

// Path to the file containing the function.
#define FUNCTION_FILE "../function.txt"

// --- FUNCTION PROTOTYPES ---
std::string readFunctionFromFile(const std::string& filename);

// --- MAIN ---

int main() {
    // Closes already open gnuplot windows
    closeGnuplotWindows();

    std::cout << "===========================================" << std::endl;
    std::cout << "   Monte Carlo Integration Benchmarks" << std::endl;
    std::cout << "===========================================" << std::endl;

    // Mode choice
    std::cout << "Select mode:" << std::endl;
    std::cout << "1. Use function from file (function.txt) - Uses Parser (Slower)" << std::endl;
    std::cout << "2. Use hardcoded function - Uses C++ Lambda (Faster)" << std::endl;
    std::cout << "Choice: ";

    int choice;
    if (!(std::cin >> choice)) {
        std::cerr << "Invalid input." << std::endl;
        return 1;
    }
    // Clears buffer until next line
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Choice of visualizing with gnuPlot
    std::cout << "Enable Gnuplot visualization for results? (y/n): ";
    char gpChoice;
    std::cin >> gpChoice;
    // Clears buffer
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    bool useGnuplot = (gpChoice == 'y' || gpChoice == 'Y');

    if (choice == 1) {
        try {
            std::string expression = readFunctionFromFile(FUNCTION_FILE);
            std::cout << "\nLoaded expression: " << expression << std::endl;
            std::cout << "Starting PARSER benchmarks..." << std::endl;
            // Passa il flag gnuplot
            runBenchmarks(expression, useGnuplot);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
    } else if (choice == 2) {
        std::cout << "\nStarting HARDCODED benchmarks..." << std::endl;
        // Sends file to gnuPlot
        runBenchmarks(useGnuplot);
    } else {
        std::cerr << "Invalid choice selected." << std::endl;
        return 1;
    }

    std::cout << "\nAll benchmarks completed." << std::endl;
    if (useGnuplot) {
        std::cout << "Check opened Gnuplot windows. Press Enter in console or close windows to finish fully if needed." << std::endl;
    }

    return 0;
}

// --- FUNCTION IMPLEMENTATIONS ---

std::string readFunctionFromFile(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open function file at: " + filename +
                                 "\nMake sure the file exists in the repository root.");
    }

    std::string expression;
    if (!std::getline(file, expression)) {
        throw std::runtime_error("File is empty: " + filename);
    }

    if (!expression.empty() && expression.back() == '\r') {
        expression.pop_back();
    }

    file.close();

    if (expression.empty()) {
        throw std::runtime_error("Expression in file is empty: " + filename);
    }

    return expression;
}
