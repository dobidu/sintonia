#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// broken_effect.hpp — VERSÃO DELIBERADAMENTE INCORRETA para exercício
// Sintonia v1.0-broken — Cap. 15/17 da apostila POO UFPB 2026.1
//
// ⚠️  ESTE CÓDIGO TEM UM BUG REAL E INTENCIONAL.
//     Use para o exercício: "Identifique e corrija o problema".
//
// Problema: destrutor da classe base NÃO é virtual.
// Consequência: deletar um objeto derivado via ponteiro base chama
//               apenas ~effect() — o destrutor de gain_effect NÃO executa.
// Resultado: vazamento do recurso gerenciado por gain_effect.
//
// Como verificar o bug:
//   g++ -std=c++17 -fsanitize=address test_broken.cpp -o test_broken
//   ./test_broken   ← ASan reportará "heap use after free" ou memory leak
// ─────────────────────────────────────────────────────────────────────────────
#include <cstddef>
#include <iostream>
#include <string>

// ── Classe base SEM destrutor virtual (BUG) ───────────────────────────────────
class effect {
public:
    explicit effect(std::string name) : name_{std::move(name)} {
        std::cout << "[+] effect(\"" << name_ << "\")\n";
    }

    // ❌ BUG: destrutor NÃO é virtual
    // Trocar por:  virtual ~effect() { ... }  para corrigir
    ~effect() {
        std::cout << "[-] ~effect(\"" << name_ << "\") — destrutor da BASE\n";
    }

    virtual void process() = 0;
    const std::string& name() const { return name_; }

protected:
    std::string name_;
};

// ── Classe derivada com recurso gerenciado ────────────────────────────────────
class gain_effect : public effect {
public:
    explicit gain_effect(float factor)
        : effect{"Gain"}, factor_{factor}
    {
        // Simula aquisição de recurso (filtro de áudio, buffer de convolução etc.)
        resource_ = new float[1024];
        std::cout << "[+] gain_effect — recurso alocado (" << 1024 * 4 << " bytes)\n";
    }

    // ❌ Este destrutor NÃO será chamado ao deletar via effect*
    ~gain_effect() {
        delete[] resource_;
        std::cout << "[-] ~gain_effect — recurso LIBERADO\n";
    }

    void process() override {
        for (std::size_t i = 0; i < 1024; ++i)
            resource_[i] *= factor_;
    }

private:
    float* resource_;  // raw pointer para fins didáticos
    float  factor_;
};

// ── Versão corrigida (para comparação) ───────────────────────────────────────
class effect_fixed {
public:
    explicit effect_fixed(std::string name) : name_{std::move(name)} {}

    // ✅ CORRETO: destrutor virtual garante que o destrutor derivado é chamado
    virtual ~effect_fixed() {
        std::cout << "[-] ~effect_fixed(\"" << name_ << "\")\n";
    }

    virtual void process() = 0;
    const std::string& name() const { return name_; }

protected:
    std::string name_;
};

class gain_effect_fixed : public effect_fixed {
public:
    explicit gain_effect_fixed(float factor)
        : effect_fixed{"Gain_fixed"}, factor_{factor}
    {
        resource_ = new float[1024];
        std::cout << "[+] gain_effect_fixed — recurso alocado\n";
    }
    ~gain_effect_fixed() override {
        delete[] resource_;
        std::cout << "[-] ~gain_effect_fixed — recurso LIBERADO\n";
    }
    void process() override {
        for (std::size_t i = 0; i < 1024; ++i)
            resource_[i] *= factor_;
    }

private:
    float* resource_;
    float  factor_;
};
