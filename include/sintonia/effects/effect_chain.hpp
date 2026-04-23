#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// effect_chain.hpp — Cadeia de efeitos (v1.1 — smart pointers)
// ─────────────────────────────────────────────────────────────────────────────
#include "sintonia/effects/effect.hpp"
#include <vector>
#include <memory>
#include <string>
#include <cstddef>

/// @brief Cadeia ordenada de efeitos de áudio.
///
/// Propriedade exclusiva dos efeitos (unique_ptr) — impede cópia acidental.
/// Para copiar uma chain, use clone() que chama effect::clone() em cada efeito.
class effect_chain {
public:
    effect_chain()  = default;
    ~effect_chain() = default;

    // ── Não copiável (unique_ptr) — mas movível ───────────────────────────────
    effect_chain(const effect_chain& other);              // deep copy via clone()
    effect_chain& operator=(const effect_chain& other);
    effect_chain(effect_chain&&)            = default;
    effect_chain& operator=(effect_chain&&) = default;

    // ── Gerenciamento de efeitos ──────────────────────────────────────────────

    /// @brief Adiciona efeito ao final da cadeia (transfere propriedade).
    void add(std::unique_ptr<effect> e);

    /// @brief Remove efeito por índice.
    /// @throws std::out_of_range se i >= size().
    void remove(std::size_t i);

    /// @brief Remove todos os efeitos.
    void clear() noexcept { effects_.clear(); }

    // ── Acesso ──────────────────────────────────────────────────────────────
    std::size_t     size()  const noexcept { return effects_.size(); }
    bool            empty() const noexcept { return effects_.empty(); }

    effect&         operator[](std::size_t i)       { return *effects_[i]; }
    const effect&   operator[](std::size_t i) const { return *effects_[i]; }

    // ── Processamento ─────────────────────────────────────────────────────────

    /// @brief Processa buf passando por todos os efeitos habilitados em sequência.
    void process(audio_buffer& buf) const;

    // ── Diagnóstico ──────────────────────────────────────────────────────────
    std::string describe() const;

private:
    std::vector<std::unique_ptr<effect>> effects_;
};
