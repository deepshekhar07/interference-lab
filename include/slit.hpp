#pragma once
#include "element.hpp"

// One or more parallel slits, each `width` wide and `height` tall, with their
// centres `spacing` apart along x. count = 1 gives a single slit, 2 a double slit.
class Slit : public Element
{
public:
    Slit(double z, double width, double height, int count = 1, double spacing = 0.0);

    double width() const { return width_; }
    double height() const { return height_; }
    int count() const { return count_; }
    double spacing() const { return spacing_; }

    void apply(Field &field) const override;
    std::string name() const override { return count_ == 1 ? "Slit" : "Multi-slit"; }

private:
    bool isOpen(double x, double y) const;

    double width_, height_;
    int count_;
    double spacing_;
};
