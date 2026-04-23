// ─────────────────────────────────────────────────────────────────────────────
// Sintonia v1.x — Exemplo: hierarquia de efeitos, padrões e projeto
// Cap. 15–18, 25–26 da apostila POO UFPB 2026.1
// ─────────────────────────────────────────────────────────────────────────────
// Conceitos demonstrados:
//   - Polimorfismo dinâmico: cadeia de efeitos via vector<unique_ptr<effect>>
//   - Padrão Factory Method: effect_factory::create / make_*
//   - Padrão Observer: transport notificando listeners
//   - Padrão Decorator: metering_decorator envolve um efeito
//   - Padrão Composite: effect_group agrupa efeitos
//   - Padrão Singleton: audio_config
//   - SOLID: DIP via project_repository, OCP via hierarquia de effects
//   - Serialização JSON: salva e recarrega um projeto
// ─────────────────────────────────────────────────────────────────────────────
#include <iostream>
#include <iomanip>
#include <memory>
#include <cmath>
#include "sintonia/sample.hpp"
#include "sintonia/audio_buffer.hpp"
#include "sintonia/track.hpp"
#include "sintonia/project.hpp"
#include "sintonia/effects/effect_chain.hpp"
#include "sintonia/effects/gain_effect.hpp"
#include "sintonia/effects/reverb_effect.hpp"
#include "sintonia/effects/delay_effect.hpp"
#include "sintonia/effects/effect_decorator.hpp"
#include "sintonia/effects/effect_group.hpp"
#include "sintonia/patterns/transport.hpp"
#include "sintonia/patterns/effect_factory.hpp"
#include "sintonia/patterns/audio_config.hpp"
#include "sintonia/io/json_repository.hpp"

// ── Gerador de onda senoidal ──────────────────────────────────────────────────
static audio_buffer make_sine(float freq, float duration_s, float sr = 44100.0f) {
    std::size_t n = static_cast<std::size_t>(sr * duration_s);
    audio_buffer buf{n, sr};
    constexpr float TWO_PI = 6.2831853f;
    for (std::size_t i = 0; i < n; ++i)
        buf.at_unsafe(i) = std::sin(TWO_PI * freq * static_cast<float>(i) / sr);
    return buf;
}

// ── Observer de transporte para demonstração ──────────────────────────────────
class console_transport_observer : public transport_observer {
public:
    void on_play()           override { std::cout << "  [Transport] ▶ PLAY\n";   }
    void on_stop()           override { std::cout << "  [Transport] ■ STOP\n";   }
    void on_record()         override { std::cout << "  [Transport] ● REC\n";    }
    void on_seek(double pos) override {
        std::cout << "  [Transport] ⏩ SEEK → " << std::fixed
                  << std::setprecision(2) << pos << "s\n";
    }
};

// ── Demonstração de polimorfismo dinâmico ─────────────────────────────────────
void demo_polimorfismo() {
    std::cout << "=== Polimorfismo Dinâmico: cadeia de efeitos ===\n\n";

    audio_buffer buf = make_sine(440.0f, 0.1f);
    std::cout << "Buffer inicial — pico: "
              << std::fixed << std::setprecision(4) << buf.peak_level() << "\n";

    // Cria cadeia polimórfica via Factory Method
    effect_chain chain;
    chain.add(effect_factory::make_gain(0.7f));
    chain.add(effect_factory::make_reverb(0.3f, 0.2f));
    chain.add(effect_factory::make_delay(250.0f, 0.4f, 0.3f));

    std::cout << chain.describe() << "\n";

    // Processa — o código não sabe quais tipos concretos estão na cadeia
    chain.process(buf);
    std::cout << "Após cadeia de efeitos — pico: " << buf.peak_level() << "\n\n";

    // Desabilita um efeito em runtime
    chain[1].set_enabled(false);
    std::cout << "Reverb desabilitado:\n" << chain.describe() << "\n\n";
}

