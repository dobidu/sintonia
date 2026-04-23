// test_patterns.cpp — Observer, Factory, Singleton
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "sintonia/patterns/transport.hpp"
#include "sintonia/patterns/effect_factory.hpp"
#include "sintonia/patterns/audio_config.hpp"
#include "sintonia/effects/gain_effect.hpp"
#include "sintonia/effects/reverb_effect.hpp"
#include "sintonia/effects/delay_effect.hpp"
#include <stdexcept>
#include <vector>
#include <string>

using Catch::Approx;

// ── Observer: transport ───────────────────────────────────────────────────────

/// Implementação de observer para testes — registra eventos recebidos.
class test_observer : public transport_observer {
public:
    std::vector<std::string> log;

    void on_play()              override { log.push_back("play"); }
    void on_stop()              override { log.push_back("stop"); }
    void on_record()            override { log.push_back("record"); }
    void on_seek(double pos)    override { log.push_back("seek:" + std::to_string(pos)); }
};

TEST_CASE("transport: notifica observers ao mudar estado", "[transport][observer]") {
    transport t;
    test_observer obs;
    t.add_observer(&obs);

    t.play();
    t.stop();
    t.record();

    REQUIRE(obs.log.size() == 3);
    REQUIRE(obs.log[0] == "play");
    REQUIRE(obs.log[1] == "stop");
    REQUIRE(obs.log[2] == "record");
}

TEST_CASE("transport: notifica múltiplos observers", "[transport][observer]") {
    transport t;
    test_observer obs1, obs2;
    t.add_observer(&obs1);
    t.add_observer(&obs2);

    t.play();

    REQUIRE(obs1.log.size() == 1);
    REQUIRE(obs2.log.size() == 1);
}

TEST_CASE("transport: remove_observer para notificação", "[transport][observer]") {
    transport t;
    test_observer obs;
    t.add_observer(&obs);
    t.play();
    REQUIRE(obs.log.size() == 1);

    t.remove_observer(&obs);
    t.stop();                    // obs não deve receber
    REQUIRE(obs.log.size() == 1);
}

TEST_CASE("transport: estado correto após comandos", "[transport]") {
    transport t;
    REQUIRE(t.current_state() == transport::state::stopped);
    REQUIRE_FALSE(t.is_playing());

    t.play();
    REQUIRE(t.is_playing());
    REQUIRE(t.current_state() == transport::state::playing);

    t.stop();
    REQUIRE_FALSE(t.is_playing());
    REQUIRE(t.current_state() == transport::state::stopped);
}

TEST_CASE("transport: seek notifica com posição correta", "[transport]") {
    transport t;
    test_observer obs;
    t.add_observer(&obs);

    t.seek(3.5);
    REQUIRE(obs.log.size() == 1);
    REQUIRE(obs.log[0].find("seek:") != std::string::npos);
    REQUIRE(t.position_seconds() == Approx(3.5));
}

// ── Factory Method: effect_factory ───────────────────────────────────────────
TEST_CASE("effect_factory: cria tipos corretos", "[factory]") {
    SECTION("gain") {
        auto e = effect_factory::create("gain");
        REQUIRE(e != nullptr);
        REQUIRE(dynamic_cast<gain_effect*>(e.get()) != nullptr);
    }
    SECTION("reverb") {
        auto e = effect_factory::create("reverb");
        REQUIRE(e != nullptr);
        REQUIRE(dynamic_cast<reverb_effect*>(e.get()) != nullptr);
    }
    SECTION("delay") {
        auto e = effect_factory::create("delay");
        REQUIRE(e != nullptr);
        REQUIRE(dynamic_cast<delay_effect*>(e.get()) != nullptr);
    }
    SECTION("tipo desconhecido lança invalid_argument") {
        REQUIRE_THROWS_AS(effect_factory::create("xyzzy"), std::invalid_argument);
    }
}

TEST_CASE("effect_factory: make_gain com fator", "[factory]") {
    auto e = effect_factory::make_gain(0.7f);
    auto* g = dynamic_cast<gain_effect*>(e.get());
    REQUIRE(g != nullptr);
    REQUIRE(g->factor() == Approx(0.7f));
}

TEST_CASE("effect_factory: make_reverb com parâmetros", "[factory]") {
    auto e = effect_factory::make_reverb(0.6f, 0.4f);
    auto* r = dynamic_cast<reverb_effect*>(e.get());
    REQUIRE(r != nullptr);
    REQUIRE(r->room_size() == Approx(0.6f));
    REQUIRE(r->wet()       == Approx(0.4f));
}

// ── Singleton: audio_config ───────────────────────────────────────────────────
TEST_CASE("audio_config: singleton retorna mesma instância", "[singleton]") {
    auto& a = audio_config::instance();
    auto& b = audio_config::instance();
    REQUIRE(&a == &b);
}

TEST_CASE("audio_config: valores padrão", "[singleton]") {
    auto& cfg = audio_config::instance();
    // Resetar para valores padrão antes do teste
    cfg.set_master_volume(1.0f);
    cfg.set_default_rate(44100.0f);

    REQUIRE(cfg.master_volume() == Approx(1.0f));
    REQUIRE(cfg.default_rate()  == Approx(44100.0f));
    REQUIRE_FALSE(cfg.metering_enabled());
}

TEST_CASE("audio_config: validação de master_volume", "[singleton]") {
    auto& cfg = audio_config::instance();
    REQUIRE_THROWS_AS(cfg.set_master_volume(-0.1f), std::domain_error);
    REQUIRE_THROWS_AS(cfg.set_master_volume(2.1f),  std::domain_error);
    REQUIRE_NOTHROW(cfg.set_master_volume(0.0f));
    REQUIRE_NOTHROW(cfg.set_master_volume(2.0f));
}
