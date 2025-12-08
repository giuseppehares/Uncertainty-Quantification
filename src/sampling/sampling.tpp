// SAMPLER.TPP
#include "sampling.hpp"

template <size_t dim, typename EngineType, typename DistributionType>
Sampler<dim, EngineType, DistributionType>::Sampler(EngineType& eng, DistributionType& dist)
    : engine(eng), distribution(dist) {}

template <size_t dim, typename EngineType, typename DistributionType>
std::vector<Point<dim>> Sampler<dim, EngineType, DistributionType>::generate(
    size_t n_samples, const IntegrationDomain<dim>& domain)
{
    std::vector<Point<dim>> points;
    points.reserve(n_samples);

    // Scegli il file in base al tipo di dominio
    std::ofstream outfile;
    if(typeid(domain) == typeid(Hypersphere<dim>)) outfile.open("hsphere_samples.dat");
    else if(typeid(domain) == typeid(HyperCylinder<dim>)) outfile.open("cylinder_samples.dat");
    else if(typeid(domain) == typeid(HyperRectangle<dim>)) outfile.open("hrectangle_samples.dat");
    else outfile.open("generic_samples.dat");

    for(size_t i=0; i<n_samples; ++i){
        Point<dim> p;
        for(size_t d=0; d<dim; ++d)
            p[d] = distribution(engine);

        if(domain.isInside(p)){
            points.push_back(p);
            for(size_t d=0; d<dim; ++d){
                outfile << p[d];
                if(d+1 < dim) outfile << ' ';
            }
            outfile << "\n";
        }
    }

    return points;
}
