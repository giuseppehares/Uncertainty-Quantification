#ifndef SAMPLING_SELECTORS_HPP
#define SAMPLING_SELECTORS_HPP

#include <functional>
#include <stdexcept>
#include "../domains/integration_domain.hpp"
#include "sampling.hpp"
#include <random>

template <size_t dim>
class MontecarloIntegrator;  //forward declaration

using namespace geom;

// Alias per la funzione g(x) opzionale
template<size_t dim>
using OptionalPdfG = const std::function<double(const geom::Point<dim>&)>&;

// Switch Cascade Declarations

// Level 3
template<size_t dim, typename Engine, typename Dist, typename Func>
void runSamplerBenchmark(
    MontecarloIntegrator<dim>& integrator,
    const IntegrationDomain<dim>& domain,
    Func&& f,
    size_t n_samples,
    Engine& engine,
    Dist& dist,
    unsigned int samplingChoice,
    OptionalPdfG<dim> pdf_g,
    double& result); 


// Level 2
template<size_t dim, typename Engine, typename Func>
void runDistributionBenchmark(
    MontecarloIntegrator<dim>& integrator,
    const IntegrationDomain<dim>& domain,
    Func&& f,
    size_t n_samples,
    Engine& engine,
    unsigned int distChoice,
    unsigned int samplingChoice,
    OptionalPdfG<dim> pdf_g,
    double& result);


// Level 1
template<size_t dim, typename Func>
void runEngineBenchmark(
    MontecarloIntegrator<dim>& integrator,
    const IntegrationDomain<dim>& domain,
    Func&& f,
    size_t n_samples,
    unsigned int engineChoice,
    unsigned int distChoice,
    unsigned int samplingChoice,
    OptionalPdfG<dim> pdf_g,
    double& result);                       //this is needed for the polytope

#include "sampling_selector.tpp"
#endif // SAMPLING_SELECTORS_HPP