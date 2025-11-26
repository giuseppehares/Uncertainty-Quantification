#ifndef MONTECARLO_1_INTEGRATION_DOMAIN_HPP
#define MONTECARLO_1_INTEGRATION_DOMAIN_HPP

#include <array>

using namespace std;

template <size_t dim>
class IntegrationDomain {
public:

    using Point = array<double, dim>;
    using Bounds = array<pair<double, double>, dim>;

    // returns the boundaries o f each dimension of the integration domain
    virtual Bounds getBounds() const = 0;

    // returns the volume of the integration domain
    virtual double getVolume() const = 0;

    // returns true if the given point is inside the integration domain
    virtual bool isInside(const Point &point) const = 0;

    virtual ~IntegrationDomain() = default;

};

#endif //MONTECARLO_1_INTEGRATION_DOMAIN_HPP