#ifndef MONTECARLO_1_INTEGRATOR_HPP
#define MONTECARLO_1_INTEGRATOR_HPP

#include <functional>
#include <vector>
#include "../domains/integration_domain.hpp"
#include "../domains/hypersphere.hpp"
#include "../domains/hypercylinder.hpp"
#include "../domains/hyperrectangle.hpp"

using namespace std;
using namespace geom;

template <size_t dim>
class Integrator {
protected:
    const IntegrationDomain<dim>& domain;

public:
    explicit Integrator(const IntegrationDomain<dim>& d) : domain(d) {}
    virtual ~Integrator() = default;
};

#endif 
