#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// sample.hpp — Amostra de áudio individual
// Sintonia v0.2 → Encapsulamento, const-correctness, validação
// ─────────────────────────────────────────────────────────────────────────────
#include <string>
#include <stdexcept>
#include <cmath>

/// @brief Representa uma única amostra de áudio com amplitude em [-1.0, 1.0].
///
/// Aplica a regra do zero: todos os membros são de tipo com semântica de valor
/// correta (float), portanto nenhuma operação especial precisa ser declarada.
class sample {
public:
    // ── Constantes ──────────────────────────────────────────────────────────
    static constexpr float MAX_AMP     =  1.0f;   ///< Amplitude máxima permitida
    static constexpr float MIN_AMP     = -1.0f;   ///< Amplitude mínima permitida
    static constexpr float DEFAULT_RATE = 44100.0f; ///< Taxa de amostragem padrão (Hz)

    // ── Construtores ────────────────────────────────────────────────────────

    /// @brief Constrói amostra com amplitude zero e taxa padrão (44.1 kHz).
    sample() noexcept = default;

    /// @brief Constrói amostra com amplitude e taxa especificadas.
    /// @param amplitude Amplitude da amostra — deve estar em [-1.0, 1.0].
    /// @param sample_rate Taxa de amostragem em Hz — deve ser positiva.
    /// @throws std::domain_error se amplitude estiver fora de [-1.0, 1.0].
    /// @throws std::invalid_argument se sample_rate <= 0.
    explicit sample(float amplitude, float sample_rate = DEFAULT_RATE);

    // ── Regra do Zero ────────────────────────────────────────────────────────
    // Todos os membros são float — o compilador gera cópia, movimento e
    // destrutor corretos. Não declaramos nenhuma operação especial.

    // ── Getters (todos const) ────────────────────────────────────────────────
    float amplitude()   const noexcept { return amplitude_; }
    float sample_rate() const noexcept { return sample_rate_; }

    /// @brief Retorna true se a amplitude for exatamente zero.
    bool is_silent() const noexcept { return amplitude_ == 0.0f; }

    /// @brief Retorna true se a amostra estiver em clipagem (|amplitude| == 1.0).
    bool is_clipping() const noexcept {
        return std::abs(amplitude_) >= MAX_AMP;
    }

    // ── Setters com validação ─────────────────────────────────────────────────
    /// @brief Define a amplitude; lança domain_error se fora de [-1.0, 1.0].
    void set_amplitude(float a);

    // ── Operadores aritméticos ────────────────────────────────────────────────
    sample& operator+=(const sample& rhs) noexcept;
    sample& operator-=(const sample& rhs) noexcept;
    sample& operator*=(float factor)      noexcept;

    /// @brief Igualdade exata (float) — use com cautela; prefira Approx em testes.
    bool operator==(const sample& rhs) const noexcept { return amplitude_ == rhs.amplitude_ && sample_rate_ == rhs.sample_rate_; }

    // ── Contador de instâncias (membro estático — cap. 8) ────────────────────
    static int live_count() noexcept { return live_count_; }

private:
    float amplitude_   = 0.0f;
    float sample_rate_ = DEFAULT_RATE;

    static int live_count_;  ///< Conta instâncias vivas (fins didáticos)
};

// ── Operadores binários livres (implementados via +=) ─────────────────────────
inline sample operator+(sample lhs, const sample& rhs) noexcept {
    lhs += rhs; return lhs;
}
inline sample operator-(sample lhs, const sample& rhs) noexcept {
    lhs -= rhs; return lhs;
}
inline sample operator*(sample lhs, float factor) noexcept {
    lhs *= factor; return lhs;
}
inline sample operator*(float factor, sample rhs) noexcept {
    rhs *= factor; return rhs;
}

// ── Operador de stream ────────────────────────────────────────────────────────
#include <ostream>
inline std::ostream& operator<<(std::ostream& os, const sample& s) {
    return os << "sample(" << s.amplitude() << " @ " << s.sample_rate() << " Hz)";
}
