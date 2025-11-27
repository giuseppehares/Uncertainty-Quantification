#ifndef MONTECARLO_1_HYPERRECTANGLE_HPP
#define MONTECARLO_1_HYPERRECTANGLE_HPP

#include "integration_domain.hpp"
#include <utility>
#include "../geometry.hpp"
using namespace std;
using namespace geom;

template <size_t dim>
class HyperRectangle : public IntegrationDomain<dim>{
public:
    HyperRectangle(double a, double b);

    Bounds<dim> getBounds() const override;

    double getVolume() const override;

    bool isInside(const Point<dim> &point) const override;
private:
    double a;
    double b;
};

#include "hyperRectangle.tpp"

#endif //MONTECARLO_1_HYPERRECTANGLE_HPP