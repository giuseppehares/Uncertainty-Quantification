//
// Created by Giacomo Merlo on 04/12/25.
//

#ifndef MONTECARLO_1_POLYTOPE_TPP
#define MONTECARLO_1_POLYTOPE_TPP

#include <cmath>
#include <algorithm> // For std::pow
#include "../geometry.hpp"
#include "integration_domain.hpp"
#include <vector>

using namespace geom;
using namespace std;

template <size_t dim>
PolyTope<dim>::PolyTope(vector<Point<dim>> &v)
    : vec(v){}

template<size_t dim>
Bounds<dim> PolyTope<dim>::getBounds() const{
    Bounds<dim> bounds;
    for (int i = 0; i < dim; ++i) {
        double max = vec[0][i];
        double min = vec[0][i];
        for (Point p: vec) {
            if (p[i] > max) max = p[i];
            if (p[i] < min) min = p[i];
        }
        bounds[i] = make_pair(min, max);
    }
    return bounds;
}

template<size_t dim>
double PolyTope<dim>::getVolume() const {
    Bounds<dim> bou = this->getBounds();
    double vol = 1;
    for (int i = 0; i <dim; ++i) {
        vol *= (bou[i].second - bou[i].first);
    }
    return vol;
}

template<size_t dim>
bool PolyTope<dim>::isInside(const Point<dim> &point) const {

}




#endif //MONTECARLO_1_POLYTOPE_TPP