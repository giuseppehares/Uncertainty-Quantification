#ifndef RANDOM_ENGINE_TPP
#define RANDOM_ENGINE_TPP

#include "random_engine.hpp"

template <typename EngineType>
RandomEngine<EngineType>::RandomEngine(unsigned int seed) {
    if(seed == 0)
        engine.seed(std::random_device{}()); // casual seed
    else
        engine.seed(seed);                   // specified seed
}

template <typename EngineType>
EngineType& RandomEngine<EngineType>::get() {
    return engine;
}
template <typename EngineType>
void RandomEngine<EngineType>::reseed(unsigned int seed) { engine.seed(seed); }


#endif
