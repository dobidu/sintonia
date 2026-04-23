// test_broken.cpp — Demonstra o bug: sem destrutor virtual
// Compile com ASan para ver o vazamento:
//   g++ -std=c++17 -fsanitize=address,undefined test_broken.cpp -o test_broken
//   ./test_broken
#include "broken_effect.hpp"
#include <iostream>

int main() {
    std::cout << "=== VERSAO COM BUG (sem destrutor virtual) ===\n\n";
    {
        // Situação típica: ponteiro base para objeto derivado
        effect* e = new gain_effect{0.5f};
        e->process();
        std::cout << "\nDeletando via ponteiro base (effect*)...\n";
        delete e;  // ← chama apenas ~effect() — ~gain_effect() NÃO é chamado!
        std::cout << "  (observe: ~gain_effect NAO apareceu acima)\n\n";
    }

    std::cout << "=== VERSAO CORRIGIDA (com destrutor virtual) ===\n\n";
    {
        effect_fixed* e = new gain_effect_fixed{0.5f};
        e->process();
        std::cout << "\nDeletando via ponteiro base (effect_fixed*)...\n";
        delete e;  // ← chama ~gain_effect_fixed() DEPOIS ~effect_fixed()
        std::cout << "  (observe: ambos os destrutores executaram)\n\n";
    }

    std::cout << "Exercicio: rode com -fsanitize=address e compare os relatorios.\n";
    return 0;
}
