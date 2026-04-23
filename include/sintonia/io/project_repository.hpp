#pragma once
// project_repository.hpp — Interface de persistência (DIP — Sintonia v2.2)
#include <string>
#include <memory>

// Forward declaration (evita dependência circular)
class project;

/// @brief Abstração para persistência de projetos (Dependency Inversion Principle).
///
/// audio_engine depende desta interface, não de implementações concretas.
/// Permite injetar file_repository em produção e memory_repository em testes.
class project_repository {
public:
    virtual ~project_repository() = default;

    /// @brief Salva o projeto no destino especificado.
    /// @throws sintonia_error em caso de falha.
    virtual void save(const project& proj, const std::string& path) = 0;

    /// @brief Carrega um projeto do caminho especificado.
    /// @throws sintonia_error em caso de falha.
    virtual std::unique_ptr<project> load(const std::string& path) = 0;
};
