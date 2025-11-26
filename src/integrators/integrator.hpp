#ifndef MONTECARLO_1_INTEGRATOR_HPP
#define MONTECARLO_1_INTEGRATOR_HPP

#include <random>
#include <functional>
#include <array>

#include "../domains/integration_domain.hpp"

template <size_t dim>
class Integrator {
protected:
    const IntegrationDomain<dim>& domain;

    std::vector<std::mt19937> randomizer;

    void initializeRandomizer() {
    }

public:
    explicit AbstractIntegrator(const IntegrationDomain &d) : domain(d) {}

    virtual ~AbstractIntegrator() = default;
};

#endif // MONTECARLO_1_INTEGRATOR_HPP