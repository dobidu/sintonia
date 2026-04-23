#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// project.hpp — Projeto de áudio: coleção de tracks
// Sintonia v0.3 → v2.4
// ─────────────────────────────────────────────────────────────────────────────
#include "sintonia/track.hpp"
#include <string>
#include <vector>
#include <cstddef>
#include <stdexcept>

/// @brief Representa um projeto de áudio completo: coleção ordenada de tracks.
///
/// Aplica a regra do zero — std::vector e std::string cuidam de tudo.
class project {
public:
    // ── Construtores ─────────────────────────────────────────────────────────
    explicit project(std::string name, float sample_rate = 44100.0f);

    // Regra do zero
    project(const project&)            = default;
    project(project&&)                 = default;
    project& operator=(const project&) = default;
    project& operator=(project&&)      = default;
    ~project()                         = default;

    // ── Metadados ────────────────────────────────────────────────────────────
    const std::string& name()        const noexcept { return name_; }
    float              sample_rate() const noexcept { return sample_rate_; }
    void set_name(std::string n)           { name_ = std::move(n); }

    // ── Gerenciamento de tracks ───────────────────────────────────────────────
    void        add_track(track t)        { tracks_.push_back(std::move(t)); }
    void        remove_track(std::size_t i);
    std::size_t track_count()  const noexcept { return tracks_.size(); }
    bool        empty()        const noexcept { return tracks_.empty(); }

    track&       get_track(std::size_t i);
    const track& get_track(std::size_t i) const;

    // Iteradores para range-based for
    auto begin()       noexcept { return tracks_.begin(); }
    auto end()         noexcept { return tracks_.end(); }
    auto begin() const noexcept { return tracks_.cbegin(); }
    auto end()   const noexcept { return tracks_.cend(); }

    // ── Mixagem ──────────────────────────────────────────────────────────────
    /// @brief Renderiza todas as tracks e mistura em um único audio_buffer.
    /// @throws std::runtime_error se o projeto não tiver tracks.
    audio_buffer mix_down() const;

private:
    std::string        name_;
    float              sample_rate_;
    std::vector<track> tracks_;
};
