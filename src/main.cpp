#include <iostream>
#include <string>
#include <fstream>
#include <stdexcept>
#include <memory>
#include <array>

// Include custom interface for muParserX library
#include "utils/muParserXInterface.hpp"

// Include domain and integrator headers
#include "domains/hypersphere.hpp"
#include "domains/hyperrectangle.hpp"
#include "domains/hypercylinder.hpp"
#include "domains/integration_domain.hpp"
#include "integrators/montecarlo_integrator.hpp"
#include "utils/plotter.hpp"
#include "benchmarks.hpp"


// --- CONFIGURATION ---

// If true generates PLOT (checks in the specific class if the chosen dimension allows it
#define PLOT true

// Simulation parameters
#define NUM_POINTS 5000
#define DIM        4
#define RADIUS     10.0
#define CYLINDER_RADIUS 5.0
#define CYLINDER_HEIGHT 10.0


// Path to the file containing the function.
// "../" assumes you run the executable from a subdirectory (like 'build/' or 'src/')
// and the file is located in the repository root (the parent folder).
#define FUNCTION_FILE "../../function.txt"

// --- FUNCTION PROTOTYPES ---

/**
 * Reads the first line of a text file to extract the mathematical expression.
 * @param filename The path to the file.
 * @return The expression as a string.
 */
std::string readFunctionFromFile(const std::string& filename);


// --- MAIN ---

int main(int argc, char* argv[]) {
    using namespace MuParserInterface;
    using namespace std;

    closeGnuplotWindows(); // clears open gnuplot windows

    bool run_benchmarks = false;
    if (argc > 1 && std::string(argv[1]) == "bench") {                //Benchmark use
        run_benchmarks = true;
    }

    if (run_benchmarks) {
        runBenchmarks();
    } else{

    
    try {                                                             //Previous setup
        // 1. Read the mathematical expression from the file
        //    (e.g., "x[0]*x[0]" for x^2)
        string expression = readFunctionFromFile(FUNCTION_FILE);

        // 2. Instantiate the Integration Domain
        Hypersphere<DIM> hsphere(RADIUS);
        std::array<double, DIM> sides = {10.0,5.0,10.0,5.0};
        HyperRectangle<DIM> hrectangle(sides);
        HyperCylinder<DIM> cylinder(CYLINDER_RADIUS, CYLINDER_HEIGHT);

        // 3. Instantiate the Parser
        //    We specify <DIM, Point<DIM>> to ensure the parser accepts
        //    the specific Point type used by your integrator.
        muParserXInterface<DIM, Point<DIM>> parser(expression);

        // 4. Instantiate the Integrator
        MontecarloIntegrator<DIM> integrator(hsphere);
        MontecarloIntegrator<DIM> rectangleIntegrator(hrectangle);
        MontecarloIntegrator<DIM> cylinderIntegrator(cylinder);
        // --- HYPERSPHERE ---
        std::cout << "Starting integration of function: " << expression << std::endl;
        std::cout << "Samples: " << NUM_POINTS << std::endl;
        std::cout << "Domain: Hypersphere (Radius: " << RADIUS << ", Dim: " << DIM << ")" << std::endl;

        double result = integrator.integrate(parser, NUM_POINTS);

        std::cout << "------------------------------------------------" << std::endl;
        std::cout << "Result: " << result << std::endl;
        std::cout << "------------------------------------------------" << std::endl;
        // Generate plot if flagged
        if (PLOT){
            createGnuplotScript("hsphere_samples.dat", hsphere);
            createFunctionGnuplotScript("hsphere_samples.dat", hsphere, parser);
        }


        // ---  HYPERRECTANGLE ---
        std::cout << "Domain: Hyperrectangle (Sides: [ ";
        for (size_t i = 0; i < DIM; ++i) {
            std::cout << sides[i];
            if (i < DIM - 1) std::cout << ", ";
        }
        std::cout << " ], Dim: " << DIM << ")" << std::endl;

        result = rectangleIntegrator.integrate(parser, NUM_POINTS);
        //std::cout << "Domain: Cylinder (Radius: " << CYLINDER_RADIUS 
        //  << ", Height: " << CYLINDER_HEIGHT << ")" << std::endl;

        // 6. Output Result
        std::cout << "------------------------------------------------" << std::endl;
        std::cout << "Result: " << result << std::endl;
        std::cout << "------------------------------------------------" << std::endl;

        
        // Generate plot if flagged
        if (PLOT) {
            createGnuplotScript("hrectangle_samples.dat", hrectangle);
            createFunctionGnuplotScript("hrectangle_samples.dat", hrectangle, parser);
        }


        // --- CYLINDER ---
        std::cout << "\nDomain: Cylinder (Radius: " << CYLINDER_RADIUS 
                  << ", Height: " << CYLINDER_HEIGHT << ")" << std::endl;

        result = cylinderIntegrator.integrate(parser, NUM_POINTS);
        
        std::cout << "------------------------------------------------" << std::endl;
        std::cout << "Result: " << result << std::endl;
        std::cout << "------------------------------------------------" << std::endl;
        
        // Generate plot if flagged
        if (PLOT) {
            createGnuplotScript("cylinder_samples.dat", cylinder);
            createFunctionGnuplotScript("cylinder_samples.dat", cylinder, parser);
        }
     } catch (const exception& e) {
        cerr << "CRITICAL ERROR: " << e.what() << endl;
        return 1;
        }
    }
        
    return 0;
}


// --- FUNCTION IMPLEMENTATIONS ---




std::string readFunctionFromFile(const std::string& filename) {
    std::ifstream file(filename);

    // Check if file exists and can be opened
    if (!file.is_open()) {
        throw std::runtime_error("Could not open function file at: " + filename +
                                 "\nMake sure the file exists in the repository root.");
    }

    std::string expression;
    // Read the first line only
    if (!std::getline(file, expression)) {
        throw std::runtime_error("File is empty: " + filename);
    }

    // Trim potential carriage returns (useful if file was made on Windows but read on Linux)
    if (!expression.empty() && expression.back() == '\r') {
        expression.pop_back();
    }

    file.close();

    if (expression.empty()) {
        throw std::runtime_error("Expression in file is empty: " + filename);
    }

    return expression;
}