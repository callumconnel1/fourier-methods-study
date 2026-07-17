#include "pricing/black_scholes.hpp"

#include <iostream>

int main()
{
    const double S = 100.0;
    const double K = 100.0;
    const double r = 0.05;
    const double sigma = 0.20;
    const double tau = 1.0;

    std::cout << "Call price: "
              << pricing::bs_call(S, K, r, sigma, tau)
              << '\n';

    std::cout << "Call delta: "
              << pricing::delta_c(S, K, r, sigma, tau)
              << '\n';

    std::cout << "Gamma: "
              << pricing::gamma(S, K, r, sigma, tau)
              << '\n';

    std::cout << "Vega: "
              << pricing::vega(S, K, r, sigma, tau)
              << '\n';

    std::cout << "Call theta: "
              << pricing::theta_c(S, K, r, sigma, tau)
              << '\n';

    std::cout << "Call rho: "
              << pricing::rho_c(S, K, r, sigma, tau)
              << '\n';

    return 0;
}