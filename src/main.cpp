#include <iostream>
#include <string>
#include <stdexcept> // For std::invalid_argument
#include <memory>

#include "domains/hypersphere.hpp"
#include "domains/integration_domain.hpp"
#include "integrators/montecarlo_integrator.hpp"

// Number of points to randomly generate
#define N 1000000

#define dim 1 // dimensions of the hypersphere
#define radius 10 // Radius of the hypersphere

int main() {
    unique_ptr<IntegrationDomain<dim>> domain = std::make_unique<Hypersphere<dim>>(radius);

    auto f = [](const Point<1> &p) {
        return p[0]*p[0];
    };

    Hypersphere<1> myDom(radius);

    MontecarloIntegrator<dim> integrator(myDom);
    double result = integrator.integrate(f, N);
    std::cout << result << std::endl;
}