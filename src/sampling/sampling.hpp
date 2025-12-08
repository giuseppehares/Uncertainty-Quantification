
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
class Sampler {
public:
    Sampler(EngineType& eng, DistributionType& dist);
    std::vector<Point<dim>> generate(size_t n_samples, const IntegrationDomain<dim>& domain);

private:
    EngineType& engine;
    DistributionType& distribution;
};

#include "sampling.tpp"
#endif
