// project.cpp
#include "sintonia/project.hpp"
#include <stdexcept>
#include <string>

project::project(std::string name, float sample_rate)
    : name_{std::move(name)}, sample_rate_{sample_rate} {}

void project::remove_track(std::size_t i) {
    if (i >= tracks_.size())
        throw std::out_of_range(
            "project::remove_track: indice " + std::to_string(i) +
            " fora do intervalo [0, " + std::to_string(tracks_.size()) + ")");
    tracks_.erase(tracks_.begin() + static_cast<std::ptrdiff_t>(i));
}

track& project::get_track(std::size_t i) {
    if (i >= tracks_.size())
        throw std::out_of_range("project::get_track: indice fora do intervalo");
    return tracks_[i];
}

const track& project::get_track(std::size_t i) const {
    if (i >= tracks_.size())
        throw std::out_of_range("project::get_track: indice fora do intervalo");
    return tracks_[i];
}

audio_buffer project::mix_down() const {
    if (tracks_.empty())
        throw std::runtime_error("project::mix_down: projeto sem tracks");

    // Encontra o maior tamanho de buffer entre todas as tracks
    std::size_t max_size = 0;
    for (const auto& t : tracks_)
        max_size = std::max(max_size, t.size());

    audio_buffer result{max_size, sample_rate_};

    for (const auto& t : tracks_) {
        audio_buffer rendered = t.render();
        // Soma ao buffer de resultado (padding com zeros se track for menor)
        for (std::size_t i = 0; i < rendered.size(); ++i)
            result.at_unsafe(i) += rendered.at_unsafe(i);
    }

    // Normaliza para evitar clipping no mixdown
    result.normalize();
    return result;
}
