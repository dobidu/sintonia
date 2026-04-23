#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// track.hpp — Faixa de áudio (buffer + metadados + cadeia de efeitos)
// Sintonia v0.3 → v1.1
// ─────────────────────────────────────────────────────────────────────────────
#include "sintonia/audio_buffer.hpp"
#include "sintonia/effects/effect_chain.hpp"
#include <string>
#include <memory>

/// @brief Faixa de áudio: associa um audio_buffer a metadados e uma cadeia de efeitos.
class track {
public:
    // ── Construtores ────────────────────────────────────────────────────────
    explicit track(std::string name, float sample_rate = 44100.0f);
    track(std::string name, audio_buffer buf);

    // ── Regra do zero (vector, string e unique_ptr cuidam de tudo) ──────────
    track(const track&)            = default;
    track(track&&)                 = default;
    track& operator=(const track&) = default;
    track& operator=(track&&)      = default;
    ~track()                       = default;

    // ── Getters ──────────────────────────────────────────────────────────────
    const std::string&   name()         const noexcept { return name_; }
    const audio_buffer&  buffer()       const noexcept { return buffer_; }
    audio_buffer&        buffer()             noexcept { return buffer_; }
    float                sample_rate()  const noexcept { return buffer_.sample_rate(); }
    std::size_t          size()         const noexcept { return buffer_.size(); }
    float                gain()         const noexcept { return gain_; }
    bool                 muted()        const noexcept { return muted_; }
    bool                 soloed()       const noexcept { return soloed_; }

    // ── Setters ──────────────────────────────────────────────────────────────
    void set_name(std::string n)  { name_ = std::move(n); }
    void set_gain(float g)        noexcept { gain_ = g; }
    void set_muted(bool m)        noexcept { muted_ = m; }
    void set_soloed(bool s)       noexcept { soloed_ = s; }

    // ── Efeitos (v1.1) ───────────────────────────────────────────────────────
    effect_chain&       effects()       noexcept { return effects_; }
    const effect_chain& effects() const noexcept { return effects_; }

    // ── Processamento ─────────────────────────────────────────────────────────
    /// @brief Aplica a cadeia de efeitos e o ganho ao buffer interno.
    audio_buffer render() const;

private:
    std::string  name_;
    audio_buffer buffer_;
    float        gain_   = 1.0f;
    bool         muted_  = false;
    bool         soloed_ = false;
    effect_chain effects_;
};
