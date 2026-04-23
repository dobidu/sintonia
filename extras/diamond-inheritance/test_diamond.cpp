// test_diamond.cpp — Demonstração da herança múltipla e diamante
// Sintonia v1.4 — Cap. 16
//
// Compile e execute:
//   g++ -std=c++17 -Wall -Wextra test_diamond.cpp -o test_diamond
//   ./test_diamond
#include "diamond.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <memory>

// ── Demonstração 1: construção e destruição do diamante ───────────────────────
static void demo_construction() {
    std::cout << "=== Construção e destruição do Looper ===\n";
    {
        looper lp{"meu_looper"};
        std::cout << "\nDescrição: " << lp.describe() << "\n\n";
        // Prova que sound_source existe UMA vez:
        // lp.name() funciona sem ambiguidade
        std::cout << "Nome (via sound_source): " << lp.name() << "\n\n";
        std::cout << "--- Saindo do escopo → destruição em ordem inversa:\n";
    }
    std::cout << "\n";
}

// ── Demonstração 2: polimorfismo via ponteiro base ─────────────────────────────
static void demo_polymorphism() {
    std::cout << "=== Polimorfismo via sound_source* ===\n";

    // Todos tratados como sound_source — polimorfismo dinâmico
    std::vector<std::unique_ptr<sound_source>> sources;
    sources.push_back(std::make_unique<oscillator>("osc1", oscillator::wave_type::sine));
    sources.push_back(std::make_unique<sampler>("samp1"));
    sources.push_back(std::make_unique<looper>("loop1"));

    std::cout << "\n";
    for (const auto& s : sources)
        std::cout << "  " << s->describe() << "\n";

    // Gera samples de cada fonte
    std::vector<float> buf(64, 0.0f);
    for (const auto& s : sources) {
        s->generate(buf, 44100.0f);
        float peak = *std::max_element(buf.begin(), buf.end());
        std::cout << "  peak(" << s->name() << "): " << peak << "\n";
    }
    std::cout << "\n";
}

// ── Demonstração 3: recordable como interface ──────────────────────────────────
static void demo_recordable() {
    std::cout << "=== Interface Recordable ===\n";

    looper lp{"loop_test"};

    // Pode ser usado via ponteiro base recordable*
    recordable* rec = &lp;
    assert(!rec->is_recording());

    rec->start_recording();
    assert(rec->is_recording());
    std::cout << "  Gravando: " << lp.describe() << "\n";

    rec->stop_recording();
    assert(!rec->is_recording());
    std::cout << "  Parou:    " << lp.describe() << "\n\n";
}

// ── Demonstração 4: o bug sem herança virtual ──────────────────────────────────
static void demo_why_virtual_inheritance() {
    std::cout << "=== Por que herança virtual é necessária ===\n\n";
    std::cout << "  Sem 'virtual' na herança de oscillator e sampler:\n";
    std::cout << "  - looper teria DUAS cópias de sound_source\n";
    std::cout << "  - lp.name() seria AMBÍGUO: oscillator::sound_source::name_\n";
    std::cout << "    ou sampler::sound_source::name_ ?\n";
    std::cout << "  - O compilador recusaria: 'ambiguous conversion'\n\n";
    std::cout << "  Com 'virtual' (como está implementado):\n";
    std::cout << "  - sound_source aparece UMA vez em looper\n";
    std::cout << "  - looper (classe mais derivada) é responsável\n";
    std::cout << "    por construir a base virtual\n";
    std::cout << "  - sizeof(looper) inclui um vptr extra para a base virtual\n\n";

    std::cout << "  Tamanhos (bytes nesta plataforma):\n";
    std::cout << "  sizeof(sound_source) = " << sizeof(sound_source) << "\n";
    std::cout << "  sizeof(oscillator)   = " << sizeof(oscillator)   << "\n";
    std::cout << "  sizeof(sampler)      = " << sizeof(sampler)       << "\n";
    std::cout << "  sizeof(looper)       = " << sizeof(looper)        << "\n\n";
}

int main() {
    std::cout << "Sintonia v1.4 — Herança Múltipla e Problema do Diamante\n";
    std::cout << "DINF00078 — Programação Orientada a Objetos — UFPB 2026.1\n";
    std::cout << std::string(60, '-') << "\n\n";

    demo_construction();
    demo_polymorphism();
    demo_recordable();
    demo_why_virtual_inheritance();

    std::cout << "Todos os exemplos concluídos sem erros.\n";
    return 0;
}
