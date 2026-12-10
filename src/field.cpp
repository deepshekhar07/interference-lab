#include "field.hpp"
#include <cmath>
#include <stdexcept>

Field::Field(int N, double pixelSize, double wavelength)
    : Ex(static_cast<size_t>(N) * N, 0.0), Ey(static_cast<size_t>(N) * N, 0.0),
      n_(N), dx_(pixelSize), lambda_(wavelength)
{
    if (N <= 0 || pixelSize <= 0 || wavelength <= 0)
        throw std::invalid_argument("Field: N, pixelSize and wavelength must be positive");
}

double Field::k() const { return 2.0 * M_PI / lambda_; }

double Field::intensity(int i, int j) const
{
    return std::norm(ex(i, j)) + std::norm(ey(i, j));
}

std::vector<double> Field::intensityMap() const
{
    std::vector<double> I(static_cast<size_t>(n_) * n_);
    for (size_t p = 0; p < I.size(); ++p)
        I[p] = std::norm(Ex[p]) + std::norm(Ey[p]);
    return I;
}

double Field::totalPower() const
{
    double sum = 0.0;
    for (size_t p = 0; p < Ex.size(); ++p)
        sum += std::norm(Ex[p]) + std::norm(Ey[p]);
    return sum * dx_ * dx_;
}

double Field::rmsWidthX() const
{
    // Gaussian: <x^2> = w^2 / 4
    double sumI = 0.0, sumX = 0.0, sumX2 = 0.0;
    for (int i = 0; i < n_; ++i)
        for (int j = 0; j < n_; ++j)
        {
            double I = intensity(i, j);
            double xx = x(j);
            sumI += I;
            sumX += I * xx;
            sumX2 += I * xx * xx;
        }
    if (sumI == 0.0)
        return 0.0;
    double mean = sumX / sumI;
    return 2.0 * std::sqrt(sumX2 / sumI - mean * mean);
}
