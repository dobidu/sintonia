// test_audio_buffer.cpp — Testes Catch2 para audio_buffer
// Cap. 9, 12, 13 — RAII, movimento, operadores
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "sintonia/audio_buffer.hpp"
#include <stdexcept>

using Catch::Approx;

TEST_CASE("audio_buffer: construtor padrão", "[audio_buffer][construtor]") {
    audio_buffer buf;
    REQUIRE(buf.size()  == 0);
    REQUIRE(buf.empty() == true);
    REQUIRE(buf.sample_rate() == Approx(44100.0f));
}

TEST_CASE("audio_buffer: construtor parametrizado", "[audio_buffer][construtor]") {
    SECTION("buffer com samples zero") {
        audio_buffer buf{1024, 48000.0f};
        REQUIRE(buf.size() == 1024);
        REQUIRE(buf.empty() == false);
        REQUIRE(buf.sample_rate() == Approx(48000.0f));
        for (std::size_t i = 0; i < buf.size(); ++i)
            REQUIRE(buf[i] == Approx(0.0f));
    }
    SECTION("sample_rate inválido lança invalid_argument") {
        REQUIRE_THROWS_AS((audio_buffer{100, 0.0f}),  std::invalid_argument);
        REQUIRE_THROWS_AS((audio_buffer{100, -1.0f}), std::invalid_argument);
    }
    SECTION("tamanho zero é válido") {
        audio_buffer buf{0, 44100.0f};
        REQUIRE(buf.size() == 0);
        REQUIRE(buf.empty());
    }
}

TEST_CASE("audio_buffer: acesso por índice", "[audio_buffer][acesso]") {
    audio_buffer buf{10, 44100.0f};

    SECTION("leitura e escrita dentro dos limites") {
        buf[0] = 0.5f;
        buf[9] = -0.3f;
        REQUIRE(buf[0] == Approx(0.5f));
        REQUIRE(buf[9] == Approx(-0.3f));
    }
    SECTION("acesso fora dos limites lança out_of_range") {
        REQUIRE_THROWS_AS(buf[10],  std::out_of_range);
        REQUIRE_THROWS_AS(buf[100], std::out_of_range);
    }
    SECTION("acesso const fora dos limites lança out_of_range") {
        const audio_buffer& cbuf = buf;
        REQUIRE_THROWS_AS(cbuf[10], std::out_of_range);
    }
}

TEST_CASE("audio_buffer: semântica de cópia", "[audio_buffer][copia]") {
    audio_buffer src{5, 44100.0f};
    src[0] = 0.1f;  src[1] = 0.2f;

    audio_buffer copy = src;           // construtor de cópia (regra do zero)
    REQUIRE(copy[0] == Approx(0.1f));
    REQUIRE(copy[1] == Approx(0.2f));

    copy[0] = 0.9f;                    // modifica a cópia
    REQUIRE(src[0] == Approx(0.1f));   // original inalterado — cópia profunda
}

TEST_CASE("audio_buffer: semântica de movimento", "[audio_buffer][movimento]") {
    audio_buffer src{1024, 44100.0f};
    src[0] = 0.5f;
    std::size_t orig_size = src.size();

    audio_buffer dst = std::move(src);

    REQUIRE(dst.size() == orig_size);
    REQUIRE(dst[0]     == Approx(0.5f));
    REQUIRE(src.size() == 0);           // src esvaziado pelo movimento
    REQUIRE(src.empty());
}

TEST_CASE("audio_buffer: clear()", "[audio_buffer][operacoes]") {
    audio_buffer buf{5, 44100.0f};
    buf[0] = 0.5f;  buf[2] = -0.3f;
    buf.clear();
    for (std::size_t i = 0; i < buf.size(); ++i)
        REQUIRE(buf[i] == Approx(0.0f));
    REQUIRE(buf.size() == 5);           // tamanho mantido após clear
}

