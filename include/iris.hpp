#pragma once
#include "element.hpp"

// Circular aperture centred on the axis.
class Iris : public Element
{
public:
    Iris(double z, double radius);

    double radius() const { return radius_; }

    void apply(Field &field) const override;
    std::string name() const override { return "Iris"; }

private:
    double radius_;
};
