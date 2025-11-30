#include <cmath>
#include "../geometry.hpp"
#include "integration_domain.hpp"

using namespace geom;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template <size_t dim>
Cylinder<dim>::Cylinder(double rad, double h)
    : radius(rad), height(h)
{
    static_assert(dim == 3, "Cylinder is only defined in 3D");
}

template <size_t dim>
auto Cylinder<dim>::getBounds() const -> Bounds<dim>{
    Bounds<dim> bounds;
    bounds[0] = make_pair(-radius, radius);
    bounds[1] = make_pair(-radius, radius);
    bounds[2] = make_pair(0.0, height);
    return bounds;
}

template <size_t dim>
double Cylinder<dim>::getVolume() const{
    return M_PI * radius * radius * height;
}


template <size_t dim>
bool Cylinder<dim>::isInside(const Point<dim> &point) const{
    double x = point[0];
    double y = point[1];
    double z = point[2];

    if (z < 0.0 || z > height) {
        return false;
    }

    double radial_dist_squared = x * x + y * y;
    return radial_dist_squared <= (radius * radius);
}