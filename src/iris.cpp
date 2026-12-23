#include "iris.hpp"
#include <stdexcept>

Iris::Iris(double z, double radius) : Element(z), radius_(radius)
{
    if (radius <= 0)
        throw std::invalid_argument("Iris: radius must be positive");
}

void Iris::apply(Field &field) const
{
    const int N = field.N();
    const double r2max = radius_ * radius_;

    for (int i = 0; i < N; ++i)
    {
        const double y = field.y(i);
        for (int j = 0; j < N; ++j)
        {
            const double x = field.x(j);
            if (x * x + y * y > r2max)
            {
                field.ex(i, j) = 0.0;
                field.ey(i, j) = 0.0;
            }
        }
    }
}
