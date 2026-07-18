#include "pricing/heston.hpp"
#include <iostream>

int main(){

    pricing::HestonParameters params{
        .v0 = 0.04,
        .kappa = 2.0,
        .theta = 0.04,
        .xi = 0.3,
        .rho = -0.7
    };

    double S = 100.0;
    double r = 0.05;
    double q = 0.0;
    double tau = 1.0;

    using complex = std::complex<double>;
    const complex i {0.0, 1.0};


    const complex u_pos {1.5, 0.0};
    const complex u_neg {-1.5, 0.0};

    const auto phi_pos =
        pricing::heston_cf(u_pos, S, r, q, tau, params);

    const auto phi_neg =
        pricing::heston_cf(u_neg, S, r, q, tau, params);

    std::cout << phi_neg << '\n';
    std::cout << std::conj(phi_pos) << '\n';

    const complex u = {1.5, 0};
    const auto act_lim = std::exp(i*u*std::log(S));


    for(double i = 1.0; i <= 100; i++){
        const auto phi_0 = pricing::heston_cf({i, 0.0}, S, r, q, tau, params);
        std::cout << phi_0 << '\n';
    } 
    

}

    

