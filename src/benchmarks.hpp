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

#include <fstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <vector>
#include <string>
#include <functional>
#include <thread>
#include <cmath>

// Struct used to write through the save results function the results in a file of name file_name
struct results {
    size_t n_samples;
    std::string integration_result;
    std::string duration;
};
void saveResults(const std::string &file_name,const std::vector<results> &results);

// Functions that contain both the domains and the functions to integrate over them
void uniDimIntegration();
void circleIntegration();
void sphereIntegration();
void rectangularIntegration();
void parallelepipedIntegration();
void fiveDimIntegration();
void fourDimIntegration();
void eightDimIntegration();
void twelveDimIntegration();

// Function that call all the others
void benchmarks();


#endif //MONTECARLO_1_BENCHMARKS_HPP