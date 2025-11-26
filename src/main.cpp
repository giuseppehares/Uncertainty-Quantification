#include <iostream>
#include <string>
#include <stdexcept> // For std::invalid_argument

// Include the abstract base class header
// Ensure include_directories(src) is set in CMakeLists.txt
#include "domains/integration_domain.hpp"

/**
 * @brief Displays the usage instructions for the program.
 * * @param program_name The name of the executable (argv[0]).
 */
void print_usage(const std::string& program_name) {
    std::cout << "Usage: " << program_name << " <dimensions> <shape_code> [additional_options]\n\n"
              << "Arguments:\n"
              << "  <dimensions>   Positive integer representing the space dimensionality (e.g., 2, 3, 10).\n"
              << "  <n_samples>    Positive integer representing the number of points to approximate the integral (default 10000)\n"
              << "  <shape_code>   Character representing the integration domain shape:\n"
              << "                 's' -> Hypersphere\n"
              << "                 'r' -> Hyperrectangle\n"
              << "                 'p' -> Polygon/Polytope\n\n"
              << "Options:\n"
              << "  -h, --help     Show this help message and exit.\n";
}

int main(int argc, char* argv[]) {
    // 1. Handle help flag or insufficient arguments for help display
    // If no arguments are provided, or the first argument is explicitly asking for help.
    if (argc == 1 || (argc == 2 && (std::string(argv[1]) == "-h" || std::string(argv[1]) == "--help"))) {
        print_usage(argv[0]);
        return (argc == 1) ? 1 : 0; // Return error code 1 if no args provided, 0 if help was requested
    }

    // 2. Validate argument count for execution
    // We expect at least: ProgramName + Dimensions + Shape (Total 3)
    if (argc < 3) {
        std::cerr << "[Error] Insufficient arguments provided.\n";
        print_usage(argv[0]);
        return 1;
    }

    try {
        // 3. Parse and validate dimensions
        // std::stoi throws an exception if conversion fails
        int dimensions = std::stoi(argv[1]);

        if (dimensions <= 0) {
            std::cerr << "[Error] Dimensions must be a positive integer > 0.\n";
            return 1;
        }

        // 4. Number of points to use for montecarlo integration
        int n_samples = std::atoi(argv[2]);

        // 5. Parse and validate domain shape
        std::string shape_code = argv[3];

        // Pointer to the abstract base class (polymorphism)
        // IntegrationDomain* domain = nullptr;

        if (shape_code == "s") {
            // Logic for Hypersphere initialization
            std::cout << "[Info] Selected Domain: Hypersphere (" << dimensions << "D)\n";
            // TODO: Parse additional arguments for radius/center if needed
            // domain = new Hypersphere(dimensions, ...);
        }
        else if (shape_code == "r") {
            // Logic for Hyperrectangle initialization
            std::cout << "[Info] Selected Domain: Hyperrectangle (" << dimensions << "D)\n";
            // TODO: Parse bounds for the rectangle
            // domain = new Hyperrectangle(dimensions, ...);
        }
        else if (shape_code == "p") {
            // Logic for Polygon/Polytope initialization
            std::cout << "[Info] Selected Domain: Polygon/Polytope (" << dimensions << "D)\n";
            // TODO: Parse vertices
        }
        else {
            std::cerr << "[Error] Unknown shape code: '" << shape_code << "'.\n"
                      << "       Supported codes are: 's', 'r', 'p'.\n";
            return 1;
        }

        // 6. Proceed with Monte Carlo Integration
        // if (domain != nullptr) {
        //     Integrator integrator(domain);
        //     double result = integrator.integrate(...);
        //     delete domain; // Clean up memory
        // }

    } catch (const std::invalid_argument& e) {
        std::cerr << "[Error] Invalid number format for dimensions. Please provide an integer.\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "[Error] An unexpected error occurred: " << e.what() << "\n";
        return 1;
    }

    return 0;
}