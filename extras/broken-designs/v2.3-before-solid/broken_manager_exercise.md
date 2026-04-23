# Exercício: Identifique e Corrija as Violações SOLID

## Código problemático: `broken_manager.hpp`

Leia o código **sem ver o gabarito** e responda:

1. Quais princípios SOLID são violados?
2. Em qual linha/método está cada violação?
3. O que precisaria mudar para corrigir?

---

## Gabarito

### SRP — Single Responsibility Principle

**Violação:** `audio_manager` tem quatro responsabilidades distintas:
- Carregamento de arquivo (`load_from_file`)
- Processamento de áudio (`apply_effect`)
- Serialização (`save_to_file`)
- Apresentação (`print_stats`)

**Correção:** separar em quatro classes:
```cpp
class audio_loader    { virtual void load(const std::string& path) = 0; };
class audio_processor { virtual void apply(std::vector<float>&)   = 0; };
class audio_repository{ virtual void save(const std::string& path) = 0; };
class audio_reporter  { void print_stats(const std::vector<float>&); };
```

---

### OCP — Open/Closed Principle

**Violação:** o método `apply_effect(string)` usa `if/else if` — adicionar
um novo efeito exige modificar o método existente.

**Correção:** hierarquia polimórfica (já implementada no código principal):
```cpp
class effect { virtual void process(audio_buffer&) = 0; };
class gain_effect   : public effect { ... };
class invert_effect : public effect { ... };
// Adicionar novo efeito: cria nova classe, não modifica apply_effect
```

---

### LSP — Liskov Substitution Principle

**Violação:** `normalized_manager::load_from_file` tem comportamento adicional
(normalização) não documentado. Código que usa `audio_manager*` e chama
`load_from_file` não espera que os dados sejam alterados logo após o carregamento.

**Regra de Liskov:** subclasse pode restringir pré-condições ou ampliar
pós-condições, mas não pode mudar silenciosamente o contrato observável.

**Correção:** usar composição em vez de herança; ou separar a normalização
num passo explícito que o chamador decide invocar.

---

### ISP — Interface Segregation Principle

**Violação:** um cliente que só precisa aplicar efeitos (`apply_effect`) é
forçado a depender da interface completa de `audio_manager`, que inclui
`load_from_file` e `save_to_file` que ele nunca usa.

**Correção:** interfaces segregadas (já no código principal):
```cpp
class processable  { virtual void process(audio_buffer&) = 0; };
class serializable { virtual void save(const std::string&) = 0; };
```

---

### DIP — Dependency Inversion Principle

**Violação:** `audio_manager` depende diretamente de `std::ifstream` e
`std::ofstream` — módulos concretos de baixo nível. Impossível testar
sem arquivo físico em disco.

**Correção:** injetar uma abstração (já no código principal):
```cpp
class project_repository {          // abstração
    virtual void save(const project&, const std::string&) = 0;
    virtual std::unique_ptr<project> load(const std::string&) = 0;
};
class json_repository : public project_repository { ... }; // concreta
class mock_repository : public project_repository { ... }; // para testes
```

---

## Código refatorado

O código corrigido está implementado em:
- `include/sintonia/io/project_repository.hpp` (abstração — DIP)
- `src/io/json_repository.cpp` (implementação concreta)
- `include/sintonia/effects/effect.hpp` (hierarquia OCP)
- `include/sintonia/patterns/effect_factory.hpp` (Factory Method — OCP)
