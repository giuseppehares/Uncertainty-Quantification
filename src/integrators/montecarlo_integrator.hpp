#ifndef MONTECARLO_1_MONTECARLO_INTEGRATOR_HPP
#define MONTECARLO_1_MONTECARLO_INTEGRATOR_HPP

#include "integrator.hpp"
#include "../sampling/sampling.hpp"
#include "../random/random_engine.hpp"
#include "../random/distribution.hpp"
#include <functional>
#include <vector>

template <size_t dim>
class MontecarloIntegrator : public Integrator<dim> {
public:
    explicit MontecarloIntegrator(const IntegrationDomain<dim>& d);

    template <typename EngineType, typename DistributionType>
    double integrate(const std::function<double(const geom::Point<dim>&)>& f,
                     int n_samples,
                     EngineType& engine,
                     DistributionType& distribution);
};

#include "montecarlo_integrator.tpp"
#endif 