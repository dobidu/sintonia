#pragma once
// effect_factory.hpp — Padrão Factory Method para criação de efeitos
#include "sintonia/effects/effect.hpp"
#include <memory>
#include <string>

/// @brief Fábrica de efeitos: cria o tipo correto a partir de string de tipo.
///
/// Aplica OCP: adicionar um novo tipo de efeito não requer modificar código
/// cliente — apenas registrar o novo tipo na fábrica.
class effect_factory {
public:
    /// @brief Cria um efeito com parâmetros padrão a partir do nome do tipo.
    /// @param type Nome do tipo: "gain", "reverb", "delay", "group".
    /// @throws std::invalid_argument se o tipo for desconhecido.
    static std::unique_ptr<effect> create(const std::string& type);

    /// @brief Cria um efeito de ganho com fator especificado.
    static std::unique_ptr<effect> make_gain(float factor);

    /// @brief Cria um efeito de reverb com room_size e wet especificados.
    static std::unique_ptr<effect> make_reverb(float room_size, float wet = 0.3f);

    /// @brief Cria um efeito de delay com parâmetros especificados.
    static std::unique_ptr<effect> make_delay(float delay_ms, float feedback = 0.4f, float mix = 0.5f);
};
