#ifndef MONTECARLO_1_CYLINDER_HPP
#define MONTECARLO_1_CYLINDER_HPP

#include "integration_domain.hpp"
#include "../geometry.hpp"
#include <cmath>

template <size_t dim>
class Cylinder : public IntegrationDomain<dim> {
public:
    Cylinder(double rad, double h);
    Bounds<dim> getBounds() const override;
    double getVolume() const override;
    bool isInside(const Point<dim> &p) const override;
private:
    double radius;
    double height;
};

#include "3Dcylinder.tpp"
#endif //MONTECARLO_1_CYLINDER_HPP