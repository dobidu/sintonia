// sample.cpp — Implementação de sample
#include "sintonia/sample.hpp"
#include <stdexcept>
#include <cmath>

// Definição do membro estático (obrigatório fora da classe)
int sample::live_count_ = 0;

// ── Construtor parametrizado ──────────────────────────────────────────────────
sample::sample(float amplitude, float sample_rate)
    : amplitude_{0.0f}, sample_rate_{sample_rate}
{
    if (sample_rate <= 0.0f)
        throw std::invalid_argument("sample_rate deve ser positivo");
    set_amplitude(amplitude);   // reutiliza a validação do setter
    ++live_count_;
}

// ── Setter com validação ──────────────────────────────────────────────────────
void sample::set_amplitude(float a) {
    if (a < MIN_AMP || a > MAX_AMP)
        throw std::domain_error(
            "amplitude fora de [-1.0, 1.0]: " + std::to_string(a));
    amplitude_ = a;
}

// ── Operadores de atribuição composta ─────────────────────────────────────────
sample& sample::operator+=(const sample& rhs) noexcept {
    // Clipping implícito: satura em [-1, 1]
    amplitude_ = std::max(MIN_AMP, std::min(MAX_AMP, amplitude_ + rhs.amplitude_));
    return *this;
}

sample& sample::operator-=(const sample& rhs) noexcept {
    amplitude_ = std::max(MIN_AMP, std::min(MAX_AMP, amplitude_ - rhs.amplitude_));
    return *this;
}

sample& sample::operator*=(float factor) noexcept {
    amplitude_ = std::max(MIN_AMP, std::min(MAX_AMP, amplitude_ * factor));
    return *this;
}
