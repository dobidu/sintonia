// ─────────────────────────────────────────────────────────────────────────────
// Sintonia v0.1 / v0.3 — Exemplo: sample e audio_buffer
// Cap. 1–4 e Cap. 8–9 da apostila POO UFPB 2026.1
// ─────────────────────────────────────────────────────────────────────────────
// Conceitos demonstrados:
//   - Encapsulamento: sample com amplitude validada em [-1.0, 1.0]
//   - Regra do zero: audio_buffer sem nenhuma operação especial declarada
//   - RAII: audio_buffer libera memória ao sair de escopo
//   - Operadores sobrecarregados: +, *, +=, <<
//   - const-correctness: métodos const em sample
//   - Semântica de movimento: retorno de função sem cópia
// ─────────────────────────────────────────────────────────────────────────────
#include <iostream>
#include <iomanip>
#include <cmath>
#include "sintonia/sample.hpp"
#include "sintonia/audio_buffer.hpp"

// ── Gera onda senoidal em um buffer ──────────────────────────────────────────
// Demonstra: semântica de movimento no retorno (NRVO ou move)
audio_buffer generate_sine(std::size_t num_samples,
                            float frequency,
                            float sample_rate = 44100.0f) {
    audio_buffer buf{num_samples, sample_rate};
    constexpr float TWO_PI = 6.2831853f;
    for (std::size_t i = 0; i < num_samples; ++i)
        buf.at_unsafe(i) = std::sin(TWO_PI * frequency * static_cast<float>(i) / sample_rate);
    return buf;   // movimento (NRVO) — sem cópia extra
}

// ── Demonstração de sample ────────────────────────────────────────────────────
void demo_sample() {
    std::cout << "=== Demonstração: class sample ===\n\n";

    // Construção e acesso
    sample s1{0.5f};
    sample s2{-0.3f, 48000.0f};
    std::cout << s1 << "\n";
    std::cout << s2 << "\n";

    // Operadores aritméticos
    sample soma   = s1 + s2;
    sample ganho  = s1 * 2.0f;
    sample ganho2 = 0.5f * s1;   // comutatividade
    std::cout << "s1 + s2     = " << soma   << "\n";
    std::cout << "s1 * 2.0    = " << ganho  << "\n";
    std::cout << "0.5 * s1    = " << ganho2 << "\n";

    // Validação — demonstra que amplitude inválida lança exceção
    try {
        sample invalido{1.5f};
    } catch (const std::domain_error& e) {
        std::cout << "✓ Exceção capturada: " << e.what() << "\n";
    }

    std::cout << "\n";
}

// ── Demonstração de audio_buffer ──────────────────────────────────────────────
void demo_audio_buffer() {
    std::cout << "=== Demonstração: class audio_buffer ===\n\n";

    // Geração de onda senoidal — 440 Hz (Lá 4), 0.1 segundo
    constexpr float SR    = 44100.0f;
    constexpr float FREQ  = 440.0f;
    constexpr std::size_t N = static_cast<std::size_t>(SR * 0.1f);

    audio_buffer sine = generate_sine(N, FREQ, SR);

    std::cout << "Buffer gerado: " << sine.size() << " samples @ "
              << static_cast<int>(sine.sample_rate()) << " Hz\n";
    std::cout << "Pico (peak):   " << std::fixed << std::setprecision(4)
              << sine.peak_level() << "\n";
    std::cout << "RMS:           " << sine.rms_level()  << "\n";

    // Aplicar ganho
    audio_buffer quiet = sine.transformed([](float s) { return s * 0.5f; });
    std::cout << "Após ganho 0.5 — pico: " << quiet.peak_level() << "\n";

    // Normalização
    audio_buffer loud = sine;
    loud *= 0.1f;   // atenua para simular sinal fraco
    std::cout << "Antes de normalizar — pico: " << loud.peak_level() << "\n";
    loud.normalize();
    std::cout << "Após normalizar     — pico: " << loud.peak_level() << "\n";

    // Semântica de cópia: buffers independentes
    audio_buffer copy = sine;
    copy.clear();
    std::cout << "Após clear() na cópia — pico original: "
              << sine.peak_level() << " (inalterado)\n";

    // Mix de dois buffers
    audio_buffer mix_result = mix(sine, quiet);
    std::cout << "Mix (sine + quiet/2) — pico: " << mix_result.peak_level() << "\n";

    std::cout << "\n";
}

// ── main ──────────────────────────────────────────────────────────────────────
int main() {
    std::cout << "🎵 Sintonia v0.3 — Exemplo de sample e audio_buffer\n";
    std::cout << "DINF00078 — Programação Orientada a Objetos — UFPB 2026.1\n\n";

    demo_sample();
    demo_audio_buffer();

    std::cout << "✅ Exemplo concluído sem erros.\n";
    return 0;
}
