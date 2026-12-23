#pragma once
#include "field.hpp"
#include <string>

// Anything the beam passes through, placed at position z (m) along the axis.
class Element
{
public:
    explicit Element(double z) : z_(z) {}
    virtual ~Element() = default;

    double z() const { return z_; }

    virtual void apply(Field &field) const = 0;
    virtual std::string name() const = 0;

private:
    double z_;
};
