// audio_buffer.cpp — Implementação de audio_buffer
#include "sintonia/audio_buffer.hpp"
#include <stdexcept>
#include <cmath>
#include <numeric>
#include <algorithm>

// ── Construtor parametrizado ──────────────────────────────────────────────────
audio_buffer::audio_buffer(std::size_t num_samples, float sample_rate)
    : samples_(num_samples, 0.0f), sample_rate_{sample_rate}
{
    if (sample_rate <= 0.0f)
        throw std::invalid_argument("sample_rate deve ser positivo");
}

// ── Acesso com verificação ────────────────────────────────────────────────────
float& audio_buffer::operator[](std::size_t i) {
    if (i >= samples_.size())
        throw std::out_of_range(
            "audio_buffer: indice " + std::to_string(i) +
            " fora do intervalo [0, " + std::to_string(samples_.size()) + ")");
    return samples_[i];
}

const float& audio_buffer::operator[](std::size_t i) const {
    if (i >= samples_.size())
        throw std::out_of_range(
            "audio_buffer: indice " + std::to_string(i) +
            " fora do intervalo [0, " + std::to_string(samples_.size()) + ")");
    return samples_[i];
}

// ── Nível de pico ─────────────────────────────────────────────────────────────
float audio_buffer::peak_level() const noexcept {
    if (samples_.empty()) return 0.0f;
    auto it = std::max_element(samples_.begin(), samples_.end(),
        [](float a, float b) { return std::abs(a) < std::abs(b); });
    return std::abs(*it);
}

// ── RMS ──────────────────────────────────────────────────────────────────────
float audio_buffer::rms_level() const noexcept {
    if (samples_.empty()) return 0.0f;
    float sum_sq = std::transform_reduce(
        samples_.begin(), samples_.end(), 0.0f,
        std::plus<float>{}, [](float s) { return s * s; });
    return std::sqrt(sum_sq / static_cast<float>(samples_.size()));
}

// ── Normalização ──────────────────────────────────────────────────────────────
bool audio_buffer::normalize() noexcept {
    float peak = peak_level();
    if (peak == 0.0f) return false;
    for (auto& s : samples_) s /= peak;
    return true;
}

// ── Operadores de atribuição composta ─────────────────────────────────────────
audio_buffer& audio_buffer::operator+=(const audio_buffer& rhs) {
    if (samples_.size() != rhs.samples_.size())
        throw std::invalid_argument(
            "audio_buffer::operator+=: tamanhos incompativeis ("
            + std::to_string(samples_.size()) + " vs "
            + std::to_string(rhs.samples_.size()) + ")");
    for (std::size_t i = 0; i < samples_.size(); ++i)
        samples_[i] += rhs.samples_[i];
    return *this;
}

audio_buffer& audio_buffer::operator*=(float factor) noexcept {
    for (auto& s : samples_) s *= factor;
    return *this;
}

bool audio_buffer::operator==(const audio_buffer& rhs) const noexcept {
    return sample_rate_ == rhs.sample_rate_ && samples_ == rhs.samples_;
}

// ── Função livre mix ──────────────────────────────────────────────────────────
audio_buffer mix(audio_buffer left, audio_buffer right) {
    if (left.size() != right.size())
        throw std::invalid_argument(
            "mix: buffers com tamanhos diferentes ("
            + std::to_string(left.size()) + " vs "
            + std::to_string(right.size()) + ")");
    left *= 0.5f;
    right *= 0.5f;
    left += right;
    return left;   // NRVO ou movimento — sem cópia extra
}
