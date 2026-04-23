// test_effects.cpp — Testes dos efeitos concretos
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "sintonia/effects/gain_effect.hpp"
#include "sintonia/effects/reverb_effect.hpp"
#include "sintonia/effects/delay_effect.hpp"
#include "sintonia/effects/effect_decorator.hpp"
#include "sintonia/effects/effect_group.hpp"

using Catch::Approx;

// ── gain_effect ───────────────────────────────────────────────────────────────
TEST_CASE("gain_effect: atenuação", "[gain][efeito]") {
    gain_effect g{0.5f};
    audio_buffer buf{4, 44100.0f};
    buf[0] = 0.8f;  buf[1] = 0.6f;  buf[2] = 0.4f;  buf[3] = 0.2f;

    g.process(buf);

    REQUIRE(buf[0] == Approx(0.4f));
    REQUIRE(buf[1] == Approx(0.3f));
    REQUIRE(buf[2] == Approx(0.2f));
    REQUIRE(buf[3] == Approx(0.1f));
}

TEST_CASE("gain_effect: desabilitado não processa", "[gain][efeito]") {
    gain_effect g{0.0f};   // fator zero — zeraria tudo
    g.set_enabled(false);

    audio_buffer buf{3, 44100.0f};
    buf[0] = 0.5f;  buf[1] = 0.3f;  buf[2] = 0.7f;

    g.process(buf);  // não deve fazer nada

    REQUIRE(buf[0] == Approx(0.5f));
    REQUIRE(buf[1] == Approx(0.3f));
}

TEST_CASE("gain_effect: buffer vazio não causa erro", "[gain][efeito]") {
    gain_effect g{2.0f};
    audio_buffer empty;
    REQUIRE_NOTHROW(g.process(empty));
}

TEST_CASE("gain_effect: clone() produz cópia independente", "[gain][clone]") {
    gain_effect g{0.7f};
    auto clone = g.clone();

    REQUIRE(clone->name() == g.name());
    REQUIRE(dynamic_cast<gain_effect*>(clone.get())->factor() == Approx(0.7f));

    // Modificar o clone não afeta o original
    dynamic_cast<gain_effect*>(clone.get())->set_factor(0.1f);
    REQUIRE(g.factor() == Approx(0.7f));
}

// ── reverb_effect ─────────────────────────────────────────────────────────────
TEST_CASE("reverb_effect: não altera tamanho do buffer", "[reverb][efeito]") {
    reverb_effect r{0.3f, 0.3f};
    audio_buffer buf{512, 44100.0f};
    buf[0] = 0.8f;
    auto orig_size = buf.size();

    r.process(buf);
    REQUIRE(buf.size() == orig_size);
}

TEST_CASE("reverb_effect: buffer silencioso permanece silencioso", "[reverb][efeito]") {
    reverb_effect r{0.5f, 0.5f};
    audio_buffer buf{256, 44100.0f};   // zeros

    r.process(buf);

    for (std::size_t i = 0; i < buf.size(); ++i)
        REQUIRE(buf[i] == Approx(0.0f));
}

// ── delay_effect ──────────────────────────────────────────────────────────────
TEST_CASE("delay_effect: não altera tamanho do buffer", "[delay][efeito]") {
    delay_effect d{250.0f, 0.4f};
    audio_buffer buf{1024, 44100.0f};
    auto orig_size = buf.size();

    d.process(buf);
    REQUIRE(buf.size() == orig_size);
}

// ── metering_decorator ────────────────────────────────────────────────────────
TEST_CASE("metering_decorator: registra pico antes e depois", "[decorator]") {
    audio_buffer buf{4, 44100.0f};
    buf[0] = 0.8f;  buf[1] = 0.4f;

    auto meter = std::make_unique<metering_decorator>(
        std::make_unique<gain_effect>(0.5f));

    meter->process(buf);

    REQUIRE(meter->last_input_peak()  == Approx(0.8f));
    REQUIRE(meter->last_output_peak() == Approx(0.4f));
}

// ── effect_group (Composite) ──────────────────────────────────────────────────
TEST_CASE("effect_group: aplica efeitos em sequência", "[composite]") {
    audio_buffer buf{4, 44100.0f};
    buf[0] = 1.0f;

    auto group = std::make_unique<effect_group>("test_group");
    group->add(std::make_unique<gain_effect>(0.5f));  // 1.0 → 0.5
    group->add(std::make_unique<gain_effect>(0.5f));  // 0.5 → 0.25

    group->process(buf);
    REQUIRE(buf[0] == Approx(0.25f));
}
