// effect.cpp
#include "sintonia/effects/effect.hpp"

std::string effect::describe() const {
    return name() + (enabled() ? " [on]" : " [off]");
}
