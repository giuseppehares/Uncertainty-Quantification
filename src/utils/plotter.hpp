#ifndef MONTECARLO_1_PLOTTER_HPP
#define MONTECARLO_1_PLOTTER_HPP

#include <fstream>
#include <iostream>
#include <string>

/**
 * Generates a Gnuplot script adapted to the current dimension.
 * Assumes 'points.dat' is located in the same directory as the executable (build folder).
 *
 * @param dataFilename The name of the file containing the points (e.g., "numbers.dat")
 * @param dim The dimension of the problem (1, 2, or 3)
 */
inline void createGnuplotScript(const std::string& dataFilename, int dim) {
    std::string scriptName = "visualize_results.gp";
    std::ofstream gp(scriptName);

    if (!gp.is_open()) {
        std::cerr << "Error: Could not create Gnuplot script." << std::endl;
        return;
    }

    // --- Header ---
    gp << "# Gnuplot script generated automatically by MontecarloIntegrator\n";
    gp << "# Run this script from the build directory: gnuplot " << scriptName << "\n\n";

    gp << "set grid\n";
    gp << "set title 'Monte Carlo Integration Visualization (" << dim << "D)'\n";
    gp << "set key outside\n"; // Legend outside the graph

    // Define Styles
    // Line 1: Blue, Circle, Small size (For points Outside)
    gp << "set style line 1 lc rgb '#0000FF' pt 7 ps 0.4\n";
    // Line 2: Red, Circle, Small size (For points Inside)
    gp << "set style line 2 lc rgb '#FF0000' pt 7 ps 0.4\n";

    // --- Dimensional Logic ---
    if (dim == 1) {
        // 1D Visualization: Points on a line
        gp << "set xlabel 'X'\n";
        gp << "unset ytics\n"; // Hide Y axis numbers as they are meaningless here
        gp << "set yrange [-1:1]\n"; // Fix height to make it look like a strip

        // Data format: Col1=X, Col2=Status
        // We plot X vs 0 (artificial Y)
        gp << "plot '" << dataFilename << "' u 1:(0):($2==0?1:1/0) w p ls 1 t 'Outside', \\\n";
        gp << "     '" << dataFilename << "' u 1:(0):($2==1?1:1/0) w p ls 2 t 'Inside'\n";
    }
    else if (dim == 2) {
        // 2D Visualization: Scatter Plot
        gp << "set size square\n"; // Crucial: Keeps circle circular, not oval
        gp << "set xlabel 'X'\n";
        gp << "set ylabel 'Y'\n";

        // Data format: Col1=X, Col2=Y, Col3=Status
        // Logic: ($3==0 ? $2 : 1/0) means: if status is 0, plot Y, otherwise plot "NaN" (nothing)
        gp << "plot '" << dataFilename << "' u 1:2:($3==0?$2:1/0) w p ls 1 t 'Outside', \\\n";
        gp << "     '" << dataFilename << "' u 1:2:($3==1?$2:1/0) w p ls 2 t 'Inside'\n";
    }
    else if (dim == 3) {
        // 3D Visualization: 3D Scatter
        gp << "set view equal xyz\n"; // Preserves 3D aspect ratio
        gp << "set xlabel 'X'\n";
        gp << "set ylabel 'Y'\n";
        gp << "set zlabel 'Z'\n";
        gp << "set view 60, 30\n"; // Default camera angle

        // Data format: Col1=X, Col2=Y, Col3=Z, Col4=Status
        gp << "splot '" << dataFilename << "' u 1:2:3:($4==0?$3:1/0) w p ls 1 t 'Outside', \\\n";
        gp << "      '" << dataFilename << "' u 1:2:3:($4==1?$3:1/0) w p ls 2 t 'Inside'\n";
    }
    else {
        gp << "print 'Dimension not supported for visualization'\n";
    }


    gp.close();
    std::cout << "Gnuplot script generated: " << scriptName << std::endl;

    // --- AUTOMATIC EXECUTION ---
    std::cout << "Opening Gnuplot window..." << std::endl;
    // Command: "gnuplot -p scriptName"
    // -p (persist) tells gnuplot to keep the window open after the script finishes
    std::string command = "gnuplot -p " + scriptName;
    int result = std::system(command.c_str());

    if (result != 0) {
        std::cerr << "Warning: Could not open Gnuplot automatically (exit code " << result << ")." << std::endl;
        std::cerr << "You can try running it manually: " << command << std::endl;
    }
}

#endif //MONTECARLO_1_PLOTTER_HPP