// ex02_effect_chain.cpp — CÓDIGO GERADO POR LLM — ANÁLISE CRÍTICA
// Exercício 2: Polimorfismo sem destrutor virtual, object slicing, OCP violado
//
// Tarefa: identifique os problemas antes de ver o gabarito.
// Compile: g++ -std=c++17 -Wall -Wextra -fsanitize=address ex02_effect_chain.cpp -o ex02
#include <iostream>
#include <string>
#include <vector>

// 🤖 INÍCIO DO CÓDIGO GERADO POR LLM
class Effect {
public:
    std::string name;
    Effect(std::string n) : name(n) {}
    ~Effect() { std::cout << "~Effect(" << name << ")\n"; }   // linha A

    void process(float* buf, int size) {   // linha B
        apply(buf, size);
    }
    virtual void apply(float* buf, int size) = 0;
};

class GainEffect : public Effect {
    float factor;
public:
    GainEffect(float f) : Effect("Gain"), factor(f) {}
    ~GainEffect() { std::cout << "~GainEffect\n"; }
    void apply(float* buf, int size) override {
        for (int i = 0; i < size; i++) buf[i] *= factor;
    }
};

class EffectChain {
    std::vector<Effect> effects;   // linha C
public:
    void add(Effect e) { effects.push_back(e); }   // linha D

    void process(float* buf, int size) {
        if (effects.empty()) return;
        // aplica só o último — parece bug, mas é o código gerado
        effects.back().process(buf, size);   // linha E
    }

    void add_gain(float f) { add(GainEffect{f}); }   // linha F

    int getEffectCount() { return effects.size(); }   // linha G
};
// 🤖 FIM DO CÓDIGO GERADO

int main() {
    EffectChain chain;
    chain.add_gain(0.5f);
    chain.add_gain(0.2f);

    float buf[4] = {1.0f, 0.8f, 0.6f, 0.4f};
    chain.process(buf, 4);

    for (int i = 0; i < 4; ++i)
        std::cout << buf[i] << " ";
    std::cout << "\n";
    return 0;
}
