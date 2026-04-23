// test_sample.cpp — Testes Catch2 para a classe sample
// Sintonia — Cap. 8, 9 e 13 da apostila POO UFPB 2026.1
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "sintonia/sample.hpp"
#include <stdexcept>

using Catch::Approx;

// ─────────────────────────────────────────────────────────────────────────────
// Construção
// ─────────────────────────────────────────────────────────────────────────────
TEST_CASE("sample: construtor padrão", "[sample][construtor]") {
    sample s;
    REQUIRE(s.amplitude()   == 0.0f);
    REQUIRE(s.sample_rate() == Approx(44100.0f));
    REQUIRE(s.is_silent());
}

TEST_CASE("sample: construtor parametrizado", "[sample][construtor]") {
    SECTION("amplitude zero") {
        sample s{0.0f};
        REQUIRE(s.amplitude() == 0.0f);
        REQUIRE(s.is_silent());
    }
    SECTION("amplitude positiva") {
        sample s{0.5f};
        REQUIRE(s.amplitude() == Approx(0.5f));
        REQUIRE_FALSE(s.is_silent());
    }
    SECTION("amplitude negativa") {
        sample s{-0.7f};
        REQUIRE(s.amplitude() == Approx(-0.7f));
    }
    SECTION("taxa de amostragem customizada") {
        sample s{0.3f, 48000.0f};
        REQUIRE(s.sample_rate() == Approx(48000.0f));
    }
    SECTION("amplitude no limite superior") {
        sample s{1.0f};
        REQUIRE(s.amplitude() == Approx(1.0f));
        REQUIRE(s.is_clipping());
    }
    SECTION("amplitude no limite inferior") {
        sample s{-1.0f};
        REQUIRE(s.amplitude() == Approx(-1.0f));
        REQUIRE(s.is_clipping());
    }
}

TEST_CASE("sample: construtor com parâmetros inválidos", "[sample][construtor][excecao]") {
    SECTION("amplitude acima de 1.0 lança domain_error") {
        REQUIRE_THROWS_AS(sample{1.1f},  std::domain_error);
        REQUIRE_THROWS_AS(sample{2.0f},  std::domain_error);
        REQUIRE_THROWS_AS(sample{999.f}, std::domain_error);
    }
    SECTION("amplitude abaixo de -1.0 lança domain_error") {
        REQUIRE_THROWS_AS(sample{-1.1f}, std::domain_error);
        REQUIRE_THROWS_AS(sample{-2.0f}, std::domain_error);
    }
    SECTION("sample_rate <= 0 lança invalid_argument") {
        REQUIRE_THROWS_AS((sample{0.5f, 0.0f}),  std::invalid_argument);
        REQUIRE_THROWS_AS((sample{0.5f, -1.0f}), std::invalid_argument);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Semântica de valor (cópia e movimento)
// ─────────────────────────────────────────────────────────────────────────────
TEST_CASE("sample: semântica de cópia", "[sample][copia]") {
    sample orig{0.6f};
    sample copy = orig;                     // construtor de cópia

    REQUIRE(copy.amplitude() == Approx(orig.amplitude()));

    copy.set_amplitude(0.1f);               // modifica a cópia
    REQUIRE(orig.amplitude() == Approx(0.6f));  // original inalterado
}

TEST_CASE("sample: semântica de movimento", "[sample][movimento]") {
    sample s{0.8f};
    sample moved = std::move(s);            // construtor de movimento
    REQUIRE(moved.amplitude() == Approx(0.8f));
    // s está em estado válido mas não especificado após move de tipo trivial
}

// ─────────────────────────────────────────────────────────────────────────────
// Operadores aritméticos (Cap. 13)
// ─────────────────────────────────────────────────────────────────────────────
TEST_CASE("sample: operador +=", "[sample][operadores]") {
    sample a{0.3f}, b{0.4f};
    a += b;
    REQUIRE(a.amplitude() == Approx(0.7f));
}

TEST_CASE("sample: operador + (não modifica operandos)", "[sample][operadores]") {
    sample a{0.3f}, b{0.4f};
    sample c = a + b;
    REQUIRE(c.amplitude() == Approx(0.7f));
    REQUIRE(a.amplitude() == Approx(0.3f));  // a inalterado
    REQUIRE(b.amplitude() == Approx(0.4f));  // b inalterado
}

TEST_CASE("sample: operador *= com fator", "[sample][operadores]") {
    sample s{0.8f};
    s *= 0.5f;
    REQUIRE(s.amplitude() == Approx(0.4f));
}

TEST_CASE("sample: operador * com escalar (ambos lados)", "[sample][operadores]") {
    sample s{0.5f};
    REQUIRE((s * 2.0f).amplitude() == Approx(1.0f));
    REQUIRE((2.0f * s).amplitude() == Approx(1.0f));  // comutatividade
    REQUIRE(s.amplitude() == Approx(0.5f));           // s inalterado
}

TEST_CASE("sample: clipping na soma", "[sample][operadores][clipping]") {
    sample a{0.8f}, b{0.6f};
    a += b;
    // Resultado seria 1.4 — deve ser saturado em 1.0
    REQUIRE(a.amplitude() <= 1.0f);
    REQUIRE(a.amplitude() == Approx(1.0f));
}

TEST_CASE("sample: operador de igualdade", "[sample][operadores]") {
    sample a{0.5f}, b{0.5f}, c{0.3f};
    REQUIRE(a == b);
    REQUIRE_FALSE(a == c);
}

// ─────────────────────────────────────────────────────────────────────────────
// Setter com validação
// ─────────────────────────────────────────────────────────────────────────────
TEST_CASE("sample: set_amplitude com validação", "[sample][setter]") {
    sample s;
    SECTION("valor válido") {
        s.set_amplitude(0.7f);
        REQUIRE(s.amplitude() == Approx(0.7f));
    }
    SECTION("valor inválido lança domain_error") {
        REQUIRE_THROWS_AS(s.set_amplitude(1.5f),  std::domain_error);
        REQUIRE_THROWS_AS(s.set_amplitude(-1.5f), std::domain_error);
    }
    SECTION("amplitude não muda após exceção") {
        float orig = s.amplitude();
        REQUIRE_THROWS(s.set_amplitude(99.0f));
        REQUIRE(s.amplitude() == Approx(orig));
    }
}
