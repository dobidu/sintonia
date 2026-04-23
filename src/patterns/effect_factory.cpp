// effect_factory.cpp — Factory Method
#include "sintonia/patterns/effect_factory.hpp"
#include "sintonia/effects/gain_effect.hpp"
#include "sintonia/effects/reverb_effect.hpp"
#include "sintonia/effects/delay_effect.hpp"
#include "sintonia/effects/effect_group.hpp"
#include <stdexcept>

std::unique_ptr<effect> effect_factory::create(const std::string& type) {
    if (type == "gain")   return std::make_unique<gain_effect>();
    if (type == "reverb") return std::make_unique<reverb_effect>();
    if (type == "delay")  return std::make_unique<delay_effect>();
    if (type == "group")  return std::make_unique<effect_group>(type);
    throw std::invalid_argument("effect_factory: tipo desconhecido: " + type);
}

std::unique_ptr<effect> effect_factory::make_gain(float factor) {
    return std::make_unique<gain_effect>(factor);
}

std::unique_ptr<effect> effect_factory::make_reverb(float room_size, float wet) {
    return std::make_unique<reverb_effect>(room_size, wet);
}

std::unique_ptr<effect> effect_factory::make_delay(float ms, float feedback, float mix) {
    return std::make_unique<delay_effect>(ms, feedback, mix);
}
