#ifndef MONTECARLO_1_INTEGRATOR_HPP
#define MONTECARLO_1_INTEGRATOR_HPP

#include <random>
#include <functional>
#include <array>
#include <iostream>

#include "../domains/integration_domain.hpp"

using namespace std;

template <size_t dim>
class Integrator {
protected:
    const IntegrationDomain<dim>& domain;

    vector<mt19937> randomizer;

    array<vector<double>, dim> initializeRandomizer(int numbers, const Domain &domain)
    {
        //Inizializzo i seed per i generatori di numeri casuali
        seed_seq seq{1, 2, 3, 4, 5};
        vector<uint32_t> seeds(dim);
        seq.generate(seeds.begin(), seeds.end());

        //Creo 'dim' generatori indipendenti (uno per ogni dimensione)
        array<mt19937, dim> engines;
        for (size_t i = 0; i < dim; ++i)
            engines[i].seed(seeds[i]);

        //Creo un array di distribuzioni uniformi (una per ogni dimensione)
        array<uniform_real_distribution<double>, dim> distributions;
        for (size_t i = 0; i < dim; ++i)
        {
            auto bounds = domain.getBounds(i); // ritorna pair<double,double>
            distributions[i] = uniform_real_distribution<double>(bounds.first,
                                                                    bounds.second);
        }

        //Array di vettori: per ogni dimensione, un vettore di 'numbers' valori
        array<vector<double>, dim> random_numbers;
        for (size_t i = 0; i < dim; ++i)
            random_numbers[i].resize(numbers);

        //Apro file di output
        ofstream outfile("numbers.dat");

        //Genero 'numbers' punti nel dominio, uno per riga
        for (int j = 0; j < numbers; ++j)
        {
            for (size_t i = 0; i < dim; ++i)
            {
                double x = distributions[i](engines[i]); 
                random_numbers[i][j] = x;
                outfile << x;
                if (i + 1 < dim)
                    outfile << ' ';
            }
            outfile << '\n';
        }

        return random_numbers;
    }

public:
    explicit Integrator(const IntegrationDomain<dim> &d) : domain(d) {}

    virtual ~Integrator() = default;
};

#endif // MONTECARLO_1_INTEGRATOR_HPP                    