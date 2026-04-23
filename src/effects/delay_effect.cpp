// delay_effect.cpp — Delay (eco) com linha circular e feedback
#include "sintonia/effects/delay_effect.hpp"
#include <cmath>
#include <algorithm>
#include <string>

delay_effect::delay_effect(float delay_ms, float feedback, float mix)
    : effect{"Delay"}, delay_ms_{delay_ms}, feedback_{feedback}, mix_{mix} {}

void delay_effect::init_buffer(float sample_rate) {
    std::size_t len = static_cast<std::size_t>(delay_ms_ * 0.001f * sample_rate);
    if (len == 0) len = 1;
    buffer_.assign(len, 0.0f);
    write_pos_ = 0;
}

void delay_effect::process(audio_buffer& buf) {
    if (!enabled() || buf.empty()) return;
    if (buffer_.empty()) init_buffer(buf.sample_rate());

    std::size_t delay_len = buffer_.size();

    for (std::size_t i = 0; i < buf.size(); ++i) {
        // Lê o sample atrasado
        float delayed = buffer_[write_pos_];

        // Escreve na linha: input + feedback do sinal atrasado
        buffer_[write_pos_] = buf.at_unsafe(i) + feedback_ * delayed;
        write_pos_ = (write_pos_ + 1) % delay_len;

        // Mix seco/molhado
        buf.at_unsafe(i) = std::clamp(
            (1.0f - mix_) * buf.at_unsafe(i) + mix_ * delayed,
            -1.0f, 1.0f);
    }
}

std::string delay_effect::describe() const {
    return "Delay(ms=" + std::to_string(delay_ms_) +
           ", fb=" + std::to_string(feedback_) +
           ", mix=" + std::to_string(mix_) + ")" +
           (enabled() ? " [on]" : " [off]");
}

std::unique_ptr<effect> delay_effect::clone() const {
    return std::make_unique<delay_effect>(*this);
}
