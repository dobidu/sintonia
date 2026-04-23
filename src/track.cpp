// track.cpp
#include "sintonia/track.hpp"

track::track(std::string name, float sample_rate)
    : name_{std::move(name)}, buffer_{0, sample_rate} {}

track::track(std::string name, audio_buffer buf)
    : name_{std::move(name)}, buffer_{std::move(buf)} {}

audio_buffer track::render() const {
    if (muted_) {
        // Track silenciada: retorna buffer de zeros
        return audio_buffer{buffer_.size(), buffer_.sample_rate()};
    }
    audio_buffer out{buffer_};          // cópia do buffer original
    effects_.process(out);              // aplica cadeia de efeitos
    out *= gain_;                       // aplica ganho da track
    return out;
}
