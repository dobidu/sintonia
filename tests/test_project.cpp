// test_project.cpp — Testes de track, project e serialização JSON
#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>
#include "sintonia/track.hpp"
#include "sintonia/project.hpp"
#include "sintonia/effects/gain_effect.hpp"
#include "sintonia/io/json_repository.hpp"
#include <filesystem>
#include <stdexcept>

using Catch::Approx;
namespace fs = std::filesystem;

// ── track ─────────────────────────────────────────────────────────────────────
TEST_CASE("track: construção básica", "[track]") {
    track t{"bateria", 44100.0f};
    REQUIRE(t.name()        == "bateria");
    REQUIRE(t.sample_rate() == Approx(44100.0f));
    REQUIRE(t.size()        == 0);
    REQUIRE(t.gain()        == Approx(1.0f));
    REQUIRE_FALSE(t.muted());
    REQUIRE_FALSE(t.soloed());
}

TEST_CASE("track: construção com audio_buffer", "[track]") {
    audio_buffer buf{512, 48000.0f};
    buf[0] = 0.5f;

    track t{"baixo", std::move(buf)};
    REQUIRE(t.name()   == "baixo");
    REQUIRE(t.size()   == 512);
    REQUIRE(t.sample_rate() == Approx(48000.0f));
    REQUIRE(t.buffer()[0]   == Approx(0.5f));
}

TEST_CASE("track: render com ganho", "[track][render]") {
    audio_buffer buf{4, 44100.0f};
    buf[0] = 1.0f;  buf[1] = 0.5f;  buf[2] = 0.3f;  buf[3] = 0.0f;

    track t{"voz", buf};
    t.set_gain(0.5f);

    auto rendered = t.render();
    REQUIRE(rendered[0] == Approx(0.5f));
    REQUIRE(rendered[1] == Approx(0.25f));
}

TEST_CASE("track: render silenciada retorna zeros", "[track][render]") {
    audio_buffer buf{4, 44100.0f};
    buf[0] = 0.9f;  buf[1] = 0.7f;

    track t{"guitarra", buf};
    t.set_muted(true);

    auto rendered = t.render();
    for (std::size_t i = 0; i < rendered.size(); ++i)
        REQUIRE(rendered[i] == Approx(0.0f));
}

TEST_CASE("track: render aplica cadeia de efeitos", "[track][render][efeitos]") {
    audio_buffer buf{4, 44100.0f};
    buf[0] = 1.0f;

    track t{"synth", buf};
    t.effects().add(std::make_unique<gain_effect>(0.5f));

    auto rendered = t.render();
    REQUIRE(rendered[0] == Approx(0.5f));
}

// ── project ───────────────────────────────────────────────────────────────────
TEST_CASE("project: construção básica", "[project]") {
    project p{"Minha Musica"};
    REQUIRE(p.name()        == "Minha Musica");
    REQUIRE(p.sample_rate() == Approx(44100.0f));
    REQUIRE(p.track_count() == 0);
    REQUIRE(p.empty());
}

TEST_CASE("project: add_track e acesso", "[project]") {
    project p{"Demo"};

    track t1{"bass",  44100.0f};
    track t2{"drums", 44100.0f};
    p.add_track(std::move(t1));
    p.add_track(std::move(t2));

    REQUIRE(p.track_count() == 2);
    REQUIRE(p.get_track(0).name() == "bass");
    REQUIRE(p.get_track(1).name() == "drums");
}

TEST_CASE("project: remove_track", "[project]") {
    project p{"Demo"};
    p.add_track(track{"A", 44100.0f});
    p.add_track(track{"B", 44100.0f});
    p.add_track(track{"C", 44100.0f});

    p.remove_track(1);   // remove "B"
    REQUIRE(p.track_count() == 2);
    REQUIRE(p.get_track(0).name() == "A");
    REQUIRE(p.get_track(1).name() == "C");

    SECTION("índice inválido lança out_of_range") {
        REQUIRE_THROWS_AS(p.remove_track(99), std::out_of_range);
    }
}

TEST_CASE("project: mix_down normalizado", "[project][mixdown]") {
    // Duas tracks com samples não-nulos
    audio_buffer b1{4, 44100.0f};  b1[0] = 0.5f;
    audio_buffer b2{4, 44100.0f};  b2[0] = 0.3f;

    project p{"Mix Test"};
    p.add_track(track{"A", b1});
    p.add_track(track{"B", b2});

    auto mixed = p.mix_down();
    REQUIRE(mixed.size() == 4);
    REQUIRE(mixed.peak_level() == Approx(1.0f));  // normalizado
}

TEST_CASE("project: mix_down sem tracks lança runtime_error", "[project]") {
    project p{"Vazio"};
    REQUIRE_THROWS_AS(p.mix_down(), std::runtime_error);
}

// ── Serialização JSON ─────────────────────────────────────────────────────────
TEST_CASE("json_repository: salva e carrega projeto", "[json][serialization]") {
    // Cria projeto com duas tracks
    project orig{"Projeto Teste", 48000.0f};

    audio_buffer b1{8, 48000.0f};
    b1[0] = 0.5f;  b1[3] = -0.3f;
    track t1{"voz", b1};
    t1.set_gain(0.8f);

    audio_buffer b2{8, 48000.0f};
    b2[1] = 0.7f;
    track t2{"sintetizador", b2};
    t2.set_muted(true);

    orig.add_track(std::move(t1));
    orig.add_track(std::move(t2));

    // Salva em arquivo temporário
    std::string path = "/tmp/sintonia_test_project.json";
    json_repository repo;
    REQUIRE_NOTHROW(repo.save(orig, path));
    REQUIRE(fs::exists(path));

    // Carrega e verifica
    auto loaded = repo.load(path);
    REQUIRE(loaded != nullptr);
    REQUIRE(loaded->name()        == orig.name());
    REQUIRE(loaded->sample_rate() == Approx(orig.sample_rate()));
    REQUIRE(loaded->track_count() == orig.track_count());
    REQUIRE(loaded->get_track(0).name()    == "voz");
    REQUIRE(loaded->get_track(0).gain()    == Approx(0.8f));
    REQUIRE(loaded->get_track(0).buffer()[0] == Approx(0.5f));
    REQUIRE(loaded->get_track(1).name()    == "sintetizador");
    REQUIRE(loaded->get_track(1).muted()   == true);

    // Limpa arquivo temporário
    fs::remove(path);
}

TEST_CASE("json_repository: arquivo inexistente lança runtime_error", "[json]") {
    json_repository repo;
    REQUIRE_THROWS_AS(repo.load("/tmp/nao_existe_sintonia.json"), std::runtime_error);
}
