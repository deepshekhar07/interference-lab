// Circular aperture focused by a lens: the focal plane shows an Airy pattern
// whose first dark ring has radius r = 1.22 * lambda * f / D.
#include "bench.hpp"
#include "field.hpp"
#include "iris.hpp"
#include "thin_lens.hpp"
#include <cmath>
#include <cstdio>
#include <vector>

int main()
{
    const int N = 1024;
    const double dx = 10e-6, lambda = 633e-9;
    const double D = 2e-3, f = 0.5;

    Field field(N, dx, lambda);
    for (auto &e : field.Ex) e = 1.0;          // plane wave

    Bench bench;
    bench.add<Iris>(0.0, D / 2);
    bench.add<ThinLens>(0.0, f, 25e-3);
    bench.run(field, 0.0, f);

    // azimuthal average of intensity in rings one pixel wide
    const int bins = N / 2;
    std::vector<double> sum(bins, 0.0);
    std::vector<int> cnt(bins, 0);
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
        {
            int b = static_cast<int>(std::hypot(field.x(j), field.y(i)) / dx + 0.5);
            if (b < bins) { sum[b] += field.intensity(i, j); ++cnt[b]; }
        }
    std::vector<double> profile(bins);
    for (int b = 0; b < bins; ++b)
        profile[b] = cnt[b] ? sum[b] / cnt[b] : 0.0;

    // first local minimum, refined with a parabola through its neighbours
    int m = 1;
    while (m + 1 < bins && !(profile[m] < profile[m - 1] && profile[m] <= profile[m + 1]))
        ++m;
    double a = profile[m - 1], b = profile[m], c = profile[m + 1];
    double offset = 0.5 * (a - c) / (a - 2 * b + c);
    double rSim = (m + offset) * dx;

    double rTh = 1.22 * lambda * f / D;
    double err = std::abs(rSim - rTh) / rTh;
    std::printf("[%s] first dark ring: got %.2f um, expected %.2f um (%.2f%%)\n",
                err < 0.03 ? "PASS" : "FAIL", rSim * 1e6, rTh * 1e6, 100 * err);
    return err < 0.03 ? 0 : 1;
}
