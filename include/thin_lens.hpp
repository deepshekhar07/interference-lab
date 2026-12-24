#pragma once
#include "element.hpp"

// Ideal thin lens: adds the phase -k r^2 / (2f), so a plane wave comes to a
// focus at distance f. f < 0 gives a diverging lens. Light outside the lens
// diameter is blocked.
class ThinLens : public Element
{
public:
    ThinLens(double z, double focalLength, double diameter);

    double focalLength() const { return f_; }
    double diameter() const { return diameter_; }

    void apply(Field &field) const override;
    std::string name() const override { return "Thin lens"; }

private:
    double f_;
    double diameter_;
};
