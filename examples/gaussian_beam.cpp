// Propagates a Gaussian beam in 25 cm steps and compares its radius with theory.
#include "beam.hpp"
#include "field.hpp"
#include "image_io.hpp"
#include "propagator.hpp"
#include <chrono>
#include <cstdio>

int main()
{
    const int N = 512;
    const double dx = 10e-6;           // 5.12 mm window
    const double lambda = 633e-9;      // HeNe
    const double w0 = 0.4e-3;

    Field field(N, dx, lambda);
    makeGaussianBeam(field, w0);
    Propagator prop(N);

    std::printf("%8s %14s %14s %10s\n", "z (m)", "sim w (mm)", "theory w (mm)", "error %");
    const double step = 0.25;
    for (int s = 0; s <= 8; ++s)
    {
        double z = s * step;
        double wSim = field.rmsWidthX();
        double wTh = gaussianRadiusAt(w0, lambda, z);
        std::printf("%8.2f %14.4f %14.4f %10.3f\n", z, wSim * 1e3, wTh * 1e3,
                    100.0 * (wSim - wTh) / wTh);

        char name[64];
        std::snprintf(name, sizeof(name), "beam_z%.2f.ppm", z);
        saveIntensityPPM(name, field.intensityMap(), N);

        auto t0 = std::chrono::steady_clock::now();
        prop.propagate(field, step);
        auto t1 = std::chrono::steady_clock::now();
        if (s == 0)
            std::printf("(one propagation step on %dx%d took %.1f ms)\n", N, N,
                        std::chrono::duration<double, std::milli>(t1 - t0).count());
    }
    return 0;
}
