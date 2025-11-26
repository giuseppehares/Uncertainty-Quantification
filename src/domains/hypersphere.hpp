#ifndef HYPERSPHERE_H
#define HYPERSPHERE_H

#include "integration_domain.hpp"
#include <utility>
#include <vector>

using namespace std;
template <size_t dim>

class Hypersphere : public IntegrationDomain<dim>{
    using Point = vector<double, dim>;
    using Bounds = vector<pair<double, double>, dim>;
public:
    HyperSphere(double rad);
    Bounds getBounds() const override;

    double getVolume() const override;

    bool isInside(const Point &point) const override;

private:
    double radius;
};

#endif //HYPERSPHERE_H