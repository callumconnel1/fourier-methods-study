#include "pricing/heston.hpp"
#include <cmath>
#include <complex>

namespace pricing{

    std::complex<double> heston_cf(std::complex<double> u, double S,
        double r, double q, double tau, const HestonParameters& params){

        using complex = std::complex<double>;
        const complex i {0.0, 1.0};

        const complex a = params.kappa - params.rho * params.xi * i * u;
        const complex d = std::sqrt(a*a + params.xi*params.xi*(u*u + i*u));
        const complex g = (a-d)/(a+d);

        const complex D = ((a-d)/(params.xi*params.xi))*((1.0 - std::exp(-d*tau))/(1.0 - g*std::exp(-d*tau)));
        const complex C =((params.kappa * params.theta) / (params.xi * params.xi))*((a - d) * tau-2.0 * std::log((1.0 - g * std::exp(-d * tau))/(1.0 - g)));
        return std::exp(i*u*(std::log(S) + (r-q)*tau) + C + D*params.v0);
        
    }
}