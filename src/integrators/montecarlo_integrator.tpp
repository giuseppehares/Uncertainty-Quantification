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
template <typename SamplerType, typename EngineType, typename DistributionType>
double  MontecarloIntegrator<dim>::integrate(
    const function<double(const Point<dim>&)>& f,
    int n_samples,
    EngineType& engine,
    DistributionType& distribution,
    const function<double(const Point<dim>&)>& pdf_g)
{
    
    // Asses the SamplerType
    //in the future apply correction-------> remove the pdf_g existence check because you provide it constant if not providded in the main
    
    using Sampler_check = ImportanceSampler<dim, EngineType, DistributionType>;
    
    SamplerType sampler_instance = [&]() -> SamplerType {
        if constexpr (std::is_same_v<SamplerType, Sampler_check>) {
            if (!pdf_g) {
                throw std::runtime_error("Importance Sampler needs PDF g(x).");
            }
            return SamplerType(engine, distribution, pdf_g);   //Importance Sampler
        } else {
            return SamplerType(engine, distribution);   //other sampler types
        }
    }(); 


    // Genero i punti
    auto samples = sampler_instance.generate(n_samples, this->domain);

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

// Implementazione della FAKE
template <size_t dim>
template <typename Func>
void MontecarloIntegrator<dim>::integrate_fake(
    Func&& f, 
    size_t n_samples, 
    int engineChoice, 
    int distChoice, 
    int samplingChoice, 
    OptionalPdfG<dim> pdf_g,
    double& result)
{   
    runEngineBenchmark<dim>(
        *this,           // Passa l'istanza corrente dell'integratore
        this->domain,  
        std::forward<Func>(f),
        n_samples,
        engineChoice,
        distChoice,
        samplingChoice,
        pdf_g,
        result
    );
}
