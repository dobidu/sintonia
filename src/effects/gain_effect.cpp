// gain_effect.cpp
#include "sintonia/effects/gain_effect.hpp"
#include <algorithm>
#include <string>

gain_effect::gain_effect(float factor)
    : effect{"Gain"}, factor_{factor} {}

void gain_effect::process(audio_buffer& buf) {
    if (!enabled() || buf.empty()) return;
    buf *= factor_;
}

std::string gain_effect::describe() const {
    return "Gain(factor=" + std::to_string(factor_) + ")" +
           (enabled() ? " [on]" : " [off]");
}

std::unique_ptr<effect> gain_effect::clone() const {
    return std::make_unique<gain_effect>(*this);
}
