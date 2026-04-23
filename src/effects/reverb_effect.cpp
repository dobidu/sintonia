// reverb_effect.cpp — Comb filter de feedback simples
#include "sintonia/effects/reverb_effect.hpp"
#include <cmath>
#include <algorithm>
#include <string>

reverb_effect::reverb_effect(float room_size, float wet)
    : effect{"Reverb"}, room_size_{room_size}, wet_{wet} {}

void reverb_effect::update_delay_line(float sample_rate) {
    // Tamanho da linha de atraso proporcional ao room_size
    // room_size 0.0 → ~10ms; room_size 1.0 → ~500ms
    float delay_ms   = 10.0f + room_size_ * 490.0f;
    std::size_t size = static_cast<std::size_t>(delay_ms * 0.001f * sample_rate);
    delay_line_.assign(size, 0.0f);
}

void reverb_effect::process(audio_buffer& buf) {
    if (!enabled() || buf.empty()) return;
    if (delay_line_.empty()) update_delay_line(buf.sample_rate());

    std::size_t delay_len = delay_line_.size();
    std::size_t write_pos = 0;

    for (std::size_t i = 0; i < buf.size(); ++i) {
        std::size_t read_pos = (write_pos + 1) % delay_len;
        float       delayed  = delay_line_[read_pos];

        // Comb filter: y[n] = x[n] + feedback * y[n - delay]
        float output = buf.at_unsafe(i) + room_size_ * delayed;

        // Clamp para evitar instabilidade
        output = std::clamp(output, -1.0f, 1.0f);

        delay_line_[write_pos] = output;
        write_pos = (write_pos + 1) % delay_len;

        // Mix seco/molhado
        buf.at_unsafe(i) = (1.0f - wet_) * buf.at_unsafe(i) + wet_ * output;
    }
}

std::string reverb_effect::describe() const {
    return "Reverb(room=" + std::to_string(room_size_) +
           ", wet=" + std::to_string(wet_) + ")" +
           (enabled() ? " [on]" : " [off]");
}

std::unique_ptr<effect> reverb_effect::clone() const {
    return std::make_unique<reverb_effect>(*this);
}
