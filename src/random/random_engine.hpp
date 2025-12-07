#ifndef RANDOM_ENGINE_HPP
#define RANDOM_ENGINE_HPP

#include <random>
#include <memory>
#include<iostream>

// mt19947, minstd_rand, xoroshiro128+


template <typename EngineType = std::mt19937>
class RandomEngine {
public:
   
    RandomEngine(unsigned int seed = 0);

    EngineType& get();

    void reseed(unsigned int seed);

private:
    EngineType engine;
};

#include "random_engine.tpp"
#endif
