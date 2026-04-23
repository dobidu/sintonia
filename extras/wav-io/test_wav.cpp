// test_wav.cpp — Demo e testes de wav_reader / wav_writer
// Sintonia v0.3 — I/O binário WAV
//
// Como compilar e executar:
//   g++ -std=c++17 -Wall -Wextra -DWAV_IO_IMPLEMENTATION test_wav.cpp -o test_wav
//   ./test_wav
#define WAV_IO_IMPLEMENTATION
#include "wav_reader.hpp"
#include <cassert>
#include <cmath>
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

// ── Gera onda senoidal em memória ─────────────────────────────────────────────
static std::vector<float> make_sine(float freq, float duration_s,
                                     float sample_rate = 44100.0f) {
    auto n = static_cast<size_t>(sample_rate * duration_s);
    std::vector<float> buf(n);
    const double TWO_PI = 6.28318530718;
    for (size_t i = 0; i < n; ++i)
        buf[i] = std::sin(TWO_PI * freq * static_cast<double>(i) / sample_rate);
    return buf;
}

// ── Testes ────────────────────────────────────────────────────────────────────
static void test_round_trip() {
    std::cout << "Teste: round-trip WAV (escreve → lê → verifica)... ";

    const std::string path = "/tmp/sintonia_test.wav";
    const float SR = 44100.0f;
    auto original = make_sine(440.0f, 0.1f, SR);  // 4410 samples, 440 Hz

    // Escreve
    wav_writer::save(path, original, 44100, 1);
    assert(fs::exists(path));

    // Lê
    wav_reader reader{path};
    assert(reader.sample_rate()     == 44100);
    assert(reader.num_channels()    == 1);
    assert(reader.bits_per_sample() == 16);
    assert(reader.num_frames()      == original.size());

    auto loaded = reader.read_samples();
    assert(loaded.size() == original.size());

    // Verifica que os valores são próximos (arredondamento int16 tolera ~0.00004)
    for (size_t i = 0; i < loaded.size(); ++i)
        assert(std::abs(loaded[i] - original[i]) < 0.0002f);

    fs::remove(path);
    std::cout << "OK\n";
}

static void test_optional_load_missing() {
    std::cout << "Teste: load() de arquivo inexistente retorna nullopt... ";
    auto result = wav_reader::load("/tmp/nao_existe_sintonia_123.wav");
    assert(!result.has_value());
    std::cout << "OK\n";
}

static void test_stereo() {
    std::cout << "Teste: WAV estéreo (2 canais)... ";
    const std::string path = "/tmp/sintonia_stereo.wav";

    // Interleaved: L, R, L, R...
    auto left  = make_sine(440.0f, 0.05f);
    auto right = make_sine(880.0f, 0.05f);
    std::vector<float> stereo;
    for (size_t i = 0; i < left.size(); ++i) {
        stereo.push_back(left[i]);
        stereo.push_back(right[i]);
    }

    wav_writer::save(path, stereo, 44100, 2);

    wav_reader reader{path};
    assert(reader.num_channels() == 2);
    assert(reader.num_frames()   == left.size());

    fs::remove(path);
    std::cout << "OK\n";
}

static void demo_optional_style() {
    std::cout << "\nDemo: estilo com std::optional (v0.3 → v2.1):\n";

    // Usando optional: não lança exceção — verifica o resultado
    auto samples = wav_reader::load("/tmp/nao_existe.wav");
    if (samples) {
        std::cout << "  Carregado: " << samples->size() << " samples\n";
    } else {
        std::cout << "  Arquivo nao encontrado — tratado com optional, sem excecao\n";
    }

    // Criando arquivo temporário para demonstrar o sucesso
    const std::string path = "/tmp/demo.wav";
    wav_writer::save(path, make_sine(220.0f, 0.1f));
    auto ok = wav_reader::load(path);
    if (ok) {
        std::cout << "  Carregado com sucesso: " << ok->size() << " samples\n";
    }
    fs::remove(path);
}

int main() {
    std::cout << "=== Sintonia v0.3 — WAV I/O (RIFF) ===\n\n";
    test_round_trip();
    test_optional_load_missing();
    test_stereo();
    demo_optional_style();
    std::cout << "\nTodos os testes passaram.\n";
    return 0;
}
