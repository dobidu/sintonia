#pragma once
// delay_effect.hpp — Efeito de delay (eco)
#include "sintonia/effects/effect.hpp"
#include <vector>
#include <cstddef>

/// @brief Delay (eco): adiciona ao sinal uma cópia atrasada com feedback.
class delay_effect : public effect {
public:
    /// @param delay_ms  Tempo de atraso em milissegundos (> 0).
    /// @param feedback  Fator de realimentação [0.0, 0.95] (acima: instável).
    /// @param mix       Proporção do sinal atrasado no output [0.0, 1.0].
    explicit delay_effect(float delay_ms  = 250.0f,
                          float feedback  = 0.4f,
                          float mix       = 0.5f);

    void                    process(audio_buffer& buf) override;
    std::string             describe()                 const override;
    std::unique_ptr<effect> clone()                    const override;

    float delay_ms() const noexcept { return delay_ms_; }
    float feedback() const noexcept { return feedback_; }
    float mix()      const noexcept { return mix_; }

private:
    float              delay_ms_;
    float              feedback_;
    float              mix_;
    std::vector<float> buffer_;   ///< Linha de atraso circular
    std::size_t        write_pos_ = 0;

    void init_buffer(float sample_rate);
};
