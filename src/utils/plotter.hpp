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
 * Utility function to close all currently open Gnuplot windows.
 * Call this at the very beginning of your main() to clean up visualization form previous runs.
 * Uses 'pkill -f' to match the gnuplot process name effectively.
 */
inline void closeGnuplotWindows() {
    // Executes 'pkill' to terminate processes matching "gnuplot".
    // > /dev/null 2>&1: redirects output to null to keep console clean.
    std::system("pkill -f gnuplot > /dev/null 2>&1");
    std::system("killall -q gnuplot > /dev/null 2>&1");
}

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
 * Helper to format title string for Gnuplot.
 * Removes "_samples" and replaces underscores with spaces to avoid Gnuplot subscript formatting.
 */
inline std::string formatTitle(std::string name) {
    std::string target = "_samples";
    size_t pos = name.find(target);

    // 1. Gestione specifica di "_samples"
    if (pos != std::string::npos) {
        // OPZIONE A: Vuoi solo "hsphere" (rimuovi la parte finale)
        name.erase(pos, target.length());

        // OPZIONE B: Se preferisci "hsphere domain", commenta la riga sopra e usa questa:
        // name.replace(pos, target.length(), " domain");
    }

    // 2. Pulizia generale per Gnuplot
    // Gnuplot usa '_' per i pedici. Se il nome contiene altri underscore (es. "my_sphere"),
    // la formattazione si romperebbe ancora. Li sostituiamo con spazi.
    for (auto &c : name) {
        if (c == '_') {
            c = ' ';
        }
    }

    return name;
}

/**
 * Generates a Gnuplot script that opens an INTERACTIVE window showing the Domain geometry.
 */
