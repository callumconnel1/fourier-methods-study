#pragma once

namespace pricing {
    
// Standard normal distribution
[[nodiscard]] double normal_cdf(double x);
[[nodiscard]] double standard_normal_pdf(double x);

// Black–Scholes option pricing
[[nodiscard]] double bs_call(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double bs_bull(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

// First- and second-order Greeks
[[nodiscard]] double delta_c(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double delta_p(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double gamma(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double vega(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double theta_c(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double theta_p(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double rho_c(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

[[nodiscard]] double rho_p(
    double S,
    double K,
    double r,
    double sigma,
    double tau
);

} // namespace pricing