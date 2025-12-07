#ifndef DISTRIBUTION_HPP
#define DISTRIBUTION_HPP

#include <random>

//Currently Uniform, Normal and Exponential

// Uniform
template <typename T, typename Engine>
class Uniform {
public:
    Uniform(T a = 0.0, T b = 1.0);  
    T operator()(Engine& engine); 

    // void setRange(T a, T b);            //runtime range set

private:
    std::uniform_real_distribution<T> dist;
};

// Normal
template <typename T, typename Engine>
class Normal {
public:
    Normal(T mean = 0.0, T stddev = 1.0);
    T operator()(Engine& engine);

   // void setParams(T mean, T stddev);   //runtime param set

private:
    std::normal_distribution<T> dist;
};

//Exponential
template <typename T, typename Engine>
class Exponential {                             
public:
    Exponential(T lambda = 1.0);
    
    T operator()(Engine& engine); 

   // void setLambda(T lambda);            //runtime lambda set
   
private:
    std::exponential_distribution<T> dist;

};

#include "distribution.tpp"
#endif

