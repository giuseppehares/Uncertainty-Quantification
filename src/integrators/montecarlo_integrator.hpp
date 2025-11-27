#ifndef MONTECARLO_1_MONTECARLO_INTEGRATOR_HPP
#define MONTECARLO_1_MONTECARLO_INTEGRATOR_HPP

#include "integrator.hpp"
#include "../domains/integration_domain.hpp"
#include <functional>

template <size_t dim>
class MontecarloIntegrator : public Integrator<dim> {
public:
    explicit MontecarloIntegrator(const IntegrationDomain<dim> &d);

    // Calcola l'integrale di una funzione 'f' usando Monte Carlo
    double integrate(const std::function<double(const Point<dim>&)>& f, int n_samples);
};

#endif // MONTECARLO_1_MONTECARLO_INTEGRATOR_HPP
