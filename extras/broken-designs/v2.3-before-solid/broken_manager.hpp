#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// broken_manager.hpp — VERSÃO DELIBERADAMENTE INCORRETA para exercício
// Sintonia v2.3-before — Cap. 25 da apostila POO UFPB 2026.1
//
// ⚠️  ESTE CÓDIGO VIOLA MÚLTIPLOS PRINCÍPIOS SOLID INTENCIONALMENTE.
//
// Exercício: identifique e corrija as violações.
// Gabarito: veja broken_manager_exercise.md nesta pasta.
// ─────────────────────────────────────────────────────────────────────────────
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// ❌ VIOLAÇÃO 1 — SRP (Single Responsibility Principle)
// audio_manager faz tudo: carrega arquivos, aplica efeitos, serializa e exibe.
// Tem QUATRO motivos para mudar: mudança no formato de arquivo, mudança no
// algoritmo de efeito, mudança na serialização, mudança na apresentação.
class audio_manager {
public:

    // Carregamento — responsabilidade 1
    void load_from_file(const std::string& path) {
        std::ifstream f{path};
        if (!f) {
            std::cerr << "Erro ao abrir: " << path << "\n";
            return;
        }
        float s;
        while (f >> s) samples_.push_back(s);
        std::cout << "Carregados " << samples_.size() << " samples\n";
    }

    // ❌ VIOLAÇÃO 2 — OCP (Open/Closed Principle)
    // Para adicionar um novo efeito, é preciso MODIFICAR este método.
    // Não está "fechado para modificação".
    void apply_effect(const std::string& effect_type) {
        if (effect_type == "gain") {
            for (auto& s : samples_) s *= 0.5f;
        } else if (effect_type == "invert") {
            for (auto& s : samples_) s = -s;
        } else if (effect_type == "normalize") {
            float peak = 0.0f;
            for (auto s : samples_) peak = std::max(peak, std::abs(s));
            if (peak > 0.0f)
                for (auto& s : samples_) s /= peak;
        }
        // Para adicionar "distortion": precisa modificar aqui ← viola OCP
    }

    // Serialização — responsabilidade 2
    void save_to_file(const std::string& path) {
        std::ofstream f{path};
        f << "SINTONIA_V1\n";
        f << samples_.size() << "\n";
        for (auto s : samples_) f << s << "\n";
    }

    // ❌ VIOLAÇÃO 3 — LSP (Liskov Substitution Principle)
    // NormalizedManager sobrescreve load_from_file mas muda a semântica:
    // o chamador espera que load carregue o arquivo, mas aqui também normaliza.
    // Comportamento adicional inesperado quebra o contrato da classe base.

    // ❌ VIOLAÇÃO 4 — ISP (Interface Segregation Principle)
    // Clientes que só precisam aplicar efeitos são forçados a depender de
    // load_from_file e save_to_file que não usam.

    // ❌ VIOLAÇÃO 5 — DIP (Dependency Inversion Principle)
    // audio_manager depende diretamente de std::fstream (módulo de baixo nível),
    // não de uma abstração. Impossível testar sem arquivo físico no disco.
    // A refatoração correta: injetar uma interface repository.

    // Exibição — responsabilidade 3
    void print_stats() const {
        if (samples_.empty()) { std::cout << "Buffer vazio\n"; return; }
        float sum = 0.0f, peak = 0.0f;
        for (auto s : samples_) {
            sum  += s * s;
            peak  = std::max(peak, std::abs(s));
        }
        std::cout << "Samples: "  << samples_.size()
                  << "  Peak: "   << peak
                  << "  RMS: "    << std::sqrt(sum / samples_.size()) << "\n";
    }

    // Acesso
    const std::vector<float>& samples() const { return samples_; }

private:
    std::vector<float> samples_;
};

// ❌ VIOLAÇÃO LSP: subclasse muda a semântica de load_from_file
class normalized_manager : public audio_manager {
public:
    // Sobrescreve: além de carregar, normaliza — caller não espera isso
    void load_from_file(const std::string& path) {
        audio_manager::load_from_file(path);
        // Surpresa: normaliza automaticamente
        apply_effect("normalize");
        std::cout << "(normalizado automaticamente)\n";
    }
};
