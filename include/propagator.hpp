#pragma once
#include "field.hpp"
#include <fftw3.h>

// Free-space propagation by the angular spectrum method:
//   E(z) = IFFT( FFT(E(0)) * exp(i z sqrt(k^2 - kx^2 - ky^2)) )
// H is band-limited to avoid aliasing over long distances.
// FFTW plans and the transfer function are built once and reused.
class Propagator
{
public:
    explicit Propagator(int N);
    ~Propagator();
    Propagator(const Propagator &) = delete;
    Propagator &operator=(const Propagator &) = delete;

    int size() const { return n_; }
    void propagate(Field &field, double z);

private:
    void propagateComponent(std::vector<cdouble> &E, const std::vector<cdouble> &H);

    int n_;
    fftw_complex *buf_;
    fftw_plan forward_, backward_;

    // transfer function for the last (z, dx, lambda)
    std::vector<cdouble> H_;
    double lastZ_ = 0, lastDx_ = 0, lastLambda_ = 0;
};
