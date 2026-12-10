#pragma once
#include <complex>
#include <vector>

using cdouble = std::complex<double>;

// Complex field (Ex, Ey) sampled on an N x N grid centred on the optical axis.
class Field
{
public:
    Field(int N, double pixelSize, double wavelength);

    int N() const { return n_; }
    double pixelSize() const { return dx_; }
    double wavelength() const { return lambda_; }
    double width() const { return n_ * dx_; }
    double k() const;

    // coordinates in metres, 0 at the grid centre
    double x(int j) const { return (j - n_ / 2) * dx_; }
    double y(int i) const { return (i - n_ / 2) * dx_; }

    // row-major: (i, j) -> i*N + j
    cdouble &ex(int i, int j) { return Ex[i * n_ + j]; }
    cdouble &ey(int i, int j) { return Ey[i * n_ + j]; }
    const cdouble &ex(int i, int j) const { return Ex[i * n_ + j]; }
    const cdouble &ey(int i, int j) const { return Ey[i * n_ + j]; }

    double intensity(int i, int j) const;
    std::vector<double> intensityMap() const;
    double totalPower() const;
    double rmsWidthX() const;   // 1/e^2 radius estimated from the second moment

    std::vector<cdouble> Ex, Ey;

private:
    int n_;
    double dx_;
    double lambda_;
};
