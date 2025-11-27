#include <iostream>
#include <string>
#include <stdexcept> // For std::invalid_argument
#include <memory>

#include "domains/hypersphere.hpp"
#include "domains/integration_domain.hpp"
#include "integrators/montecarlo_integrator.hpp"

// Number of points to randomly generate
#define N 10000

#define dim 3 // dimensions of the hypersphere
#define radius 10 // Radius of the hypersphere

int main() {
    unique_ptr<IntegrationDomain<dim>> domain = std::make_unique<Hypersphere<dim>>(radius);
    MontecarloIntegrator<dim> integrator();
}