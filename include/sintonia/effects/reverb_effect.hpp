#pragma once
// reverb_effect.hpp — Efeito de reverb simplificado (comb filter)
#include "sintonia/effects/effect.hpp"

/// @brief Reverb simplificado usando um comb filter de feedback.
///
/// Adiciona ao sinal original uma cópia atrasada de si mesmo, criando
/// a sensação de ambiente/espaço. Implementação educacional — não é
/// um reverb de produção.
class reverb_effect : public effect {
public:
    /// @param room_size Tamanho da sala [0.0, 1.0] — controla o tempo de reverb.
    /// @param wet       Mix seco/molhado [0.0, 1.0].
    explicit reverb_effect(float room_size = 0.3f, float wet = 0.3f);

    void                     process(audio_buffer& buf) override;
    std::string              describe()                 const override;
    std::unique_ptr<effect>  clone()                    const override;

    float room_size() const noexcept { return room_size_; }
    float wet()       const noexcept { return wet_; }
    void  set_room_size(float r) noexcept { room_size_ = r; }
    void  set_wet(float w)       noexcept { wet_ = w; }

private:
    float room_size_;
    float wet_;
    std::vector<float> delay_line_;   ///< Linha de atraso interna

    void update_delay_line(float sample_rate);
};
