// ─────────────────────────────────────────────────────────────────────────────
// ex01_audio_buffer.cpp — CÓDIGO GERADO POR LLM — ANÁLISE CRÍTICA
// Exercício 1: Regra dos cinco, raw pointer, validação ausente
//
// Prompt original: "Escreva uma classe AudioBuffer em C++ que armazena
// samples de áudio como float*, com construtor parametrizado, destrutor
// e um método get() para acessar samples por índice."
//
// Tarefa: identifique TODOS os problemas antes de ver o gabarito.
// ─────────────────────────────────────────────────────────────────────────────
#include <cstring>
#include <iostream>

// 🤖 INÍCIO DO CÓDIGO GERADO POR LLM
class AudioBuffer {
    float* data;
    int size;
public:
    AudioBuffer(int s) : size(s) {
        data = new float[size];
    }

    ~AudioBuffer() {
        delete data;       // linha A
    }

    float get(int i) {    // linha B
        return data[i];
    }

    void copyFrom(AudioBuffer& other) {   // linha C
        for (int i = 0; i < size; i++)
            data[i] = other.data[i];
    }

    int getSize() { return size; }        // linha D
};
// 🤖 FIM DO CÓDIGO GERADO

// ─────────────────────────────────────────────────────────────────────────────
// Para compilar e observar o comportamento:
//   g++ -std=c++17 -fsanitize=address,undefined ex01_audio_buffer.cpp -o ex01
//   ./ex01
int main() {
    AudioBuffer b1{10};
    AudioBuffer b2 = b1;    // o que acontece aqui?
    b2.copyFrom(b1);

    AudioBuffer b3{5};
    b3.copyFrom(b1);        // o que acontece aqui?
    return 0;
}
