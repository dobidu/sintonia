// test_effect_chain.cpp
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "sintonia/effects/effect_chain.hpp"
#include "sintonia/effects/gain_effect.hpp"

using Catch::Approx;

TEST_CASE("effect_chain: cadeia vazia não modifica buffer", "[effect_chain]") {
    effect_chain chain;
    audio_buffer buf{4, 44100.0f};
    buf[0] = 0.5f;

    chain.process(buf);
    REQUIRE(buf[0] == Approx(0.5f));
    REQUIRE(chain.empty());
    REQUIRE(chain.size() == 0);
}

TEST_CASE("effect_chain: processa efeitos em ordem", "[effect_chain]") {
    effect_chain chain;
    chain.add(std::make_unique<gain_effect>(0.5f));  // × 0.5
    chain.add(std::make_unique<gain_effect>(0.5f));  // × 0.5 = × 0.25 total

    audio_buffer buf{2, 44100.0f};
    buf[0] = 1.0f;  buf[1] = 0.8f;

    chain.process(buf);
    REQUIRE(buf[0] == Approx(0.25f));
    REQUIRE(buf[1] == Approx(0.20f));
    REQUIRE(chain.size() == 2);
}

TEST_CASE("effect_chain: pula efeitos desabilitados", "[effect_chain]") {
    effect_chain chain;
    chain.add(std::make_unique<gain_effect>(0.0f));  // zeraria tudo
    chain[0].set_enabled(false);

    audio_buffer buf{2, 44100.0f};
    buf[0] = 0.7f;

    chain.process(buf);
    REQUIRE(buf[0] == Approx(0.7f));  // não foi alterado
}

TEST_CASE("effect_chain: remove por índice", "[effect_chain]") {
    effect_chain chain;
    chain.add(std::make_unique<gain_effect>(0.5f));
    chain.add(std::make_unique<gain_effect>(0.2f));
    REQUIRE(chain.size() == 2);

    chain.remove(0);
    REQUIRE(chain.size() == 1);

    SECTION("índice inválido lança out_of_range") {
        REQUIRE_THROWS_AS(chain.remove(5), std::out_of_range);
    }
}

TEST_CASE("effect_chain: cópia profunda via construtor de cópia", "[effect_chain][copia]") {
    effect_chain orig;
    orig.add(std::make_unique<gain_effect>(0.5f));

    effect_chain copy = orig;   // construtor de cópia — chama clone()
    REQUIRE(copy.size() == orig.size());

    // Modificar cópia não afeta original
    copy[0].set_enabled(false);
    REQUIRE(orig[0].enabled() == true);
}
