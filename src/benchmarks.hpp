//
// Created by domenico on 12/3/25.
//

#ifndef MONTECARLO_1_BENCHMARKS_HPP
#define MONTECARLO_1_BENCHMARKS_HPP

#include "domains/hypercylinder.hpp"
#include "domains/hyperrectangle.hpp"
#include "domains/hypersphere.hpp"
#include "geometry.hpp"
#include "integrators/montecarlo_integrator.hpp"
#include "utils/plotter.hpp"

#include <fstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>
#include <string>
#include <functional>
#include <thread>
#include <cmath>
#include <memory>
#include <array>

#define PLOT true

// Simulation parameters
#define NUM_POINTS 5000
#define DIM        4
#define RADIUS     10.0
#define CYLINDER_RADIUS 5.0
#define CYLINDER_HEIGHT 10.0

// Struct used to write through the save results function the results in a file of name file_name
struct results {
    size_t n_samples;
    std::string integration_result;
    std::string duration;
};
void saveResults(const std::string &file_name,const std::vector<results> &results);

// Functions that contain both the domains and the functions to integrate over them
void uniDimIntegration(const auto& f);
void circleIntegration(const auto& f);
void sphereIntegration(const auto& f);
void rectangularIntegration(const auto& f);
void parallelepipedIntegration(const auto& f);
void fiveDimIntegration(const auto& f);
void fourDimIntegration(const auto& f);
void eightDimIntegration(const auto& f);
void twelveDimIntegration(const auto& f);

// Function that call all the others
void runBenchmarks();


#endif //MONTECARLO_1_BENCHMARKS_HPP