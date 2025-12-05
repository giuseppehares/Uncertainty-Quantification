#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include "benchmarks.hpp"
// Path to the file containing the function.
#define FUNCTION_FILE "../function.txt"

// --- FUNCTION PROTOTYPES ---
std::string readFunctionFromFile(const std::string& filename);

// Python function to plot data using an external script 
void plot_with_python(const std::string& datafile,
                      int dim,
                      bool has_values,
                      bool has_status,
                      const std::string& title = "",
                      const std::string& save_path = "",
                      bool show = true)
{   
    // Path of Python script
    std::string script = "/utils/plotter.py";

    // python vs python3 cross-platform
    std::string python_exec =
#ifdef _WIN32
        "python";
#else
        "python3";
#endif

    std::string cmd = python_exec + " \"" + script + "\" \"" + datafile + "\""
                    + " --dim " + std::to_string(dim);

    if (has_values)  cmd += " --has-values";
    if (has_status)  cmd += " --has-status";
    if (!show)       cmd += " --no-show";

    if (!save_path.empty()) {
        cmd += " --save \"" + save_path + "\"";
    }
    if (!title.empty()) {
        cmd += " --title \"" + title + "\"";
    }

    int ret = std::system(cmd.c_str());
    if (ret != 0) {
        std::cerr << "Python plot failed with exit code " << ret << "\n";
    }
}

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

    // Choice of visualizing results with Python (matplotlib)
    std::cout << "Enable Python visualization for results? (y/n): ";
    char pyChoice;
    std::cin >> pyChoice;

    // Clears buffer
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // flag: usare o meno il plot via script Python
    bool usePythonPlot = (pyChoice == 'y' || pyChoice == 'Y');

    if (choice == 1) {
        try {
            std::string expression = readFunctionFromFile(FUNCTION_FILE);
            std::cout << "\nLoaded expression: " << expression << std::endl;
            std::cout << "Starting PARSER benchmarks..." << std::endl;
            // passa il flag al benchmark: se true userà plot_with_python(...)
            runBenchmarks(expression, usePythonPlot);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << std::endl;
            return 1;
        }
    } else if (choice == 2) {
        std::cout << "\nStarting HARDCODED benchmarks..." << std::endl;
        // anche qui passa il flag per abilitare il plot Python
        runBenchmarks(usePythonPlot);
    } else {
        std::cerr << "Invalid choice selected." << std::endl;
        return 1;
    }

    std::cout << "\nAll benchmarks completed." << std::endl;
    if (usePythonPlot) {
        std::cout << "Python visualization enabled: check the matplotlib windows and close them to finish.\n";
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
