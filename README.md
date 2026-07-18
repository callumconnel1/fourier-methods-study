# Fourier Methods Study

A research project investigating accuracy-controlled numerical methods for
European option pricing under characteristic-function models.

The project compares:

- Black--Scholes closed-form pricing
- Heston direct Fourier quadrature
- Carr--Madan FFT pricing
- COS pricing
- Numerical and transform-domain Greeks
- Accuracy, convergence, interpolation error, and runtime

The core pricing implementations are written in C++, with Python used for
experiments, data handling, validation, plotting, and eventual Pybind11
bindings.

## Status

Work in progress.

Current milestone:

- [x] Black--Scholes call and put pricing
- [x] Black--Scholes Greeks
- [x] Basic edge-case handling
- [x] Automated Black--Scholes validation suite
- [x] Heston characteristic function
- [ ] Direct Heston quadrature
- [ ] Carr--Madan direct inversion
- [ ] Carr--Madan FFT
- [ ] COS method
- [ ] Accuracy-controlled benchmarks
- [ ] Python bindings
- [ ] Research paper

## Research objective

The main research question is:

> When Carr--Madan FFT, COS, and direct quadrature are required to satisfy the
> same pricing-error tolerance, which method is most efficient across different
> models, strike grids, maturities, and moneyness regimes?

The study aims to separate and measure:

- tail truncation error
- quadrature error
- periodisation and aliasing error
- strike-grid interpolation error
- floating-point error
- runtime and memory costs

## Repository structure

```text
fourier-methods-study/
├── configs/
├── data/
│   ├── raw/
│   ├── processed/
│   └── metadata/
├── include/pricing/
├── notebooks/
├── paper/
├── python/fourier_study/
├── results/
│   ├── calibration/
│   ├── prices/
│   └── timings/
├── src/
│   ├── benchmarks/
│   ├── bindings/
│   ├── data/
│   ├── methods/
│   └── models/
└── tests/
    ├── cpp/
    └── python/
```

## Requirements

- C++20-compatible compiler
- CMake
- Python 3.11 or newer
- A Python virtual environment

## Setup

Clone the repository:

```bash
git clone git@github.com:YOUR_GITHUB_USERNAME/fourier-methods-study.git
cd fourier-methods-study
```

Create and activate a virtual environment:

```bash
python3 -m venv .venv
source .venv/bin/activate
```

Install the Python package in editable mode:

```bash
python -m pip install --upgrade pip
python -m pip install -e .
```

Configure and build the C++ code:

```bash
cmake -S . -B build
cmake --build build
```

Run the C++ tests:

```bash
ctest --test-dir build --output-on-failure
```

Run the Python tests:

```bash
pytest
```

## Black--Scholes reference model

The Black--Scholes implementation is used as a closed-form reference for later
Fourier pricing methods.

For a non-dividend-paying underlying, the European call price is

```text
C = S N(d1) - K exp(-r tau) N(d2)
```

with

```text
d1 = [ln(S/K) + (r + 0.5 sigma^2) tau] / [sigma sqrt(tau)]
d2 = d1 - sigma sqrt(tau)
```

## Reproducibility

Numerical experiments should record:

- Git commit
- compiler and compiler flags
- CPU and operating system
- model parameters
- numerical method settings
- error tolerance
- runtime repetitions
- dataset snapshot and timestamp

## Paper

The accompanying paper is being developed in `paper/`.

Working title:

**Accuracy-Controlled Benchmarking of Fourier Option Pricing Methods:
Carr--Madan FFT, COS, and Direct Quadrature in C++**

## Disclaimer

This repository is for research and educational purposes only. It does not
constitute financial advice, investment advice, or a production trading system.

## License

The source code is released under the MIT License. See [LICENSE](LICENSE).
