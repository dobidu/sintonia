#pragma once
// json_repository.hpp — Persistência JSON com nlohmann/json (Sintonia v2.4)
#include "sintonia/io/project_repository.hpp"

/// @brief Salva e carrega projetos em formato JSON via nlohmann/json.
class json_repository : public project_repository {
public:
    void save(const project& proj, const std::string& path) override;
    std::unique_ptr<project> load(const std::string& path)  override;
};
