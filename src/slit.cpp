#include "slit.hpp"
#include <cmath>
#include <stdexcept>

Slit::Slit(double z, double width, double height, int count, double spacing)
    : Element(z), width_(width), height_(height), count_(count), spacing_(spacing)
{
    if (width <= 0 || height <= 0 || count < 1)
        throw std::invalid_argument("Slit: width, height and count must be positive");
    if (count > 1 && spacing < width)
        throw std::invalid_argument("Slit: spacing must be at least the slit width");
}

bool Slit::isOpen(double x, double y) const
{
    if (std::abs(y) > height_ / 2)
        return false;

    // slit centres are placed symmetrically about x = 0
    const double first = -(count_ - 1) * spacing_ / 2;
    for (int s = 0; s < count_; ++s)
        if (std::abs(x - (first + s * spacing_)) <= width_ / 2)
            return true;
    return false;
}

void Slit::apply(Field &field) const
{
    const int N = field.N();
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (!isOpen(field.x(j), field.y(i)))
            {
                field.ex(i, j) = 0.0;
                field.ey(i, j) = 0.0;
            }
}
