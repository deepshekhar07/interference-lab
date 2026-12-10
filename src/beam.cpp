#include "beam.hpp"
#include <cmath>

void makeGaussianBeam(Field &field, double w0, double polAngle, double power)
{
    const int N = field.N();
    const double cx = std::cos(polAngle);
    const double cy = std::sin(polAngle);

    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
        {
            double r2 = field.x(j) * field.x(j) + field.y(i) * field.y(i);
            double amp = std::exp(-r2 / (w0 * w0));
            field.ex(i, j) = amp * cx;
            field.ey(i, j) = amp * cy;
        }

    double scale = std::sqrt(power / field.totalPower());
    for (auto &e : field.Ex) e *= scale;
    for (auto &e : field.Ey) e *= scale;
}

double gaussianRadiusAt(double w0, double wavelength, double z)
{
    double zR = M_PI * w0 * w0 / wavelength;
    return w0 * std::sqrt(1.0 + (z / zR) * (z / zR));
}
