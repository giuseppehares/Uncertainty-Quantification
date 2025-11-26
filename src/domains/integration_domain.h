#ifndef MONTECARLO_1_INTEGRATION_DOMAIN_H
#define MONTECARLO_1_INTEGRATION_DOMAIN_H


#ifndef MONTECARLO_1_INTEGRATION_DOMAIN_H
#define MONTECARLO_1_INTEGRATION_DOMAIN_H

#include <vector>

class IntegrationDomain {
public:
    // returns the boundaries of each dimension of the integration domain
    virtual Vector<pair<double, double>> getBounds() = 0;

    // returns the volume of the integration domain
    virtual double getVolume() const = 0;

    // returns true if the given point is inside the integration domain
    virtual bool isInside(const Vector<double>& point) const = 0;

    virtual ~IntegrationDomain() = default;

}

#endif //MONTECARLO_1_INTEGRATION_DOMAIN_H