#pragma once
// audio_config.hpp — Padrão Singleton: configuração global do Sintonia
#include <string>
#include <stdexcept>

/// @brief Configuração global do Sintonia — Singleton de Meyers (thread-safe C++11).
///
/// Use com cautela: Singleton dificulta testes. Injete via DIP quando possível.
class audio_config {
public:
    static audio_config& instance() noexcept {
        static audio_config inst;   // inicializado uma vez, thread-safe (C++11)
        return inst;
    }

    // ── Configurações ────────────────────────────────────────────────────────
    float master_volume()    const noexcept { return master_volume_; }
    float default_rate()     const noexcept { return default_rate_; }
    bool  metering_enabled() const noexcept { return metering_; }

    void set_master_volume(float v) {
        if (v < 0.0f || v > 2.0f)
            throw std::domain_error("master_volume fora de [0.0, 2.0]");
        master_volume_ = v;
    }
    void set_default_rate(float r) {
        if (r <= 0.0f)
            throw std::invalid_argument("default_rate deve ser positivo");
        default_rate_ = r;
    }
    void set_metering(bool m) noexcept { metering_ = m; }

    // ── Não copiável ─────────────────────────────────────────────────────────
    audio_config(const audio_config&)            = delete;
    audio_config& operator=(const audio_config&) = delete;

private:
    audio_config() = default;
    float master_volume_ = 1.0f;
    float default_rate_  = 44100.0f;
    bool  metering_      = false;
};
