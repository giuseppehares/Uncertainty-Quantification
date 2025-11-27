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
 * Generates a Gnuplot script that opens an INTERACTIVE window.
 * Requires a working Gnuplot installation with X11, Qt, or Wxt support.
 *
 * @tparam dim The dimension of the domain.
 * @param rawDataFilename The name of the file containing raw points (e.g., "points.dat").
 * @param domain The integration domain used to check point status.
 */
template <size_t dim>
inline void createGnuplotScript(const std::string& rawDataFilename, const IntegrationDomain<dim>& domain) {
    // 1. PROCESS DATA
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

    gp << "# Gnuplot script generated automatically\n";

    // --- INTERACTIVE TERMINAL SETTINGS ---
    // If you have issues with Qt, uncomment the line below to try wxt or x11
    // gp << "set terminal wxt size 800,800 enhanced font 'Arial,12'\n";

    gp << "set grid\n";
    gp << "set title 'Monte Carlo Visualization (" << dim << "D) - " << baseName << "'\n";
    gp << "set key outside\n";

    // --- SET AXIS RANGES BASED ON DOMAIN ---
    // This prevents Gnuplot from cutting off negative coordinates or corners
    auto bounds = domain.getBounds();
    double margin = 0.1; // 10% margin for better visibility

    // Helper lambda to set range for an axis (0=x, 1=y, 2=z)
    auto setRange = [&](int axisIdx, std::string axisName) {
        if (axisIdx < dim) {
            double min = bounds[axisIdx].first;
            double max = bounds[axisIdx].second;
            double span = max - min;
            // Apply margin
            gp << "set " << axisName << "range ["
               << (min - span * margin) << ":" << (max + span * margin) << "]\n";
        }
    };

    setRange(0, "x");
    if (dim >= 2) setRange(1, "y");
    if (dim >= 3) setRange(2, "z");


    // --- DIMENSIONAL LOGIC ---
    if (dim == 1) {
        gp << "set xlabel 'X'\n";
        gp << "unset ytics\n";
        gp << "set yrange [-1:1]\n";
        // 1D Logic:
        // We plot points on the line Y=0.
        // If Status (Col 2) is 0, Y=0 (Blue). Else Y=NaN (Hidden).
        gp << "plot '" << rawDataFilename << "' u 1:($2==0?0:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "     '" << rawDataFilename << "' u 1:($2==1?0:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else if (dim == 2) {
        gp << "set size square\n";
        gp << "set xlabel 'X'\n set ylabel 'Y'\n";
        // 2D Logic:
        // We plot X (Col 1) vs Y (Col 2).
        // If Status (Col 3) is 0, Y=Col 2 (Blue). Else Y=NaN (Hidden).
        // IMPORTANT: Do not pass 3 columns to 'plot' (u 1:2:...), pass only 2 (u 1:...) where Y is filtered.
        gp << "plot '" << rawDataFilename << "' u 1:($3==0?$2:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "     '" << rawDataFilename << "' u 1:($3==1?$2:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else if (dim == 3) {
        gp << "set view equal xyz\n";
        gp << "set xlabel 'X'\n set ylabel 'Y'\n set zlabel 'Z'\n";
        gp << "set view 60, 30\n";
        // 3D Logic:
        // We plot X (Col 1) vs Y (Col 2) vs Z (Col 3).
        // If Status (Col 4) is 0, Z=Col 3 (Blue). Else Z=NaN (Hidden).
        gp << "splot '" << rawDataFilename << "' u 1:2:($4==0?$3:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "      '" << rawDataFilename << "' u 1:2:($4==1?$3:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else {
        gp << "print 'Dimension not supported for visualization'\n";
    }

    // --- CRUCIAL FOR INTERACTIVITY ---
    // This command keeps the window open and responsive to mouse events until closed.
    gp << "pause mouse close\n";

    gp.close();

    // 4. EXECUTE GNUPLOT IN BACKGROUND
    std::cout << "Opening Interactive Gnuplot window in background..." << std::endl;
    // We add ' &' at the end to detach the process from the current terminal.
    // This prevents the C++ program from hanging/waiting for Gnuplot to close.
    // We remove '-p' because 'pause mouse close' handles the persistence interactively.
    std::string command = "gnuplot " + scriptName + " &";
    int result = std::system(command.c_str());

    if (result != 0) {
        std::cerr << "Warning: Could not open Gnuplot automatically (exit code " << result << ")." << std::endl;
        std::cerr << "Try running: " << command << std::endl;
    }
}

#endif //MONTECARLO_1_PLOTTER_HPP