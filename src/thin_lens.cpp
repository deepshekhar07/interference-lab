#include "thin_lens.hpp"
#include <complex>
#include <stdexcept>

ThinLens::ThinLens(double z, double focalLength, double diameter)
    : Element(z), f_(focalLength), diameter_(diameter)
{
    if (focalLength == 0 || diameter <= 0)
        throw std::invalid_argument("ThinLens: focal length must be non-zero and diameter positive");
}

void ThinLens::apply(Field &field) const
{
    const int N = field.N();
    const double a = -field.k() / (2.0 * f_);
    const double r2max = diameter_ * diameter_ / 4.0;

    for (int i = 0; i < N; ++i)
    {
        const double y = field.y(i);
        for (int j = 0; j < N; ++j)
        {
            const double x = field.x(j);
            const double r2 = x * x + y * y;
            if (r2 > r2max)
            {
                field.ex(i, j) = 0.0;
                field.ey(i, j) = 0.0;
                continue;
            }
            const cdouble phase = std::polar(1.0, a * r2);
            field.ex(i, j) *= phase;
            field.ey(i, j) *= phase;
        }
    }
}
