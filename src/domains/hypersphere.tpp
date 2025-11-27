#include <cmath>
#include "../geometry.hpp"
#include "integration_domain.hpp"

using namespace geom;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template <size_t dim>
Hypersphere<dim>::Hypersphere(double rad):
    radius(rad)
{}


template <size_t dim>
auto Hypersphere<dim>::getBounds() const -> Bounds<dim> {
    Bounds<dim> bounds;
    for(size_t i = 0; i < dim; ++i)
        bounds[i] = make_pair(-radius, radius);
    return bounds;
}

template <size_t dim>
double Hypersphere<dim>::getVolume() const{
    return (std::pow(M_PI, dim / 2.0) / std::tgamma(dim / 2.0 + 1.0)) * std::pow(radius, static_cast<double>(dim));
}
template <size_t dim>
bool Hypersphere<dim>::isInside(const Point<dim> &point) const{
    double norm = 0;
    for(size_t k = 0; k<dim; ++k){
        norm+=std::pow(point[k], 2);
    }
    if(std::sqrt(norm)<= radius){
        return true;
    }
    else return false;
}