// Gaussian beam: radius must follow w(z) = w0 sqrt(1 + (z/zR)^2) and power must be conserved.
#include "beam.hpp"
#include "field.hpp"
#include "propagator.hpp"
#include <cmath>
#include <cstdio>

static int failures = 0;

static void check(bool ok, const char *what, double got, double want)
{
    std::printf("[%s] %s: got %.6g, expected %.6g\n", ok ? "PASS" : "FAIL", what, got, want);
    if (!ok) ++failures;
}

int main()
{
    const int N = 512;
    const double dx = 10e-6, lambda = 633e-9, w0 = 0.4e-3;

    Field field(N, dx, lambda);
    makeGaussianBeam(field, w0);
    Propagator prop(N);

    check(std::abs(field.rmsWidthX() - w0) / w0 < 0.01, "waist radius", field.rmsWidthX(), w0);

    const double P0 = field.totalPower();
    const double z = 1.5;   // ~1.9 zR
    prop.propagate(field, z);

    double wSim = field.rmsWidthX();
    double wTh = gaussianRadiusAt(w0, lambda, z);
    check(std::abs(wSim - wTh) / wTh < 0.02, "radius after 1.5 m", wSim, wTh);

    double P1 = field.totalPower();
    check(std::abs(P1 - P0) / P0 < 1e-3, "power conserved", P1, P0);

    prop.propagate(field, -z);
    check(std::abs(field.rmsWidthX() - w0) / w0 < 0.01, "back to waist", field.rmsWidthX(), w0);

    return failures == 0 ? 0 : 1;
}
