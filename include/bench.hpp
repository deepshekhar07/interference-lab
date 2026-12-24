#pragma once
#include "element.hpp"
#include "propagator.hpp"
#include <memory>
#include <utility>
#include <vector>

// An optical bench: elements placed along the z-axis. run() carries a field
// from the source plane through every element, in order of z, to the screen.
class Bench
{
public:
    template <typename T, typename... Args>
    T &add(Args &&...args)
    {
        auto element = std::make_unique<T>(std::forward<Args>(args)...);
        T &ref = *element;
        elements_.push_back(std::move(element));
        return ref;
    }

    const std::vector<std::unique_ptr<Element>> &elements() const { return elements_; }
    void clear() { elements_.clear(); }

    // zSource: where `field` starts. zScreen: where it is observed.
    void run(Field &field, double zSource, double zScreen);

private:
    std::vector<std::unique_ptr<Element>> elements_;
    std::unique_ptr<Propagator> propagator_;
};
