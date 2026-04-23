# 🎵 Sintonia — Estação de Trabalho de Áudio em C++ Moderno

Projeto fio condutor da disciplina **DINF00078 — Programação Orientada a Objetos**
UFPB / Centro de Informática — Prof. Carlos Eduardo Coelho Freire Batista (Bidu) — 2026.1

---

## Trilha de Evolução

| Versão | Descrição | Conceitos | Aula |
|--------|-----------|-----------|------|
| **v0.1** | `sample` e `track` — encapsulamento | `class`, visibilidade, `const`-correctness | 8 |
| **v0.2** | `audio_buffer` com ciclo de vida | Construtores, destrutores, listas de inicialização | 9 |
| **v0.3** | `project` + I/O WAV (RIFF) | Composição, I/O binário | 9 |
| **v1.0** | Hierarquia `effect` polimórfica | Herança, `virtual`, `override`, destrutor virtual | 15–17 |
| **v1.1** | Cadeia de efeitos com `unique_ptr` | Smart pointers, RAII, regra dos zero/três/cinco | 10–11 |
| **v1.2** | `audio_buffer` com movimento | `std::move`, rvalues, move semantics | 12 |
| **v1.3** | Operadores `+`, `*`, `<<` | Sobrecarga de operadores idiomática | 13 |
| **v1.4** | `sound_source`/`oscillator`/`looper` | Herança múltipla, diamante, herança virtual | 16 |
| **v2.0** | `buffer<T>` genérico | Templates, polimorfismo estático, CRTP | 19 |
| **v2.1** | Erros: `optional`, `variant`, exceções | `std::optional`, `std::variant` | 21 |
| **v2.2** | Serialização JSON | `nlohmann/json`, versionamento | 24 |
| **v2.3** | Refatoração SOLID | SRP/OCP/LSP/ISP/DIP + padrões GoF | 25–26 |
| **v2.4** | Interface Qt | QObject, signals/slots | 27 |
| **v2.5** | Final integrado com CI | Integração, CI, testes end-to-end | 27 |

**Estado atual do repositório:** v2.5 (implementação completa e testada).

---

## Tabela de Conceitos → Código

| Conceito | Arquivo | Teste | Aula |
|---|---|---|---|
| Encapsulamento, const-correctness | `include/sintonia/sample.hpp` | `tests/test_sample.cpp` | 8 |
| Construtores, destrutores, RAII | `include/sintonia/audio_buffer.hpp` | `tests/test_audio_buffer.cpp` | 9 |
| I/O WAV binário (RIFF) | `extras/wav-io/wav_reader.hpp` | `extras/wav-io/test_wav.cpp` | 9 |
| Regra dos zero/três/cinco | `include/sintonia/effects/effect.hpp` | `tests/test_effect_chain.cpp` | 10 |
| Smart pointers (`unique_ptr`) | `include/sintonia/effects/effect_chain.hpp` | `tests/test_effect_chain.cpp` | 11 |
| Semântica de movimento | `src/audio_buffer.cpp` | `tests/test_audio_buffer.cpp` | 12 |
| Sobrecarga de operadores | `include/sintonia/sample.hpp` | `tests/test_sample.cpp` | 13 |
| Herança simples, virtual, override | `include/sintonia/effects/effect.hpp` | `tests/test_effects.cpp` | 15–17 |
| Herança múltipla, diamante | `extras/diamond-inheritance/` | `extras/diamond-inheritance/` | 16 |
| Polimorfismo dinâmico | `include/sintonia/effects/effect_chain.hpp` | `tests/test_effect_chain.cpp` | 18 |
| Templates de classe | `include/sintonia/core/buffer.hpp` | `tests/test_buffer_template.cpp` | 19 |
| std::optional, std::variant | `extras/wav-io/wav_reader.hpp` | — | 21 |
| Serialização JSON | `src/io/json_repository.cpp` | `tests/test_project.cpp` | 24 |
| DIP — project_repository | `include/sintonia/io/project_repository.hpp` | `tests/test_patterns.cpp` | 25 |
| Strategy, Observer | `include/sintonia/patterns/transport.hpp` | `tests/test_patterns.cpp` | 26 |
| Factory Method | `include/sintonia/patterns/effect_factory.hpp` | `tests/test_patterns.cpp` | 26 |
| Decorator, Composite | `include/sintonia/effects/effect_decorator.hpp` | `tests/test_effects.cpp` | 26 |
| Singleton | `include/sintonia/patterns/audio_config.hpp` | `tests/test_patterns.cpp` | 26 |

---

## Exemplos Didáticos de Bugs (para exercícios)

`extras/broken-designs/` — código **deliberadamente incorreto**:

- `v1.0-no-virtual-dtor/` — sem destrutor virtual: veja o vazamento com ASan
- `v2.3-before-solid/` — `audio_manager` monolítico violando SRP/OCP/DIP

---

## Começar Rápido

```bash
git clone https://github.com/dobidu/sintonia.git && cd sintonia
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

Veja [docs/setup/README.md](docs/setup/README.md) para Ubuntu, macOS e WSL.

---

MIT License — UFPB/CI/DI 2026
