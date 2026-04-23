#pragma once
// effect_group.hpp — Padrão Composite: grupo de efeitos como um único efeito
#include "sintonia/effects/effect.hpp"
#include <vector>
#include <memory>
#include <string>

/// @brief Composite: agrupa múltiplos efeitos e os trata como um único efeito.
class effect_group : public effect {
public:
    explicit effect_group(std::string name)
        : effect{std::move(name)} {}

    void add(std::unique_ptr<effect> e) { effects_.push_back(std::move(e)); }

    void process(audio_buffer& buf) override {
        for (auto& e : effects_)
            if (e->enabled()) e->process(buf);
    }

    std::string describe() const override;
    std::unique_ptr<effect> clone() const override;

    std::size_t size() const noexcept { return effects_.size(); }

private:
    std::vector<std::unique_ptr<effect>> effects_;
};
