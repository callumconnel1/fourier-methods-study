#pragma once
#include <complex>

namespace pricing{

    struct HestonParameters{

        double v0;
        double kappa;
        double theta;
        double xi;
        double rho;
    };

    std::complex<double> heston_cf(
      
        std::complex<double> u,
        double S,
        double r,
        double q,
        double tau,
        const HestonParameters& params
    );
}