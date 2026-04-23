#pragma once
// effect_decorator.hpp — Padrão Decorator para efeitos (v2.3)
#include "sintonia/effects/effect.hpp"
#include <memory>

/// @brief Decorator base: delega process() para o efeito interno.
///
/// Subclasses sobrescrevem process() para adicionar comportamento antes/depois.
class effect_decorator : public effect {
public:
    explicit effect_decorator(std::unique_ptr<effect> inner)
        : effect{inner->name()}, inner_{std::move(inner)} {}

    void process(audio_buffer& buf) override {
        inner_->process(buf);
    }
    std::string describe() const override {
        return "[decorator] " + inner_->describe();
    }

protected:
    effect& inner() noexcept             { return *inner_; }
    const effect& inner() const noexcept { return *inner_; }

private:
    std::unique_ptr<effect> inner_;
};

// ── Decorators concretos ──────────────────────────────────────────────────────

/// @brief Decorator que registra os níveis de pico antes e depois do efeito.
class metering_decorator : public effect_decorator {
public:
    using effect_decorator::effect_decorator;

    void process(audio_buffer& buf) override;
    std::unique_ptr<effect> clone() const override;
    std::string describe() const override;

    float last_input_peak()  const noexcept { return in_peak_; }
    float last_output_peak() const noexcept { return out_peak_; }

private:
    mutable float in_peak_  = 0.0f;
    mutable float out_peak_ = 0.0f;
};

/// @brief Decorator que registra um log de cada chamada a process().
class logging_decorator : public effect_decorator {
public:
    using effect_decorator::effect_decorator;

    void process(audio_buffer& buf) override;
    std::unique_ptr<effect> clone() const override;
    std::string describe() const override;
};
