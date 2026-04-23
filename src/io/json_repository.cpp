// json_repository.cpp — Serialização JSON com nlohmann/json
#include "sintonia/io/json_repository.hpp"
#include "sintonia/project.hpp"
#include "sintonia/patterns/effect_factory.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

using json = nlohmann::json;

// ── Serialização de track ─────────────────────────────────────────────────────
static json track_to_json(const track& t) {
    json j;
    j["name"]        = t.name();
    j["sample_rate"] = t.sample_rate();
    j["gain"]        = t.gain();
    j["muted"]       = t.muted();
    j["soloed"]      = t.soloed();
    // Samples do buffer
    j["samples"] = json::array();
    for (std::size_t i = 0; i < t.size(); ++i)
        j["samples"].push_back(t.buffer().at_unsafe(i));
    return j;
}

static track track_from_json(const json& j) {
    auto name        = j.at("name").get<std::string>();
    auto sample_rate = j.at("sample_rate").get<float>();
    auto& raw        = j.at("samples");

    audio_buffer buf{raw.size(), sample_rate};
    for (std::size_t i = 0; i < raw.size(); ++i)
        buf.at_unsafe(i) = raw[i].get<float>();

    track t{std::move(name), std::move(buf)};
    t.set_gain  (j.at("gain")  .get<float>());
    t.set_muted (j.at("muted") .get<bool>());
    t.set_soloed(j.at("soloed").get<bool>());
    return t;
}

// ── json_repository::save ─────────────────────────────────────────────────────
void json_repository::save(const project& proj, const std::string& path) {
    json j;
    j["sintonia_version"] = 1;
    j["name"]             = proj.name();
    j["sample_rate"]      = proj.sample_rate();
    j["tracks"]           = json::array();

    for (const auto& t : proj)
        j["tracks"].push_back(track_to_json(t));

    std::ofstream out{path};
    if (!out)
        throw std::runtime_error("json_repository: nao foi possivel salvar em: " + path);

    out << j.dump(4);   // indentação de 4 espaços para legibilidade
}

// ── json_repository::load ─────────────────────────────────────────────────────
std::unique_ptr<project> json_repository::load(const std::string& path) {
    std::ifstream in{path};
    if (!in)
        throw std::runtime_error("json_repository: arquivo nao encontrado: " + path);

    json j;
    try {
        in >> j;
    } catch (const json::parse_error& e) {
        throw std::runtime_error("json_repository: JSON invalido: " + std::string{e.what()});
    }

    if (j.at("sintonia_version").get<int>() != 1)
        throw std::runtime_error("json_repository: versao de formato nao suportada");

    auto proj = std::make_unique<project>(
        j.at("name").get<std::string>(),
        j.at("sample_rate").get<float>());

    for (const auto& t : j.at("tracks"))
        proj->add_track(track_from_json(t));

    return proj;
}
