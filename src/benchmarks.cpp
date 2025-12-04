//
// Created by domenico on 12/3/25.
//
#include "benchmarks.hpp"

//Hardcoded functions

const std::vector<size_t> n_samples_vector = {10'000, 50'000, 100'000, 500'000, 1'000'000, /*5'000'000*/};
unsigned int n_threads;

void saveResults(const std::string &filename,const std::vector<results> &results) {
    std::ofstream outfile;
    outfile.open(filename);

    // File header
    outfile << "Number of points/Integration results/Integration duration\n";

    for (const auto &result : results) {
        outfile << result.n_samples << "\t"
             << result.integration_result << "\t"
            << result.duration << "\n";
    }
    outfile.close();
}

void circleIntegration(const auto& f) {
   
    std::vector<results> circleResults; // vector to store data of type results

    Hypersphere<2> circle(5); // Circle centered in (0,0) with radius 5.;
    MontecarloIntegrator<2> integrator(circle);
    
    std::cout <<"2D Circle Integration:"<<std::endl<<std::endl;

    for (size_t n_i: n_samples_vector) {
        auto startTimer = std::chrono::high_resolution_clock::now();
        double result = integrator.integrate(f,n_i);
        auto endTimer = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTimer - startTimer);

        {
            results newLine;
            newLine.n_samples = n_i;
            newLine.integration_result = result;
            newLine.duration = duration.count();
            circleResults.push_back(newLine);
        }
/*if (PLOT && n_i == n_samples_vector.back()){
            createGnuplotScript("hsphere_samples.dat", circle);
            createFunctionGnuplotScript("hsphere_samples.dat", circle, f);            //hsphere conflict->change integrator
        }
        */

        // Printing the standard method line

        std::cout<< std::setw(12) << n_i <<" Samples"
                  << std::setw(18) << std::fixed << std::setprecision(6) << result 
                  << std::setw(18) << duration.count() << "ms" <<std::endl;
;
    }
    std::cout << "\nSaved txt file: resultsCircle.txt\n";
    saveResults("resultsCircle.txt",circleResults);
};


void sphereIntegration(const auto& g){
  
    std::vector<results> sphereResults; // vector to store data of type results

    Hypersphere<DIM> sphere(5); // Sphere centered in (0,0) with radius 5.;
    MontecarloIntegrator<DIM> integrator(sphere);
    
    std::cout <<"4D Sphere Integration:"<<std::endl<<std::endl;

    for (size_t n_i: n_samples_vector) {
        auto startTimer = std::chrono::high_resolution_clock::now();
        double result = integrator.integrate(g,n_i);
        auto endTimer = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTimer - startTimer);

        {
            results newLine;
            newLine.n_samples = n_i;
            newLine.integration_result = result;
            newLine.duration = duration.count();
            sphereResults.push_back(newLine);
        }
if (PLOT && n_i == n_samples_vector.back()){
            createGnuplotScript("hsphere_samples.dat", sphere);
            createFunctionGnuplotScript("hsphere_samples.dat", sphere, g);
        }

        // Printing the standard method line

        std::cout<< std::setw(12) << n_i <<" Samples"
                  << std::setw(18) << std::fixed << std::setprecision(6) << result 
                  << std::setw(18) << duration.count() << "ms" <<std::endl;
;
    }
    std::cout << "\nSaved txt file: resultsSphere.txt\n";
    saveResults("resultsSphere.txt",sphereResults);
}


void runBenchmarks() {
    n_threads = std::thread::hardware_concurrency();
    if (n_threads == 0) {
        // fallback
        n_threads = 16;
    }

     auto f = [](const Point<2> &x) {                                               //2D Function
        return x[0] * x[0] - x[1] * x[1];
    };

     auto g = [](const Point<DIM> &x) {                                             //4D Function
        return x[0] * x[0] - x[1] * x[1] - x[2] * x[2] - x[3] * x[3];
    };

    circleIntegration(f);
    sphereIntegration(g);
}


