
#ifndef SAMPLING_HPP
#define SAMPLING_HPP

#include <vector>
#include <fstream>
#include <typeinfo>
#include "../domains/integration_domain.hpp"
#include "../domains/hypersphere.hpp"
#include "../domains/hyperrectangle.hpp"
#include "../domains/hypercylinder.hpp"

using namespace geom;

template <size_t dim, typename EngineType, typename DistributionType>
class StandardSampler {
public:
    StandardSampler(EngineType& eng, DistributionType& dist):engine(eng), distribution(dist) {}
    std::vector<Point<dim>> generate(size_t n_samples, const IntegrationDomain<dim>& d);

private:
    EngineType& engine;
    DistributionType& distribution;
};

template <size_t dim, typename EngineType, typename DistributionType>
class StratifiedSampler {
private:
    EngineType& engine;
    DistributionType& distribution;
    size_t strata_per_dim = 10; // Default number of strata per dimension

public:
    StratifiedSampler(EngineType& eng, DistributionType& dist, size_t strata_count=10)
        : engine(eng), distribution(dist), strata_per_dim(strata_count) {}
    std::vector<Point<dim>> generate(size_t n_samples, const IntegrationDomain<dim>& d);

};

template <size_t dim, typename EngineType, typename DistributionType>
class ImportanceSampler {
private:
    EngineType& engine;
    DistributionType& distribution;
    std::function<double(const Point<dim>&)> pdf_g; 

public:
    ImportanceSampler(EngineType& eng, DistributionType& dist, 
                      std::function<double(const Point<dim>&)> g_func)
        : engine(eng), distribution(dist), pdf_g(g_func) {}
    
    // Per l'Importance Sampling, l'integratore deve cambiare la sua logica per usare i pesi,
    // o l'integratore deve ricevere i pesi.
    // L'API più semplice è far generare i punti come StandardSampler, 
    // e poi gestire i pesi a livello superiore.
    std::vector<Point<dim>> generate(
        size_t n_samples, const IntegrationDomain<dim>& d); 
};

#include "sampling.tpp"
#endif
