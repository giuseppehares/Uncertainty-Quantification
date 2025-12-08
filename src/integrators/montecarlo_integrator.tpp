#include "montecarlo_integrator.hpp"
#include <vector>
#include <iostream>

using namespace geom;
using namespace std;

template <size_t dim>
MontecarloIntegrator<dim>::MontecarloIntegrator(const IntegrationDomain<dim>& d)
    : Integrator<dim>(d) {}

// Funzione template di integrazione Monte Carlo
template <size_t dim>
template <typename EngineType, typename DistributionType>
double MontecarloIntegrator<dim>::integrate(
    const function<double(const Point<dim>&)>& f,
    int n_samples,
    EngineType& engine,
    DistributionType& distribution)
{
    // Creo un sampler per questa combinazione engine/distribution
    Sampler<dim, EngineType, DistributionType> sampler(engine, distribution);

    // Genero i punti
    auto samples = sampler.generate(n_samples, this->domain);

    // Calcolo la somma dei valori della funzione
    double sum = 0.0;
    for (const auto& p : samples)
        sum += f(p);
        
    //isInside check done by the sampler

    // Calcolo volume del dominio
    double volume = this->domain.getVolume();

    // Restituisco integrale stimato
    return (sum / n_samples) * volume;
}
