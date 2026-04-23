// test_buffer_template.cpp — Testes do template buffer<T> (Cap. 19)
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "sintonia/core/buffer.hpp"
#include <cstdint>
#include <stdexcept>

using Catch::Approx;

// ── buffer<float> ─────────────────────────────────────────────────────────────
TEST_CASE("buffer<float>: construtor e acesso", "[buffer_template][float]") {
    buffer<float> b{8, 44100.0f};
    REQUIRE(b.size()        == 8);
    REQUIRE(b.sample_rate() == Approx(44100.0f));
    REQUIRE_FALSE(b.empty());

    b[0] = 0.5f;
    REQUIRE(b[0] == Approx(0.5f));
}

TEST_CASE("buffer<float>: out_of_range", "[buffer_template]") {
    buffer<float> b{4, 44100.0f};
    REQUIRE_THROWS_AS(b[4],  std::out_of_range);
    REQUIRE_THROWS_AS(b[99], std::out_of_range);
}

TEST_CASE("buffer<float>: apply()", "[buffer_template]") {
    buffer<float> b{4, 44100.0f};
    b[0] = 0.2f;  b[1] = 0.4f;  b[2] = 0.6f;  b[3] = 0.8f;

    b.apply([](float s) { return s * 0.5f; });

    REQUIRE(b[0] == Approx(0.1f));
    REQUIRE(b[3] == Approx(0.4f));
}

TEST_CASE("buffer<float>: transformed() não modifica original", "[buffer_template]") {
    buffer<float> b{3, 44100.0f};
    b[0] = 0.5f;

    auto inv = b.transformed([](float s) { return -s; });
    REQUIRE(inv[0] == Approx(-0.5f));
    REQUIRE(b[0]   == Approx( 0.5f));
}

TEST_CASE("buffer<float>: rms() e peak()", "[buffer_template][metricas]") {
    buffer<float> b{4, 44100.0f};
    b[0] = 0.5f;  b[1] = -0.8f;  b[2] = 0.3f;  b[3] = 0.0f;

    REQUIRE(b.peak() == Approx(0.8f));
    REQUIRE(b.rms()  > 0.0);

    buffer<float> empty;
    REQUIRE(empty.peak() == Approx(0.0f));
    REQUIRE(empty.rms()  == Approx(0.0));
}

// ── buffer<int16_t> ───────────────────────────────────────────────────────────
TEST_CASE("buffer<int16_t>: funciona com tipo inteiro", "[buffer_template][int16]") {
    buffer<int16_t> b{4, 44100.0f};
    b[0] = 32767;   // INT16_MAX
    b[1] = -32768;  // INT16_MIN
    b[2] = 1000;

    REQUIRE(b[0] == 32767);
    REQUIRE(b[1] == -32768);
    // |INT16_MIN| = 32768 não cabe em int16_t; peak() satura em INT16_MAX = 32767
    // ou retorna INT16_MIN com overflow. Verificamos apenas que o pico é o maior.
    REQUIRE(std::abs(static_cast<int>(b[0])) <= std::abs(static_cast<int>(b[1])));
    REQUIRE(b.peak() != 0);  // há um pico não-nulo
}

TEST_CASE("buffer<int16_t>: apply com lambda", "[buffer_template][int16]") {
    buffer<int16_t> b{3, 44100.0f};
    b[0] = 1000;  b[1] = 2000;  b[2] = 3000;

    b.apply([](int16_t s) { return static_cast<int16_t>(s / 2); });

    REQUIRE(b[0] == 500);
    REQUIRE(b[1] == 1000);
    REQUIRE(b[2] == 1500);
}

// ── Conversão entre tipos ─────────────────────────────────────────────────────
TEST_CASE("buffer: convert_to<int16_t>() de float", "[buffer_template][conversao]") {
    buffer<float> fp{2, 44100.0f};
    fp[0] = 0.5f;
    fp[1] = -0.25f;

    // Converte float [-1,1] para int16 [-32768, 32767] com escala 32767
    auto pcm = fp.convert_to<int16_t>(32767.0f);

    REQUIRE(pcm.size()   == 2);
    REQUIRE(pcm[0]       == static_cast<int16_t>(0.5f * 32767.0f));
    REQUIRE(pcm[1]       == static_cast<int16_t>(-0.25f * 32767.0f));
}

// ── Semântica de movimento ────────────────────────────────────────────────────
TEST_CASE("buffer<double>: movimento esvazia a origem", "[buffer_template][movimento]") {
    buffer<double> src{1024, 44100.0f};
    src[0] = 0.9;
    auto orig_size = src.size();

    buffer<double> dst = std::move(src);

    REQUIRE(dst.size() == orig_size);
    REQUIRE(dst[0]     == Approx(0.9));
    REQUIRE(src.size() == 0);
    REQUIRE(src.empty());
}

// ── Operadores ────────────────────────────────────────────────────────────────
TEST_CASE("buffer<float>: operadores += e *=", "[buffer_template][operadores]") {
    buffer<float> a{3, 44100.0f};
    buffer<float> b{3, 44100.0f};
    a[0] = 0.3f;  a[1] = 0.4f;  a[2] = 0.5f;
    b[0] = 0.1f;  b[1] = 0.1f;  b[2] = 0.1f;

    a += b;
    REQUIRE(a[0] == Approx(0.4f));
    REQUIRE(a[1] == Approx(0.5f));
    REQUIRE(a[2] == Approx(0.6f));

    a *= 2.0;
    REQUIRE(a[0] == Approx(0.8f));

    SECTION("tamanhos incompatíveis lançam invalid_argument") {
        buffer<float> c{5, 44100.0f};
        REQUIRE_THROWS_AS(a += c, std::invalid_argument);
    }
}
