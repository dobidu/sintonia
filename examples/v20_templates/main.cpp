// Sintonia v2.0 — Exemplo: buffer<T> genérico e CRTP (C++17)
// Cap. 19 da apostila POO UFPB 2026.1
#include <iostream>
#include <iomanip>
#include <cstdint>
#include <cmath>
#include <chrono>
#include "sintonia/core/buffer.hpp"

// ── CRTP: efeito estático sem vtable ─────────────────────────────────────────
template <typename Derived>
class static_effect {
public:
    void process(buffer<float>& b) {
        static_cast<Derived*>(this)->process_impl(b);
    }
    std::string name() const {
        return static_cast<const Derived*>(this)->name_impl();
    }
};

class static_gain : public static_effect<static_gain> {
    float factor_;
public:
    explicit static_gain(float f) : factor_{f} {}
    void process_impl(buffer<float>& b) {
        b.apply([this](float s) { return s * factor_; });
    }
    std::string name_impl() const { return "StaticGain(" + std::to_string(factor_) + ")"; }
};

class static_normalize : public static_effect<static_normalize> {
public:
    void process_impl(buffer<float>& b) {
        float pk = b.peak();
        if (pk > 0.0f) b.apply([pk](float s) { return s / pk; });
    }
    std::string name_impl() const { return "StaticNormalize"; }
};

// Função template que aceita qualquer static_effect — resolvida em compilação
template <typename Effect>
void apply_static(Effect& eff, buffer<float>& b) {
    std::cout << "  Aplicando: " << eff.name() << "\n";
    eff.process(b);
}

// Gerador de senoide template (funciona com float e double)
template <typename T>
buffer<T> make_sine(std::size_t n, float freq, float sr = 44100.0f) {
    buffer<T> b{n, sr};
    const double TWO_PI = 6.28318530718;
    for (std::size_t i = 0; i < n; ++i)
        b.at_unsafe(i) = static_cast<T>(
            std::sin(TWO_PI * freq * static_cast<double>(i) / sr));
    return b;
}

void demo_buffer_float() {
    std::cout << "=== buffer<float>: senoide 440 Hz ===\n";
    auto b = make_sine<float>(512, 440.0f);
    std::cout << "  Tamanho: " << b.size() << " samples\n";
    std::cout << "  Pico:    " << std::fixed << std::setprecision(6) << b.peak() << "\n";
    std::cout << "  RMS:     " << b.rms() << "\n\n";
}

void demo_buffer_int16() {
    std::cout << "=== buffer<int16_t>: conversão de PCM ===\n";
    auto fp = make_sine<float>(8, 440.0f);
    auto pcm = fp.convert_to<int16_t>(32767.0f);

    for (std::size_t i = 0; i < 8; ++i)
        std::cout << "  [" << i << "] float=" << std::setw(9) << std::setprecision(4)
                  << fp[i] << "  int16=" << std::setw(7) << pcm[i] << "\n";
    std::cout << "\n";
}

void demo_crtp() {
    std::cout << "=== CRTP: polimorfismo estático sem vtable ===\n";
    auto b = make_sine<float>(1024, 220.0f);
    std::cout << "  Inicial — pico: " << b.peak() << "\n";

    static_gain      g{0.5f};
    static_normalize norm;
    apply_static(g,    b);
    std::cout << "  Após gain 0.5 — pico: " << b.peak() << "\n";
    apply_static(norm, b);
    std::cout << "  Após normalize — pico: " << b.peak() << "\n\n";
}

void demo_apply_lambda() {
    std::cout << "=== apply() com lambda (distorção s²) ===\n";
    buffer<float> b{8, 44100.0f};
    for (std::size_t i = 0; i < 8; ++i) b[i] = static_cast<float>(i) * 0.1f;

    std::cout << "  Antes: ";
    for (std::size_t i = 0; i < b.size(); ++i)
        std::cout << std::setprecision(1) << b[i] << " ";
    std::cout << "\n";

    b.apply([](float s) { return s * s; });
    std::cout << "  Após s²: ";
    for (std::size_t i = 0; i < b.size(); ++i)
        std::cout << std::setprecision(2) << b[i] << " ";
    std::cout << "\n\n";
}

void demo_benchmark() {
    std::cout << "=== Benchmark: CRTP (100x em 441000 samples) ===\n";
    constexpr std::size_t N = 44100 * 10;
    buffer<float> b{N, 44100.0f};
    for (std::size_t i = 0; i < N; ++i)
        b.at_unsafe(i) = static_cast<float>(i % 100) / 100.0f;

    static_gain g{0.7f};
    auto t1 = std::chrono::high_resolution_clock::now();
    for (int r = 0; r < 100; ++r) g.process(b);  // direto, sem print
    auto t2 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
    std::cout << "  Tempo: " << std::fixed << std::setprecision(2) << ms << " ms\n\n";
}

int main() {
    std::cout << "🎵 Sintonia v2.0 — Templates e CRTP (C++17)\n";
    std::cout << "DINF00078 — Programação Orientada a Objetos — UFPB 2026.1\n";
    std::cout << std::string(60, '-') << "\n\n";
    demo_buffer_float();
    demo_buffer_int16();
    demo_crtp();
    demo_apply_lambda();
    demo_benchmark();
    std::cout << "Concluido sem erros.\n";
}
