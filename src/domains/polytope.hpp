//
// Created by Giacomo Merlo on 04/12/25.
//

#ifndef MONTECARLO_1_POLYTOPE_H
#define MONTECARLO_1_POLYTOPE_H

#include "integration_domain.hpp"
#include "../geometry.hpp"
#include <vector>

template <size_t dim>
class PolyTope : public IntegrationDomain<dim> {
public:

    PolyTope(vector<Point<dim>> &v);


    geom::Bounds<dim> getBounds() const override;


    double getVolume() const override;


    bool isInside(const geom::Point<dim> &p) const override;

private:
    vector<Point<dim>> vec;
};

#include "polytope.tpp"

#endif //MONTECARLO_1_POLYTOPE_H