#include "propagator.hpp"
#include <cmath>
#include <cstring>
#include <stdexcept>

Propagator::Propagator(int N) : n_(N)
{
    buf_ = fftw_alloc_complex(static_cast<size_t>(N) * N);
    if (!buf_)
        throw std::bad_alloc();
    forward_ = fftw_plan_dft_2d(N, N, buf_, buf_, FFTW_FORWARD, FFTW_MEASURE);
    backward_ = fftw_plan_dft_2d(N, N, buf_, buf_, FFTW_BACKWARD, FFTW_MEASURE);
}

Propagator::~Propagator()
{
    fftw_destroy_plan(forward_);
    fftw_destroy_plan(backward_);
    fftw_free(buf_);
}

void Propagator::propagate(Field &field, double z)
{
    if (field.N() != n_)
        throw std::invalid_argument("Propagator: grid size does not match");
    if (z == 0.0)
        return;

    const double dx = field.pixelSize();
    const double lambda = field.wavelength();

    if (H_.empty() || z != lastZ_ || dx != lastDx_ || lambda != lastLambda_)
    {
        H_.assign(static_cast<size_t>(n_) * n_, 0.0);
        const double k = 2.0 * M_PI / lambda;
        const double df = 1.0 / (n_ * dx);
        // Band limit (Matsushima & Shimobaba, 2009): above this frequency the
        // phase of H changes faster than the grid can sample, which aliases.
        const double fLimit = 1.0 / (lambda * std::sqrt(std::pow(2.0 * df * z, 2) + 1.0));
        for (int i = 0; i < n_; ++i)
        {
            // FFTW order: 0 .. N/2-1, -N/2 .. -1
            int fi = (i < n_ / 2) ? i : i - n_;
            double ky = 2.0 * M_PI * fi * df;
            for (int j = 0; j < n_; ++j)
            {
                int fj = (j < n_ / 2) ? j : j - n_;
                double kx = 2.0 * M_PI * fj * df;
                double kz2 = k * k - kx * kx - ky * ky;
                bool inBand = std::abs(fj * df) <= fLimit && std::abs(fi * df) <= fLimit;
                // drop evanescent and out-of-band components
                H_[i * n_ + j] = (kz2 > 0 && inBand) ? std::polar(1.0, z * std::sqrt(kz2)) : cdouble(0.0);
            }
        }
        lastZ_ = z;
        lastDx_ = dx;
        lastLambda_ = lambda;
    }

    propagateComponent(field.Ex, H_);
    propagateComponent(field.Ey, H_);
}

void Propagator::propagateComponent(std::vector<cdouble> &E, const std::vector<cdouble> &H)
{
    const size_t total = E.size();
    // std::complex<double> is layout-compatible with fftw_complex
    std::memcpy(buf_, E.data(), total * sizeof(fftw_complex));
    fftw_execute(forward_);

    auto *spec = reinterpret_cast<cdouble *>(buf_);
    for (size_t p = 0; p < total; ++p)
        spec[p] *= H[p];

    fftw_execute(backward_);

    // FFTW is unnormalised
    const double norm = 1.0 / static_cast<double>(total);
    for (size_t p = 0; p < total; ++p)
        E[p] = spec[p] * norm;
}
