// SAMPLER.TPP
#include "sampling.hpp"


//------Standard Sampler--------

template <size_t dim, typename EngineType, typename DistributionType>
std::vector<Point<dim>> StandardSampler<dim, EngineType, DistributionType>::generate(
    size_t n_samples, const IntegrationDomain<dim>& domain)
{
    std::vector<Point<dim>> points;
    points.reserve(n_samples);

    // domain file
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


//------Stratified Sampler--------

template <size_t dim, typename EngineType, typename DistributionType>
std::vector<Point<dim>> StratifiedSampler<dim, EngineType, DistributionType>::generate(
    size_t n_samples, const IntegrationDomain<dim>& domain)
{
    std::vector<Point<dim>> points;
    
    size_t total_strata = 1;
    for(size_t d=0; d<dim; ++d) total_strata *= strata_per_dim;
    
    // stratum samples uniform distribution
    size_t samples_per_stratum = n_samples / total_strata;
    size_t remaining_samples = n_samples % total_strata;
    
    points.reserve(n_samples);

    // Domain File
    std::ofstream outfile;
    if(typeid(domain) == typeid(Hypersphere<dim>)) outfile.open("hsphere_stratified_samples.dat");
    else if(typeid(domain) == typeid(HyperCylinder<dim>)) outfile.open("cylinder_stratified_samples.dat");
    else if(typeid(domain) == typeid(HyperRectangle<dim>)) outfile.open("hrectangle_stratified_samples.dat");
    else outfile.open("generic_stratified_samples.dat");

    
    for (size_t i = 0; i < total_strata; ++i) {
        Point<dim> min_corner; 
        

        size_t temp_i = i;
        for (size_t d = 0; d < dim; ++d) {
            size_t stratum_index = temp_i % strata_per_dim;
            min_corner[d] = (double)stratum_index / strata_per_dim;
            temp_i /= strata_per_dim;
        }

        size_t current_samples = samples_per_stratum;
        if (i < remaining_samples) current_samples++;

        // samples generation within the stratum
        for (size_t j = 0; j < current_samples; ++j) {
            Point<dim> p;
            for (size_t d = 0; d < dim; ++d) {
                
                double uniform_val = distribution(engine); 
                p[d] = min_corner[d] + uniform_val / strata_per_dim;
            }

            if(domain.isInside(p)) {
                points.push_back(p);
                
                
                for(size_t d=0; d<dim; ++d){
                    outfile << p[d];
                    if(d+1 < dim) outfile << ' ';
                }
                outfile << "\n";
            }
        }
    }
    return points;
}

// --- ImportanceSampler ---

// --- ImportanceSampler ---
template <size_t dim, typename EngineType, typename DistributionType>
std::vector<Point<dim>> ImportanceSampler<dim, EngineType, DistributionType>::generate(
    size_t n_samples, const IntegrationDomain<dim>& domain)
{
    std::vector<Point<dim>> points;
    points.reserve(n_samples);

    // domain file
    std::ofstream outfile;
    if(typeid(domain) == typeid(Hypersphere<dim>)) outfile.open("hsphere_importance_samples.dat");
    else if(typeid(domain) == typeid(HyperCylinder<dim>)) outfile.open("cylinder_importance_samples.dat");
    else if(typeid(domain) == typeid(HyperRectangle<dim>)) outfile.open("hrectangle_importance_samples.dat");
    else outfile.open("generic_importance_samples.dat");
    
    size_t accepted_samples = 0;

    while (accepted_samples < n_samples) {
        Point<dim> p;
        // generates a sample from g(x)
        for(size_t d=0; d<dim; ++d)
            p[d] = distribution(engine); 

        if(domain.isInside(p)){
            //g(x) > 0
            if (pdf_g(p) > 1e-12) { 
                points.push_back(p);
                
               
                for(size_t d=0; d<dim; ++d){
                    outfile << p[d];
                    if(d+1 < dim) outfile << ' ';
                }
                outfile << "\n";
                
                accepted_samples++;
            }
        }
    }
    return points;
}
