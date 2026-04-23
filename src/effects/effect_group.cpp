// effect_group.cpp — Composite
#include "sintonia/effects/effect_group.hpp"
#include <sstream>

std::string effect_group::describe() const {
    std::ostringstream oss;
    oss << "Group[" << name() << ", " << effects_.size() << " effects]";
    for (const auto& e : effects_)
        oss << "\n  " << e->describe();
    return oss.str();
}

std::unique_ptr<effect> effect_group::clone() const {
    auto g = std::make_unique<effect_group>(name());
    for (const auto& e : effects_)
        g->add(e->clone());
    return g;
}
