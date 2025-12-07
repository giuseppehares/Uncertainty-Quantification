#ifndef DISTRIBUTION_TPP
#define DISTRIBUTION_TPP

#include "distribution.hpp"

// Uniform
template <typename T, typename Engine>
Uniform<T, Engine>::Uniform(T a, T b) : dist(a,b) {}

template <typename T, typename Engine>
T Uniform<T, Engine>::operator()(Engine& engine) {
    return dist(engine);
}

/*template <typename T, typename Engine>
void Uniform<T, Engine>::setRange(T a, T b) {
    dist.param(typename std::uniform_real_distribution<T>::param_type(a, b));    //range set
}
    */


// Normal
template <typename T, typename Engine>
Normal<T, Engine>::Normal(T mean, T stddev) : dist(mean, stddev) {}

template <typename T, typename Engine>
T Normal<T, Engine>::operator()(Engine& engine) {
    return dist(engine);
}

/*
template <typename T, typename Engine>
void Normal<T, Engine>::setParams(T mean, T stddev) {
    dist.param(typename std::normal_distribution<T>::param_type(mean, stddev));   //param set
}
*/

//Implement exp.
template <typename T, typename Engine>
Exponential<T,Engine>::Exponential(T lambda)
    : dist(lambda) {}

template <typename T, typename Engine>
T Exponential<T,Engine>::operator()(Engine& engine) {
    return dist(engine);
}

/*
template <typename T, typename Engine>
void Exponential<T, Engine>::setLambda(T lambda) {
    dist.param(typename std::exponential_distribution<T>::param_type(lambda));   //lambda set
}
    */

#endif
