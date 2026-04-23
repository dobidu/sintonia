// effect_decorator.cpp
#include "sintonia/effects/effect_decorator.hpp"
#include <iostream>
#include <string>

// ── metering_decorator ────────────────────────────────────────────────────────
void metering_decorator::process(audio_buffer& buf) {
    in_peak_ = buf.peak_level();
    effect_decorator::process(buf);     // delega para o inner
    out_peak_ = buf.peak_level();
}

std::unique_ptr<effect> metering_decorator::clone() const {
    return std::make_unique<metering_decorator>(inner().clone());
}

std::string metering_decorator::describe() const {
    return "[metering] " + inner().describe() +
           " (in=" + std::to_string(in_peak_) +
           ", out=" + std::to_string(out_peak_) + ")";
}

// ── logging_decorator ─────────────────────────────────────────────────────────
void logging_decorator::process(audio_buffer& buf) {
    std::cout << "[LOG] processando: " << inner().describe()
              << "  peak_in=" << buf.peak_level() << "\n";
    effect_decorator::process(buf);
    std::cout << "[LOG] concluido:    " << inner().name()
              << "  peak_out=" << buf.peak_level() << "\n";
}

std::unique_ptr<effect> logging_decorator::clone() const {
    return std::make_unique<logging_decorator>(inner().clone());
}

std::string logging_decorator::describe() const {
    return "[logging] " + inner().describe();
}