TEST_CASE("audio_buffer: apply()", "[audio_buffer][operacoes]") {
    audio_buffer buf{4, 44100.0f};
    buf[0] = 0.2f;  buf[1] = 0.4f;  buf[2] = 0.6f;  buf[3] = 0.8f;

    buf.apply([](float s) { return s * 2.0f; });

    REQUIRE(buf[0] == Approx(0.4f));
    REQUIRE(buf[1] == Approx(0.8f));
    REQUIRE(buf[2] == Approx(1.2f));
    REQUIRE(buf[3] == Approx(1.6f));
}

TEST_CASE("audio_buffer: transformed() não modifica original", "[audio_buffer][operacoes]") {
    audio_buffer buf{3, 44100.0f};
    buf[0] = 0.5f;  buf[1] = 0.3f;  buf[2] = 0.1f;

    auto inv = buf.transformed([](float s) { return -s; });

    REQUIRE(inv[0] == Approx(-0.5f));
    REQUIRE(buf[0] == Approx( 0.5f));  // original inalterado
}

TEST_CASE("audio_buffer: peak_level() e rms_level()", "[audio_buffer][metricas]") {
    audio_buffer buf{4, 44100.0f};
    buf[0] = 0.5f;  buf[1] = -0.8f;  buf[2] = 0.3f;  buf[3] = 0.1f;

    REQUIRE(buf.peak_level() == Approx(0.8f));
    REQUIRE(buf.rms_level()  > 0.0f);

    SECTION("buffer vazio retorna 0") {
        audio_buffer empty;
        REQUIRE(empty.peak_level() == Approx(0.0f));
        REQUIRE(empty.rms_level()  == Approx(0.0f));
    }
}

TEST_CASE("audio_buffer: normalize()", "[audio_buffer][operacoes]") {
    audio_buffer buf{3, 44100.0f};
    buf[0] = 0.2f;  buf[1] = 0.5f;  buf[2] = -0.4f;

    bool normalized = buf.normalize();

    REQUIRE(normalized);
    REQUIRE(buf.peak_level() == Approx(1.0f));

    SECTION("buffer silencioso retorna false") {
        audio_buffer silent{5, 44100.0f};
        REQUIRE_FALSE(silent.normalize());
    }
}

TEST_CASE("audio_buffer: operador +=", "[audio_buffer][operadores]") {
    audio_buffer a{3, 44100.0f};  a[0] = 0.2f;  a[1] = 0.3f;  a[2] = 0.1f;
    audio_buffer b{3, 44100.0f};  b[0] = 0.1f;  b[1] = 0.1f;  b[2] = 0.1f;

    a += b;
    REQUIRE(a[0] == Approx(0.3f));
    REQUIRE(a[1] == Approx(0.4f));
    REQUIRE(a[2] == Approx(0.2f));

    SECTION("tamanhos diferentes lançam invalid_argument") {
        audio_buffer c{5, 44100.0f};
        REQUIRE_THROWS_AS(a += c, std::invalid_argument);
    }
}

TEST_CASE("audio_buffer: operador *=", "[audio_buffer][operadores]") {
    audio_buffer buf{3, 44100.0f};
    buf[0] = 0.4f;  buf[1] = 0.6f;  buf[2] = 0.8f;

    buf *= 0.5f;
    REQUIRE(buf[0] == Approx(0.2f));
    REQUIRE(buf[1] == Approx(0.3f));
    REQUIRE(buf[2] == Approx(0.4f));
}

TEST_CASE("audio_buffer: função mix()", "[audio_buffer][mix]") {
    audio_buffer l{4, 44100.0f};  l[0] = 0.8f;
    audio_buffer r{4, 44100.0f};  r[0] = 0.4f;

    auto result = mix(l, r);
    // Cada um com ganho 0.5: (0.8*0.5 + 0.4*0.5) = 0.6
    REQUIRE(result[0] == Approx(0.6f));

    SECTION("tamanhos diferentes lançam invalid_argument") {
        audio_buffer big{8, 44100.0f};
        REQUIRE_THROWS_AS(mix(l, big), std::invalid_argument);
    }
}
