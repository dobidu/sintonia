# Gabarito — Exercício 2: EffectChain gerado por LLM

## Problemas identificados

### Problema 1 — Destrutor não-virtual na classe base (linha A) 🔴 Crítico
Mesma situação do exercício 1: `~Effect()` não é virtual.
Deletar um `Effect*` que aponta para `GainEffect` não chama `~GainEffect`.

**Correção:** `virtual ~Effect() = default;`

---

### Problema 2 — Object Slicing: `vector<Effect>` (linha C) 🔴 Crítico

`std::vector<Effect>` armazena **valores** do tipo `Effect` — não ponteiros.
Ao fazer `effects.push_back(e)` onde `e` é um `GainEffect`, ocorre **slicing**:
apenas a parte `Effect` é copiada. O `GainEffect` (com o `factor`) é perdido.

Resultado: `apply()` é chamada como `Effect::apply()` — que é virtual pura →
**comportamento indefinido** ou **terminate()** em runtime.

**Correção:** `std::vector<std::unique_ptr<Effect>>`

---

### Problema 3 — `add(Effect e)` por valor (linha D) 🔴 Crítico (slicing)

Aceitar `Effect` por valor é a causa imediata do slicing.
Mesmo com `vector<unique_ptr<Effect>>`, o parâmetro deveria ser:
```cpp
void add(std::unique_ptr<Effect> e) { effects_.push_back(std::move(e)); }
```

---

### Problema 4 — `add_gain()` cria temporário e passa por valor (linha F) 🔴

```cpp
void add_gain(float f) { add(GainEffect{f}); }
```
`GainEffect{f}` é um `GainEffect`, mas `add()` aceita `Effect` — slicing novamente.
Toda a informação de `factor` é perdida antes de chegar ao vetor.

---

### Problema 5 — `process()` aplica só o último efeito (linha E) 🟡

Provavelmente bug no prompt ou na geração:
```cpp
effects.back().process(buf, size);   // só o último!
```
Uma cadeia de efeitos deve processar **todos**:
```cpp
for (auto& e : effects_) e->process(buf, size);
```

---

### Problema 6 — `process()` na linha B: delega para virtual `apply()` 🟢 Design

`process()` não é virtual mas chama `apply()` virtual — funciona, mas
o padrão mais claro é declarar `process()` diretamente como virtual puro.
O nome duplo (`process` + `apply`) confunde sem benefício.

---

### Problema 7 — Convenções quebradas 🟢
- PascalCase (`Effect`, `GainEffect`, `EffectChain`)
- `float*` raw em vez de `std::span<float>` ou referência a buffer
- `getEffectCount()` não é `const` (linha G)
- `name` público em vez de privado

---

## Pontuação sugerida para o exercício

| Problema encontrado | Pontos |
|---|---|
| Destrutor não-virtual | 2 |
| Object slicing no vector | 3 |
| Slicing no parâmetro de add() | 2 |
| Bug de só processar último | 1 |
| Convenções | 1 |
| Problema em process()/apply() | 1 |

Máximo: 10 pontos.
