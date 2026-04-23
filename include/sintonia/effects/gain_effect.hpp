#pragma once
// gain_effect.hpp — Efeito de ganho (amplificação/atenuação)
#include "sintonia/effects/effect.hpp"

/// @brief Aplica ganho linear a cada sample do buffer.
class gain_effect : public effect {
public:
    /// @param factor Fator de ganho (1.0 = sem mudança, 0.5 = atenuação 6 dB).
    explicit gain_effect(float factor = 1.0f);

    void                     process(audio_buffer& buf) override;
    std::string              describe()                 const override;
    std::unique_ptr<effect>  clone()                    const override;

    float factor() const noexcept { return factor_; }
    void  set_factor(float f) noexcept { factor_ = f; }

private:
    float factor_;
};