template <size_t dim>
inline void createGnuplotScript(const std::string& rawDataFilename, const IntegrationDomain<dim>& domain) {
    // 1. PROCESS DATA (Inside/Outside check)
    verifyPointsInDomain(rawDataFilename, domain);

    // 2. PREPARE FILENAMES
    std::string baseName = rawDataFilename;
    size_t lastDot = baseName.find_last_of(".");
    if (lastDot != std::string::npos) baseName = baseName.substr(0, lastDot);

    std::string scriptName = "visualize_" + baseName + ".gp";
    std::string plotTitle = formatTitle(baseName);

    // 3. GENERATE GNUPLOT SCRIPT
    std::ofstream gp(scriptName);
    if (!gp.is_open()) return;

    gp << "# Domain Visualization Script\n";
    gp << "set grid\n";
    gp << "set title 'Monte Carlo Domain (" << dim << "D) - " << plotTitle << "'\n";
    gp << "set key outside\n";

    // Set Axis Ranges
    auto bounds = domain.getBounds();
    double margin = 0.1;
    auto setRange = [&](int axisIdx, std::string axisName) {
        if (axisIdx < dim) {
            double min = bounds[axisIdx].first;
            double max = bounds[axisIdx].second;
            double span = max - min;
            gp << "set " << axisName << "range [" << (min - span * margin) << ":" << (max + span * margin) << "]\n";
        }
    };
    setRange(0, "x");
    if (dim >= 2) setRange(1, "y");
    if (dim >= 3) setRange(2, "z");

    // Plot Logic
    if (dim == 1) {
        gp << "set xlabel 'X'\n unset ytics\n set yrange [-1:1]\n";
        // 1D: Plot X vs 0. Filter based on Col 2.
        gp << "plot '" << rawDataFilename << "' u 1:($2==0?0:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "     '" << rawDataFilename << "' u 1:($2==1?0:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else if (dim == 2) {
        gp << "set size square\n set xlabel 'X'\n set ylabel 'Y'\n";
        // 2D: Plot X vs Y. Filter based on Col 3.
        gp << "plot '" << rawDataFilename << "' u 1:($3==0?$2:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "     '" << rawDataFilename << "' u 1:($3==1?$2:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }
    else if (dim == 3) {
        gp << "set view equal xyz\n set xlabel 'X'\n set ylabel 'Y'\n set zlabel 'Z'\n set view 60, 30\n";
        // 3D: Plot X vs Y vs Z. Filter based on Col 4.
        gp << "splot '" << rawDataFilename << "' u 1:2:($4==0?$3:1/0) w p pt 7 ps 0.4 lc rgb 'blue' t 'Outside', \\\n";
        gp << "      '" << rawDataFilename << "' u 1:2:($4==1?$3:1/0) w p pt 7 ps 0.4 lc rgb 'red' t 'Inside'\n";
    }

    gp << "pause mouse close\n";
    gp.close();

    std::cout << "Opening Domain Visualization..." << std::endl;
    // Redirect stderr to /dev/null to suppress Qt/System warnings in the terminal
    std::string command = "gnuplot " + scriptName + " > /dev/null 2>&1 &";
    std::system(command.c_str());
}

/**
 * NEW FUNCTION: Generates a script to visualize the FUNCTION VALUE f(x).
 * * - For 1D: Plots y = f(x).
 * - For 2D: Plots z = f(x,y) as a 3D surface (scatter plot colored by Z).
 * - For 3D: Plots 3D cloud colored by f(x,y,z).
 * * @tparam dim Dimension
 * @tparam Func Type of the function (e.g., muParserXInterface)
 */
template <size_t dim, typename Func>
inline void createFunctionGnuplotScript(const std::string& rawDataFilename, const IntegrationDomain<dim>& domain, const Func& func) {
    // 1. EVALUATE FUNCTION VALUES
    std::string baseName = rawDataFilename;
    size_t lastDot = baseName.find_last_of(".");
    if (lastDot != std::string::npos) baseName = baseName.substr(0, lastDot);

    std::string valueFilename = baseName + "_values.dat";
    std::string scriptName = "plot_function_" + baseName + ".gp";
    std::string plotTitle = formatTitle(baseName);

    // Read Raw Data
    std::ifstream rawFile(rawDataFilename);
    std::ofstream valFile(valueFilename);
    if (!rawFile.is_open() || !valFile.is_open()) return;

    std::string line;
    while(std::getline(rawFile, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        geom::Point<dim> p;
        for(size_t i=0; i<dim; ++i) ss >> p[i];

        // Check inside/outside
        // Usually we only care about the function value INSIDE the domain.
        // Points OUTSIDE are often 0 or invalid for the integral.
        if (domain.isInside(p)) {
            double val = func(p);
            // Write: x y [z] value
            for(size_t i=0; i<dim; ++i) valFile << p[i] << " ";
            valFile << val << "\n";
        }
    }
    rawFile.close();
    valFile.close();

    // 2. GENERATE SCRIPT
    std::ofstream gp(scriptName);
    if (!gp.is_open()) return;

    gp << "# Function Value Visualization\n";
    gp << "set grid\n";
    gp << "set title 'Function Evaluation (" << dim << "D) - " << plotTitle << "'\n";

    // Setup Palette logic (Heatmap colors) ONLY for 3D
    if (dim == 3) {
        gp << "set palette rgbformulae 33,13,10\n"; // Rainbow colors
        gp << "set colorbox\n"; // Show color legend
    } else {
        gp << "unset colorbox\n";
    }

    if (dim == 1) {
        gp << "set xlabel 'X'\n set ylabel 'f(X)'\n";
        // Plot X (Col 1) vs Value (Col 2).
        // No palette, just solid GREEN.
        gp << "plot '" << valueFilename << "' u 1:2 w p pt 7 ps 0.4 lc rgb 'green' t 'Value'\n";
        gp << "plot '" << valueFilename << "' u 1:2 w p pt 7 ps 0.4 lc rgb 'green' t 'Value'\n";
    }
    else if (dim == 2) {
        gp << "set size square\n set view 60, 30\n";
        gp << "set xlabel 'X'\n set ylabel 'Y'\n set zlabel 'f(X,Y)'\n";
        // Plot X:Y:Value. No palette, just solid GREEN.
        gp << "splot '" << valueFilename << "' u 1:2:3 w p pt 7 ps 0.4 lc rgb 'green' t 'f(x,y)'\n";
    }
    else if (dim == 3) {
        gp << "set view equal xyz\n set view 60, 30\n";
        gp << "set xlabel 'X'\n set ylabel 'Y'\n set zlabel 'Z'\n";
        // 4D Plot: X:Y:Z:Value. Colors based on Column 4 using palette.
        gp << "splot '" << valueFilename << "' u 1:2:3:4 w p pt 7 ps 0.4 lc palette t 'f(x,y,z)'\n";
    }

    gp << "pause mouse close\n";
    gp.close();

    std::cout << "Opening Function Visualization..." << std::endl;
    // Redirect stderr to /dev/null to suppress Qt/System warnings in the terminal
    std::string command = "gnuplot " + scriptName + " > /dev/null 2>&1 &";
    std::system(command.c_str());
}

#endif //MONTECARLO_1_PLOTTER_HPP