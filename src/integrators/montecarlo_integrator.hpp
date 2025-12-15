#ifndef MONTECARLO_1_MONTECARLO_INTEGRATOR_HPP
#define MONTECARLO_1_MONTECARLO_INTEGRATOR_HPP

#include "integrator.hpp"
#include "../sampling/sampling.hpp"
#include "../sampling/sampling_selector.hpp"
//#include "../random/random_engine.hpp"
//#include "../random/distribution.hpp"
#include <functional>
#include <vector>

template <size_t dim>
class MontecarloIntegrator : public Integrator<dim> {
public:
    explicit MontecarloIntegrator(const IntegrationDomain<dim>& d);

    //add samplertype
    template <typename SamplerType, typename EngineType, typename DistributionType>
    double integrate(const std::function<double(const geom::Point<dim>&)>& f,
                     int n_samples,
                     EngineType& engine,
                     DistributionType& distribution,
                     //if defined, g(x)
                     const std::function<double(const geom::Point<dim>&)>& pdf_g = nullptr);

    // --- 2. INTEGRATE FAKE 
    // Accetta gli INT, chiama runEngineBenchmark, che a sua volta richiamerà il Core.
    //i need this to bypass the benchmark
    template <typename Func>
    void integrate_fake(Func&& f, 
                     size_t n_samples, 
                     int engineChoice, 
                     int distChoice, 
                     int samplingChoice, 
                     OptionalPdfG<dim> pdf_g,
                     double& result); //----> in case you want Importance
    
    // ...
};

#include "montecarlo_integrator.tpp"
#endif 