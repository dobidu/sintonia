# Gabarito — Exercício 1: AudioBuffer gerado por LLM

## Problemas identificados

### Problema 1 — `delete` em vez de `delete[]` (linha A) 🔴 Crítico
```cpp
delete data;   // ❌ UB: aloca com new[], libera com delete
```
**Por que é grave:** comportamento indefinido (UB). Na prática: heap corruption,
crash intermitente, falsa segurança. O ASan reporta imediatamente.

**Correção:** `delete[] data;`

---

### Problema 2 — Regra dos três ausente (falta construtor de cópia e operator=)

O compilador gera automaticamente um construtor de cópia **raso** (shallow copy):
`b2 = b1` copia o ponteiro, não os dados. Resultado: `b1` e `b2` apontam para
o mesmo array. Quando `b2` é destruído, chama `delete[]` no array de `b1`.
Quando `b1` é destruído: **double-free** → crash ou UB.

**Correção:**
```cpp
// Construtor de cópia (deep copy):
AudioBuffer(const AudioBuffer& other)
    : size_{other.size_}, data_{new float[other.size_]}
{ std::copy(other.data_, other.data_ + other.size_, data_); }

// Operador de atribuição (idioma copy-and-swap):
AudioBuffer& operator=(AudioBuffer other) {
    std::swap(size_, other.size_);
    std::swap(data_, other.data_);
    return *this;
}
```

---

### Problema 3 — Sem construtores de movimento (C++11) 🟡 Médio

Sem o construtor de movimento, `push_back(std::move(buf))` em um vetor vai
**copiar** em vez de mover — potencialmente custoso para buffers grandes.
E sem `noexcept`, `std::vector` nunca usa movimento ao reallocar.

---

### Problema 4 — `get()` sem validação e sem `const` (linha B) 🟡 Médio
```cpp
float get(int i) { return data[i]; }  // ❌ sem bounds check, sem const
```
- Acesso fora dos limites: UB silencioso (buffer overflow)
- Não é `const`: não pode ser chamado em objetos `const AudioBuffer`

**Correção:**
```cpp
float operator[](std::size_t i) const {
    if (i >= static_cast<std::size_t>(size_))
        throw std::out_of_range("AudioBuffer: índice fora do intervalo");
    return data_[i];
}
```

---

### Problema 5 — `copyFrom()` não verifica tamanhos (linha C) 🔴 Crítico
```cpp
void copyFrom(AudioBuffer& other) {
    for (int i = 0; i < size; i++)   // usa size de *this
        data[i] = other.data[i];     // mas lê de other sem verificar tamanho
}
```
Se `other.size < this->size`: lê memória além do array de `other` → UB.
Se `other.size > this->size`: não importa, mas a semântica é confusa.

---

### Problema 6 — `getSize()` não é `const` (linha D) 🟢 Menor
```cpp
int getSize() { return size; }  // ❌ deveria ser const
```

---

### Problema 7 — Convenções não seguidas
- PascalCase (`AudioBuffer`, `copyFrom`) em vez de snake_case
- `int size` em vez de `std::size_t size_`
- `float*` raw em vez de `std::vector<float>`

---

## Versão corrigida

A versão correta desta classe está em `include/sintonia/audio_buffer.hpp`.
Diferenças principais: usa `std::vector<float>` (regra do zero, sem raw pointer),
`operator[]` com verificação, métodos `const`, convenções snake_case.
