#include "bench.hpp"
#include <algorithm>
#include <stdexcept>

void Bench::run(Field &field, double zSource, double zScreen)
{
    if (zScreen < zSource)
        throw std::invalid_argument("Bench: screen must be after the source");

    if (!propagator_ || propagator_->size() != field.N())
        propagator_ = std::make_unique<Propagator>(field.N());

    std::vector<const Element *> path;
    for (const auto &e : elements_)
    {
        if (e->z() < zSource || e->z() > zScreen)
            throw std::invalid_argument("Bench: " + e->name() + " lies outside source-screen range");
        path.push_back(e.get());
    }
    std::stable_sort(path.begin(), path.end(),
                     [](const Element *a, const Element *b) { return a->z() < b->z(); });

    double z = zSource;
    for (const Element *e : path)
    {
        propagator_->propagate(field, e->z() - z);
        e->apply(field);
        z = e->z();
    }
    propagator_->propagate(field, zScreen - z);
}
