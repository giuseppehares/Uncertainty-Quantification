#include "montecarlo_integrator.hpp"
#include <vector>
#include <fstream>

// Costruttore
template <size_t dim>
MontecarloIntegrator<dim>::MontecarloIntegrator(const IntegrationDomain<dim> &d)
    : Integrator<dim>(d) {}

// Funzione di integrazione Monte Carlo
template <size_t dim>
double MontecarloIntegrator<dim>::integrate(
    const std::function<double(const Point<dim>&)>& f,
    int n_samples)
{
    // Genero n_samples punti casuali nel dominio
    std::vector<Point<dim>> points = this->initializeRandomizer(n_samples, this->domain);

    // Somma dei valori della funzione nei punti generati
    double sum = 0.0;
    for (const auto& p : points) {
        sum += f(p);
    }

    // Calcolo volume del dominio
    double volume = this->domain.volume();

    // Restituisco l’integrale stimato
    return (sum / n_samples) * volume;
}

// Esplicita istanziazione per evitare problemi di linking con template
template class MontecarloIntegrator<1>;
template class MontecarloIntegrator<2>;
template class MontecarloIntegrator<3>;
// Aggiungere altre dimensioni se necessario
