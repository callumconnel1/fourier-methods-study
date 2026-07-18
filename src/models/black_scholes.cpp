#include "pricing/black_scholes.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>


namespace pricing {

    double normal_cdf(double x){
        return 0.5 * std::erfc(-x / sqrt(2.0));
    }

    double standard_normal_pdf(double x){
        constexpr double inverse_sqrt_two_pi = 0.39894228040143267794;

        return inverse_sqrt_two_pi * std::exp(-0.5 * x * x);
    }


    double bs_call(double S, double K, double r, double sigma, double tau){

        double C {};
        double sqrt_tau = sqrt(tau);

        if(S <= 0.0){
            throw std::invalid_argument("Spot price must be a positive non-zero number.");
        }

        if(K <= 0.0){
            throw std::invalid_argument("Strike price must be a positive non-zero number.");
        }

        if(sigma < 0.0){
            throw std::invalid_argument("Volatility must be a non-zero number.");
        }

        if(tau < 0.0){
            throw std::invalid_argument("Time to maturity cannot be a negative number");
        }

        if(tau == 0.0){
            return std::max(S - K, 0.0);
        }

        if(sigma == 0.0){
            const double discounted_K = K * exp(-r * tau);

            return std::max(S - discounted_K, 0.0);
        }

        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        const double d_2 = d_1 - sigma * sqrt(tau);

        C = S * normal_cdf(d_1) - K * exp(-r * tau) * normal_cdf(d_2);

        return C;
    }

    double bs_put(double S, double K, double r, double sigma, double tau){

        double P {};
        double sqrt_tau = sqrt(tau);

        if(S <= 0.0){
            throw std::invalid_argument("Spot price must be a positive non-zero number.");
        }

        if(K <= 0.0){
            throw std::invalid_argument("Strike price must be a positive non-zero number.");
        }

        if(sigma < 0.0){
            throw std::invalid_argument("Volatility must be a non-zero number.");
        }

        if(tau < 0.0){
            throw std::invalid_argument("Time to maturity cannot be a negative number");
        }

        if(tau == 0.0){
            return std::max(K - S, 0.0);
        }

        if(sigma == 0.0){
            const double discounted_K = K * exp(-r * tau);

            return std::max(discounted_K - S, 0.0);
        }

        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        const double d_2 = d_1 - sigma * sqrt(tau);

        P = -S * normal_cdf(-d_1) + K * exp(-r * tau) * normal_cdf(-d_2);

        return P;
    }



    // Calculate greeks
    double delta_c(double S, double K, double r, double sigma, double tau){

        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        
        return normal_cdf(d_1);
    }

    double delta_p(double S, double K, double r, double sigma, double tau){

        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
         
        return normal_cdf(d_1) - 1;
    }

    double gamma(double S, double K, double r, double sigma, double tau){
        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        return standard_normal_pdf(d_1) / (S * sigma * sqrt(tau));
    }

    double vega(double S, double K, double r, double sigma, double tau){
        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        return standard_normal_pdf(d_1) * S * sqrt_tau;
    }

    double theta_c(double S, double K, double r, double sigma, double tau){
        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        const double d_2 = d_1 - sigma * sqrt(tau);
        return(-S * standard_normal_pdf(d_1) * sigma) / (2 * sqrt_tau) - r * K * exp(-r * tau) * normal_cdf(d_2);
    }

    double theta_p(double S, double K, double r, double sigma, double tau){
        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        const double d_2 = d_1 - sigma * sqrt(tau);
        return(-S * standard_normal_pdf(d_1) * sigma) / (2 * sqrt_tau) + r * K * exp(-r * tau) * normal_cdf(-d_2);
    }

    double rho_c(double S, double K, double r, double sigma, double tau){
        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        const double d_2 = d_1 - sigma * sqrt(tau);
        return K * tau * exp(-r * tau) * normal_cdf(d_2);
    }
    double rho_p(double S, double K, double r, double sigma, double tau){
        double sqrt_tau = sqrt(tau);
        const double d_1 = (std::log(S / K) + (r + 0.5 * sigma*sigma) * tau) / (sigma * sqrt_tau);
        const double d_2 = d_1 - sigma * sqrt(tau);
        return -K * tau * exp(-r * tau) * normal_cdf(-d_2);
    }

}