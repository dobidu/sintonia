#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// audio_buffer.hpp — Buffer de áudio (vetor de floats)
// Sintonia v0.3 → v1.2: RAII, regra do zero, semântica de movimento
// ─────────────────────────────────────────────────────────────────────────────
#include <vector>
#include <stdexcept>
#include <cstddef>
#include <algorithm>
#include <numeric>
#include <cmath>

/// @brief Buffer de áudio: sequência de samples em ponto flutuante de 32 bits.
///
/// Aplica a regra do zero — std::vector cuida de toda a gestão de memória.
/// Construtores de cópia, atribuição, movimento e destrutor são gerados
/// corretamente pelo compilador sem nenhum código manual.
class audio_buffer {
public:
    // ── Construtores ────────────────────────────────────────────────────────

    /// @brief Constrói buffer vazio com taxa padrão (44.1 kHz).
    audio_buffer() noexcept = default;

    /// @brief Constrói buffer com num_samples zeros e taxa especificada.
    /// @param num_samples Número de samples (pode ser zero).
    /// @param sample_rate Taxa de amostragem em Hz — deve ser positiva.
    /// @throws std::invalid_argument se sample_rate <= 0.
    explicit audio_buffer(std::size_t num_samples, float sample_rate = 44100.0f);

    // ── Regra do zero: todos os especiais são gerados corretamente ──────────
    audio_buffer(const audio_buffer&)            = default;
    audio_buffer(audio_buffer&&)                 = default;
    audio_buffer& operator=(const audio_buffer&) = default;
    audio_buffer& operator=(audio_buffer&&)      = default;
    ~audio_buffer()                              = default;

    // ── Acesso ──────────────────────────────────────────────────────────────

    /// @brief Acesso por índice com verificação de limites.
    /// @throws std::out_of_range se i >= size().
    float&       operator[](std::size_t i);
    const float& operator[](std::size_t i) const;

    /// @brief Acesso sem verificação (UB se fora dos limites — use com cuidado).
    float&       at_unsafe(std::size_t i)       noexcept { return samples_[i]; }
    const float& at_unsafe(std::size_t i) const noexcept { return samples_[i]; }

    // ── Metadados ────────────────────────────────────────────────────────────
    std::size_t size()        const noexcept { return samples_.size(); }
    float       sample_rate() const noexcept { return sample_rate_; }
    bool        empty()       const noexcept { return samples_.empty(); }

    // ── Iteradores (compatível com algoritmos STL) ────────────────────────────
    auto begin()        noexcept { return samples_.begin(); }
    auto end()          noexcept { return samples_.end(); }
    auto begin()  const noexcept { return samples_.cbegin(); }
    auto end()    const noexcept { return samples_.cend(); }
    auto cbegin() const noexcept { return samples_.cbegin(); }
    auto cend()   const noexcept { return samples_.cend(); }

    // ── Operações ─────────────────────────────────────────────────────────────

    /// @brief Zera todos os samples (silêncio).
    void clear() noexcept { std::fill(samples_.begin(), samples_.end(), 0.0f); }

    /// @brief Aplica função unária a cada sample in-place.
    template <typename Func>
    void apply(Func f) {
        std::transform(samples_.begin(), samples_.end(), samples_.begin(), f);
    }

    /// @brief Retorna novo buffer com função aplicada (não modifica this).
    template <typename Func>
    audio_buffer transformed(Func f) const {
        audio_buffer result{samples_.size(), sample_rate_};
        std::transform(samples_.begin(), samples_.end(),
                       result.samples_.begin(), f);
        return result;
    }

    /// @brief Nível de pico (máximo absoluto dos samples).
    float peak_level() const noexcept;

    /// @brief RMS (Root Mean Square) — medida de energia do sinal.
    float rms_level() const noexcept;

    /// @brief Normaliza: escala todos os samples para que o pico seja 1.0.
    /// @return false se o buffer for silêncio (pico == 0), true caso contrário.
    bool normalize() noexcept;

    // ── Operadores aritméticos (v1.3) ─────────────────────────────────────────
    audio_buffer& operator+=(const audio_buffer& rhs);
    audio_buffer& operator*=(float factor)        noexcept;

    bool operator==(const audio_buffer& rhs) const noexcept;
    bool operator!=(const audio_buffer& rhs) const noexcept { return !(*this == rhs); }

private:
    std::vector<float> samples_;
    float              sample_rate_ = 44100.0f;
};

// ── Operadores binários livres ────────────────────────────────────────────────
inline audio_buffer operator+(audio_buffer lhs, const audio_buffer& rhs) {
    lhs += rhs; return lhs;
}
inline audio_buffer operator*(audio_buffer lhs, float factor) noexcept {
    lhs *= factor; return lhs;
}
inline audio_buffer operator*(float factor, audio_buffer rhs) noexcept {
    rhs *= factor; return rhs;
}

/// @brief Mistura dois buffers com ganho igual (0.5 cada).
/// @throws std::invalid_argument se os buffers tiverem tamanhos diferentes.
audio_buffer mix(audio_buffer left, audio_buffer right);
