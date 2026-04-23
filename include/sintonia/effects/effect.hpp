#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// effect.hpp — Classe base abstrata para efeitos de áudio
// Sintonia v1.0 — hierarquia polimórfica
// ─────────────────────────────────────────────────────────────────────────────
#include "sintonia/audio_buffer.hpp"
#include <string>
#include <memory>

/// @brief Interface base para todos os efeitos de áudio.
///
/// Design:
/// - process() é virtual puro: toda subclasse concreta DEVE implementar.
/// - Destrutor é virtual: deletar via effect* chama o destrutor correto.
/// - enabled()/set_enabled() são concretos: comportamento padrão compartilhado.
/// - Subclasses devem usar override em todos os virtuais sobrescritos.
class effect {
public:
    // ── Construtor ───────────────────────────────────────────────────────────
    explicit effect(std::string name) : name_{std::move(name)} {}

    // ── Destrutor virtual: OBRIGATÓRIO em classes base polimórficas ──────────
    virtual ~effect() = default;

    // ── Interface pública virtual pura ───────────────────────────────────────

    /// @brief Processa o buffer de áudio in-place.
    /// @pre   buf não precisa ser não-vazio (implemente com guarda).
    /// @post  buf contém o áudio com o efeito aplicado.
    virtual void process(audio_buffer& buf) = 0;

    /// @brief Retorna descrição textual do efeito e seus parâmetros.
    virtual std::string describe() const;

    /// @brief Clona o efeito (padrão Prototype — necessário para copy de effect_chain).
    virtual std::unique_ptr<effect> clone() const = 0;

    // ── Comportamento concreto compartilhado ─────────────────────────────────
    const std::string& name()     const noexcept { return name_; }
    bool               enabled()  const noexcept { return enabled_; }
    void set_enabled(bool e)            noexcept { enabled_ = e; }

    // ── Movível publicamente, copiável apenas por subclasses (para clone()) ──
    effect(effect&&)                 = default;
    effect& operator=(effect&&)      = default;

    // Atribuição de cópia deletada (evita slicing via base)
    effect& operator=(const effect&) = delete;

protected:
    // Construtor de cópia protegido: permite que subclasses implementem clone()
    // via make_unique<Derived>(*this), mas impede cópia acidental via base.
    effect(const effect&)            = default;

private:
    std::string name_;
    bool        enabled_ = true;
};
