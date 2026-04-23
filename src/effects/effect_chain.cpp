// effect_chain.cpp
#include "sintonia/effects/effect_chain.hpp"
#include <stdexcept>
#include <sstream>

// Construtor de cópia: deep copy via clone()
effect_chain::effect_chain(const effect_chain& other) {
    effects_.reserve(other.effects_.size());
    for (const auto& e : other.effects_)
        effects_.push_back(e->clone());
}

effect_chain& effect_chain::operator=(const effect_chain& other) {
    if (this == &other) return *this;
    effect_chain tmp{other};          // copy-and-swap idiom
    std::swap(effects_, tmp.effects_);
    return *this;
}

void effect_chain::add(std::unique_ptr<effect> e) {
    if (e) effects_.push_back(std::move(e));
}

void effect_chain::remove(std::size_t i) {
    if (i >= effects_.size())
        throw std::out_of_range("effect_chain::remove: indice fora do intervalo");
    effects_.erase(effects_.begin() + static_cast<std::ptrdiff_t>(i));
}

void effect_chain::process(audio_buffer& buf) const {
    for (const auto& e : effects_)
        if (e->enabled()) e->process(buf);
}

std::string effect_chain::describe() const {
    std::ostringstream oss;
    oss << "effect_chain[" << effects_.size() << "]:";
    for (const auto& e : effects_)
        oss << "\n  " << e->describe();
    return oss.str();
}