// ── Demonstração de Decorator ─────────────────────────────────────────────────
void demo_decorator() {
    std::cout << "=== Padrão Decorator: metering_decorator ===\n\n";

    audio_buffer buf = make_sine(220.0f, 0.05f);

    // Envolve um gain_effect com metering sem modificar gain_effect
    auto metered = std::make_unique<metering_decorator>(
        effect_factory::make_gain(0.5f));

    metered->process(buf);

    std::cout << "  Pico de entrada:  " << metered->last_input_peak()  << "\n";
    std::cout << "  Pico de saída:    " << metered->last_output_peak() << "\n";
    std::cout << "  Redução de ganho: "
              << std::setprecision(1)
              << (1.0f - metered->last_output_peak() / metered->last_input_peak()) * 100.0f
              << "%\n\n";
}

// ── Demonstração de Composite ─────────────────────────────────────────────────
void demo_composite() {
    std::cout << "=== Padrão Composite: effect_group ===\n\n";

    audio_buffer buf = make_sine(880.0f, 0.05f);

    // Grupo de masterização tratado como um único efeito
    auto mastering = std::make_unique<effect_group>("mastering");
    mastering->add(effect_factory::make_gain(0.8f));
    mastering->add(effect_factory::make_reverb(0.1f, 0.1f));

    // O grupo pode ser adicionado a uma cadeia normal
    effect_chain chain;
    chain.add(std::move(mastering));
    chain.add(effect_factory::make_gain(0.9f));   // efeito individual após o grupo

    std::cout << chain.describe() << "\n\n";
    chain.process(buf);
    std::cout << "Após chain com Composite — pico: " << buf.peak_level() << "\n\n";
}

// ── Demonstração de Observer ──────────────────────────────────────────────────
void demo_observer() {
    std::cout << "=== Padrão Observer: transport ===\n\n";

    transport tp;
    console_transport_observer obs;
    tp.add_observer(&obs);

    tp.play();
    tp.seek(12.5);
    tp.record();
    tp.stop();
    std::cout << "\n";
}

// ── Demonstração de projeto completo + serialização ───────────────────────────
void demo_projeto_json() {
    std::cout << "=== Projeto Completo + Serialização JSON ===\n\n";

    // Configuração global (Singleton)
    auto& cfg = audio_config::instance();
    cfg.set_master_volume(0.9f);
    cfg.set_metering(true);
    std::cout << "Volume master: " << cfg.master_volume() << "\n";
    std::cout << "Metering: " << (cfg.metering_enabled() ? "on" : "off") << "\n\n";

    // Cria projeto com duas tracks
    project proj{"Demo Sintonia v1.x", 44100.0f};

    // Track 1: baixo (senoide 110 Hz) com ganho
    audio_buffer bass_buf = make_sine(110.0f, 1.0f);
    track bass{"baixo", std::move(bass_buf)};
    bass.set_gain(0.8f);
    bass.effects().add(effect_factory::make_gain(0.6f));
    proj.add_track(std::move(bass));

    // Track 2: melodia (senoide 440 Hz) com reverb
    audio_buffer mel_buf = make_sine(440.0f, 1.0f);
    track mel{"melodia", std::move(mel_buf)};
    mel.effects().add(effect_factory::make_reverb(0.4f, 0.3f));
    proj.add_track(std::move(mel));

    std::cout << "Projeto '" << proj.name() << "': "
              << proj.track_count() << " track(s)\n";

    // Mix down
    auto mixed = proj.mix_down();
    std::cout << "Mix down — pico normalizado: " << mixed.peak_level() << "\n";

    // Serializa para JSON
    const std::string path = "/tmp/sintonia_demo.json";
    json_repository repo;
    repo.save(proj, path);
    std::cout << "Projeto salvo em: " << path << "\n";

    // Recarrega e verifica
    auto loaded = repo.load(path);
    std::cout << "Projeto recarregado: '" << loaded->name()
              << "' — " << loaded->track_count() << " track(s)\n\n";
}

// ── main ──────────────────────────────────────────────────────────────────────
int main() {
    std::cout << "🎵 Sintonia v1.x — Efeitos, Padrões e Serialização\n";
    std::cout << "DINF00078 — Programação Orientada a Objetos — UFPB 2026.1\n";
    std::cout << std::string(60, '─') << "\n\n";

    demo_polimorfismo();
    demo_decorator();
    demo_composite();
    demo_observer();
    demo_projeto_json();

    std::cout << "✅ Todos os exemplos concluídos sem erros.\n";
    return 0;
}
