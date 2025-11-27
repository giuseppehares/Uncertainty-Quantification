//
// Created by domenico on 11/27/25.
//

#ifndef MONTECARLO_1_PLOTTER_HPP
#define MONTECARLO_1_PLOTTER_HPP

#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib> // Required for std::system
#include "../domains/integration_domain.hpp"

/**
 * Reads raw points from the specified file, loads them into memory,
 * determines if they are inside the given domain, and OVERWRITES the file
 * by appending a status column (1 = Inside, 0 = Outside).
 *
 * @tparam dim The dimension of the domain.
 * @param filename Path to the file containing raw coordinates (will be overwritten).
 * @param domain The integration domain used for verification.
 */
template <size_t dim>
void verifyPointsInDomain(const std::string& filename, const IntegrationDomain<dim>& domain) {
    // 1. LOAD DATA INTO MEMORY
    std::vector<geom::Point<dim>> points;
    std::ifstream inFile(filename);

    if (!inFile.is_open()) {
        std::cerr << "Error: Could not open data file " << filename << " for reading." << std::endl;
        return;
    }

    std::string line;
    long totalPoints = 0;

    while (std::getline(inFile, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        geom::Point<dim> p;

        // Read coordinates assuming the file has at least 'dim' columns
        for (size_t i = 0; i < dim; ++i) {
            ss >> p[i];
        }
        points.push_back(p);
        totalPoints++;
    }
    inFile.close();

    // 2. OVERWRITE FILE WITH STATUS COLUMN
    // std::ios::trunc clears the existing content of the file
    std::ofstream outFile(filename, std::ios::trunc);
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open data file " << filename << " for overwriting." << std::endl;
        return;
    }

    long insidePoints = 0;
    for (const auto& p : points) {
        // Write original coordinates
        for (size_t i = 0; i < dim; ++i) {
            outFile << p[i] << " ";
        }

        // Calculate and write status (1 if inside, 0 if outside)
        bool isInside = domain.isInside(p);
        outFile << (isInside ? 1 : 0) << "\n";

        if (isInside) insidePoints++;
    }
    outFile.close();

    // 3. LOG VERIFICATION STATISTICS
    std::cout << "Verification Stats for " << filename << ": "
              << insidePoints << "/" << totalPoints << " points are INSIDE." << std::endl;
}

/**
 * Generates a Gnuplot script adapted to the current dimension and executes it.
 * This function first processes the data file to ensure the 'status' column exists.
 *
 * @tparam dim The dimension of the domain.
 * @param rawDataFilename The name of the file containing raw points (e.g., "points.dat").
 * @param domain The integration domain used to check point status.
 */
template <size_t dim>
inline void createGnuplotScript(const std::string& rawDataFilename, const IntegrationDomain<dim>& domain) {
    // 1. PROCESS DATA
    // Update the data file with the Inside/Outside status
    verifyPointsInDomain(rawDataFilename, domain);

    // 2. PREPARE FILENAMES
    std::string baseName = rawDataFilename;
    size_t lastDot = baseName.find_last_of(".");
    if (lastDot != std::string::npos) {
        baseName = baseName.substr(0, lastDot);
    }
    std::string scriptName = "visualize_" + baseName + ".gp";

    // 3. GENERATE GNUPLOT SCRIPT
    std::ofstream gp(scriptName);
    if (!gp.is_open()) {
        std::cerr << "Error: Could not create Gnuplot script " << scriptName << std::endl;
        return;
    }

    gp << "# Gnuplot script generated automatically by MontecarloIntegrator\n";
    gp << "set grid\n";
    gp << "set title 'Monte Carlo Visualization (" << dim << "D) - " << baseName << "'\n";
    gp << "set key outside\n";

    // --- DIMENSIONAL LOGIC ---
    if (dim == 1) {
        gp << "set xlabel 'X'\n";
        gp << "unset ytics\n";
        gp << "set yrange [-1:1]\n";
        // 1D: Plot X vs 0. Filter based on Col 2 (Status).
        gp << "plot '" << rawDataFilename << "' u 1:($2==0?0:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "     '" << rawDataFilename << "' u 1:($2==1?0:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else if (dim == 2) {
        gp << "set size square\n";
        gp << "set xlabel 'X'\n set ylabel 'Y'\n";
        // 2D: Plot X vs Y. Filter based on Col 3 (Status).
        gp << "plot '" << rawDataFilename << "' u 1:2:($3==0?$2:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "     '" << rawDataFilename << "' u 1:2:($3==1?$2:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else if (dim == 3) {
        gp << "set view equal xyz\n";
        gp << "set xlabel 'X'\n set ylabel 'Y'\n set zlabel 'Z'\n";
        // 3D: Plot X vs Y vs Z. Filter based on Col 4 (Status).
        // Note: Do NOT use the 4th column in the 'using' directive for position, only for the filter logic.
        gp << "splot '" << rawDataFilename << "' u 1:2:($4==0?$3:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "      '" << rawDataFilename << "' u 1:2:($4==1?$3:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else {
        gp << "print 'Dimension not supported for visualization'\n";
    }

    gp.close();

    // 4. EXECUTE GNUPLOT
    std::cout << "Opening Gnuplot window..." << std::endl;
    // The -p flag (persist) keeps the window open after the script finishes
    std::string command = "gnuplot -p " + scriptName;
    int result = std::system(command.c_str());

    if (result != 0) {
        std::cerr << "Warning: Could not open Gnuplot automatically (exit code " << result << ")." << std::endl;
        std::cerr << "You can try running it manually: " << command << std::endl;
    }
}

#endif //MONTECARLO_1_PLOTTER_HPP