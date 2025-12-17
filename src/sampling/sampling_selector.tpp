#include "sampling_selector.hpp" 

using namespace geom;
using namespace std;

// --- Livello 3: Selettore del Sampler (Il punto di integrazione) ---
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
    double& result) 
{
    switch (samplingChoice) {
        case 1: // Standard Sampling
        {
            using SamplerType = StandardSampler<dim, Engine, Dist>;
            result = integrator.template integrate<SamplerType>(f, n_samples, engine, dist, pdf_g);
            break;
        }
        case 2: // Stratified Sampling
        {
            using SamplerType = StratifiedSampler<dim, Engine, Dist>;
            result = integrator.template integrate<SamplerType>(f, n_samples, engine, dist, pdf_g);
            break;
        }
        case 3: // Importance Sampling
        {
            using SamplerType = ImportanceSampler<dim, Engine, Dist>;
            result = integrator.template integrate<SamplerType>(f, n_samples, engine, dist, pdf_g);
            break;
        }
        default:
            throw runtime_error("Sampling choice not valid.");
    }
}


// --- Livello 2: Selettore della Distribution ---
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
    double& result) 
{
    // Definisci qui tutte le istanze di distribuzione supportate
    std::uniform_real_distribution<double> dist_uniform(-1.0, 1.0);
    // Esempio: assumiamo che tu voglia una normale con parametri fissi
    std::normal_distribution<double> dist_normal(-1.0, 1.0);
    std::exponential_distribution<double> dist_exp(1.0);

    switch (distChoice) {
        case 1: // Uniform Distribution
            // Chiama il Livello 3 (Sampler) con Dist fissata
            runSamplerBenchmark<dim>(integrator, domain, f, n_samples, 
                                     engine, dist_uniform, samplingChoice, pdf_g, result);
            break;
        case 2: // Normal Distribution
            runSamplerBenchmark<dim>(integrator, domain, f, n_samples, 
                                     engine, dist_normal, samplingChoice, pdf_g, result);
            break;
        case 3: // Exponential Distribution
            runSamplerBenchmark<dim>(integrator, domain, f, n_samples, 
                                     engine, dist_exp, samplingChoice, pdf_g, result);
            break;
        default:
            throw runtime_error("Distribution choice not valid.");
    }
}


// --- Livello 1: Selettore dell'Engine (Il punto di contatto del Main) ---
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
    double& result) 
{
    // Definisci qui tutte le istanze dei motori supportati

    //CASCADE ENTRY POINT
    std::mt19937 engine_mt;
    std::ranlux24 engine_ranlux;

    switch (engineChoice) {
        case 1: // MT19937 Engine
            // Chiama il Livello 2 (Distribution) con Engine fissato
            runDistributionBenchmark<dim>(integrator, domain, f, n_samples, 
                                          engine_mt, distChoice, samplingChoice, pdf_g, result);
            break;
        case 2: // RanLux24 Engine
            runDistributionBenchmark<dim>(integrator, domain, f, n_samples, 
                                          engine_ranlux, distChoice, samplingChoice, pdf_g, result);
            break;
        default:
            throw runtime_error("Engine choice not valid.");
    }
}