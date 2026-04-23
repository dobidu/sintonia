# Narrativa de Evolução do Sintonia

Cada versão introduz conceitos novos sobre a base da anterior.
Este documento é usado pelo site para os diffs visuais e pela página da trilha Sintonia.

---

## v0.1 — Sample e Track: primeiras classes

**Conceitos:** encapsulamento, `const`-correctness, `this`, membros estáticos.

O ponto de partida: duas classes simples que ensinam o básico do C++ OO.

```cpp
// O que existia antes (C procedural):
struct student { int id; char name[50]; float grade; };
void print_student(struct student* s) { /* ... */ }

// v0.1: encapsulamento em ação
class sample {
    float amplitude_;      // privado: protegido de valores inválidos
    float sample_rate_;
public:
    explicit sample(float a, float sr = 44100.0f);
    float amplitude()   const noexcept;  // getter const
    void  set_amplitude(float a);        // setter com validação
};
```

**Decisão de design:** `amplitude_` é privado porque nenhum código externo deve
atribuir um valor fora de `[-1.0, 1.0]`. O setter valida e lança exceção.

**Arquivos:** `include/sintonia/sample.hpp`, `src/sample.cpp`

---

## v0.2 — AudioBuffer: ciclo de vida explícito

**Conceitos:** construtores, destrutores, listas de inicialização, RAII básico.

Adiciona `audio_buffer`: um buffer de N samples com taxa de amostragem.

```cpp
// Antes (v0.1): apenas sample individual
sample s{0.5f};

// v0.2: buffer completo com ciclo de vida
audio_buffer buf{44100, 44100.0f};  // construtor parametrizado
audio_buffer copy = buf;             // construtor de cópia (regra do zero)
audio_buffer moved = std::move(buf); // construtor de movimento (v1.2 aprofunda)
// Destrutor: vector libera memória automaticamente → RAII
```

**Regra do zero em ação:** `audio_buffer` usa `std::vector<float>` internamente.
O compilador gera construtor de cópia, atribuição, movimento e destrutor corretos
— sem nenhuma linha de código manual.

**Arquivos:** `include/sintonia/audio_buffer.hpp`, `src/audio_buffer.cpp`

---

## v0.3 — Project e WAV I/O: composição e I/O binário

**Conceitos:** composição (has-a), I/O binário com `std::ifstream`, `std::optional`.

`project` é composto de `track`s; `track` possui um `audio_buffer`.
`wav_reader` lê arquivos `.wav` RIFF sem dependências externas.

```cpp
// Composição (has-a, não herança):
class project {
    std::vector<track> tracks_;   // project HAS-A collection of tracks
};
class track {
    audio_buffer buffer_;          // track HAS-A audio_buffer
};

// I/O WAV com optional:
auto samples = wav_reader::load("input.wav");  // retorna nullopt se falhar
if (samples) process(*samples);                 // sem exceção em caso esperado
```

**Arquivos:** `include/sintonia/project.hpp`, `extras/wav-io/wav_reader.hpp`

---

## v1.0 — Hierarquia de Efeitos: herança e polimorfismo

**Conceitos:** herança simples, `virtual`, `override`, destrutor virtual obrigatório.

**⚠️ Versão com bug didático:** `extras/broken-designs/v1.0-no-virtual-dtor/`
mostra a mesma hierarquia **sem** destrutor virtual — o destrutor de `gain_effect`
não é chamado ao deletar via `effect*`. Use com ASan para observar o vazamento.

```cpp
// Antes (v0.3): sem hierarquia de efeitos
buf *= 0.5f;  // ganho manual, sem polimorfismo

// v1.0: hierarquia polimórfica
class effect {
public:
    virtual void process(audio_buffer& buf) = 0;
    virtual ~effect() = default;  // ← OBRIGATÓRIO
};
class gain_effect : public effect {
    void process(audio_buffer& buf) override { buf *= factor_; }
};

// Código cliente: não sabe qual efeito está aplicando
void apply(effect& e, audio_buffer& buf) { e.process(buf); }
```

**Arquivos:** `include/sintonia/effects/effect.hpp` e derivados

---

## v1.1 — Smart Pointers: propriedade e RAII

**Conceitos:** `unique_ptr`, `shared_ptr`, `weak_ptr`, regra dos zero/três/cinco.

`effect_chain` usa `vector<unique_ptr<effect>>` — propriedade exclusiva,
sem vazamentos, sem `delete` manual.

```cpp
// Antes (v1.0): ponteiros nus (perigoso)
effect* chain[10];  // quem deleta? quando?

// v1.1: propriedade explícita
class effect_chain {
    std::vector<std::unique_ptr<effect>> effects_;
public:
    void add(std::unique_ptr<effect> e) { effects_.push_back(std::move(e)); }
};

effect_chain chain;
chain.add(std::make_unique<gain_effect>(0.5f));
// Destrutor de effect_chain: unique_ptr destrói cada efeito automaticamente
```

**Arquivos:** `include/sintonia/effects/effect_chain.hpp`

---

## v1.2 — Semântica de Movimento: eficiência sem sacrificar segurança

**Conceitos:** rvalues, `std::move`, construtor e atribuição de movimento.

`audio_buffer` ganha movimento explícito; `track::render()` retorna por valor
aproveitando NRVO ou movimento.

```cpp
// Antes (v1.1): retorno copiava o buffer inteiro
audio_buffer render() const { return buffer_; }  // cópia de N floats

// v1.2: retorno por valor + NRVO (ou movimento) = zero cópia
audio_buffer render() const {
    audio_buffer out{buffer_};       // cópia necessária (buffer original preservado)
    effects_.process(out);
    out *= gain_;
    return out;                      // NRVO: sem cópia extra no return
}

// Na chamada:
auto result = track.render();        // nenhuma cópia de buffer na pilha de retorno
```

**Arquivos:** `include/sintonia/audio_buffer.hpp` (construtores de movimento)

---

## v1.3 — Sobrecarga de Operadores: interface idiomática

**Conceitos:** operadores `+`, `*`, `+=`, `*=`, `<<`; funções membro vs. livres.

```cpp
// Antes (v1.2): API verbosa
sample result;
result.set_amplitude(s1.amplitude() + s2.amplitude());

// v1.3: API idiomática
sample result = s1 + s2;        // operator+: livre (simétrico)
result *= 0.5f;                  // operator*=: membro (modifica this)
std::cout << result;             // operator<<: livre (stream)

// Mix de dois buffers:
audio_buffer mixed = mix(left, right);  // função livre usando operadores
```

**Arquivos:** `include/sintonia/sample.hpp`, `include/sintonia/audio_buffer.hpp`

---

## v1.4 — Herança Múltipla e Diamante

**Conceitos:** herança múltipla, problema do diamante, herança virtual.

`looper` herda de `oscillator` E `sampler`, que herdam virtualmente de `sound_source`.

```
sound_source
  /      \         ← SEM virtual: TWO copies of sound_source in looper
oscillator  sampler    → COM virtual: ONE shared copy
  \      /
   looper
```

```cpp
// Herança virtual: garante UMA cópia de sound_source
class oscillator : public virtual sound_source { ... };
class sampler    : public virtual sound_source { ... };
class looper     : public oscillator, public sampler { ... };
//                          ↑ looper inicializa sound_source diretamente
```

**Arquivos:** `extras/diamond-inheritance/diamond.hpp`

---

## v2.0 — Templates: polimorfismo estático

**Conceitos:** template de classe, `static_assert`, CRTP, polimorfismo estático vs. dinâmico.

`buffer<T>` substitui `audio_buffer` para permitir múltiplos formatos de sample.

```cpp
// Antes: apenas float
audio_buffer buf{1024, 44100.0f};

// v2.0: parametrizado por tipo
buffer<float>   fp32{1024, 44100.0f};   // processamento
buffer<int16_t> pcm{1024, 44100.0f};    // PCM para WAV
buffer<double>  fp64{1024, 44100.0f};   // alta precisão

// Conversão:
auto pcm_out = fp32.convert_to<int16_t>(32767.0f);

// CRTP: polimorfismo sem vtable
template <typename Derived>
class static_effect {
    void process(buffer<float>& b) {
        static_cast<Derived*>(this)->process_impl(b);  // zero overhead
    }
};
```

**Arquivos:** `include/sintonia/core/buffer.hpp`, `examples/v20_templates/`

---

## v2.1 — Tratamento de Erros Moderno

**Conceitos:** exceções, `std::optional`, `std::variant`, hierarquia de `std::exception`.

```cpp
// Antes: exceção genérica
throw std::runtime_error("arquivo nao encontrado");

// v2.1: hierarquia semântica
class sintonia_error : public std::runtime_error { ... };
class file_error   : public sintonia_error { ... };
class format_error : public sintonia_error { ... };

// optional: para falhas esperadas (não excepcionais)
auto result = wav_reader::load("input.wav");  // retorna nullopt, não lança
if (result) process(*result);

// variant: resultado OU erro, sem exceção
using load_result = std::variant<audio_buffer, std::string>;
```

**Arquivos:** `extras/wav-io/wav_reader.hpp` (optional), hierarquia no e-book Cap. 21

---

## v2.2 — Serialização JSON

**Conceitos:** serialização, invariantes, versionamento de formato.

```cpp
// Salvar projeto como JSON legível por humanos:
json_repository repo;
repo.save(project, "meu_projeto.json");

// Carregar:
auto loaded = repo.load("meu_projeto.json");

// Formato JSON gerado:
// { "sintonia_version": 1, "name": "Demo", "sample_rate": 44100,
//   "tracks": [ { "name": "bass", "gain": 0.8, "samples": [...] } ] }
```

**DIP em ação:** `audio_engine` depende de `project_repository` (abstração),
não de `json_repository` (concreta). Testes usam `memory_repository`.

**Arquivos:** `include/sintonia/io/`, `src/io/json_repository.cpp`

---

## v2.3 — SOLID e Padrões de Projeto

**Conceitos:** SRP, OCP, LSP, ISP, DIP; Strategy, Observer, Factory, Decorator, Composite.

**⚠️ Versão com bug didático:** `extras/broken-designs/v2.3-before-solid/`
mostra `audio_manager` violando todos os cinco princípios SOLID.

```cpp
// Antes (violando OCP): switch para adicionar efeito
if (type == "gain") applyGain();
else if (type == "reverb") applyReverb();
// Nova linha obrigatória para cada novo efeito ← viola OCP

// v2.3: hierarquia aberta para extensão
class effect { virtual void process(audio_buffer&) = 0; };
// Para adicionar novo efeito: cria classe, não modifica código existente

// Observer: transport notifica UI sem acoplar
transport.play();  // → notifica todos os observers registrados

// Decorator: adiciona metering sem modificar gain_effect
auto metered = make_unique<metering_decorator>(make_unique<gain_effect>(0.5f));
```

**Arquivos:** toda a camada de padrões em `include/sintonia/patterns/` e `effects/`

---

## v2.4 — Interface Qt (stub)

**Conceitos:** QObject, signals/slots, separação domínio/apresentação.

> ⚠️ Esta versão requer Qt6. Instale conforme `docs/setup/README.md`.
> O domínio (audio_engine) não tem dependência do Qt — testável sem QApplication.

```cpp
class mixer_window : public QMainWindow {
    Q_OBJECT
signals:
    void play_requested();
private slots:
    void on_play_clicked() { emit play_requested(); }
};

// Conectar UI ao domínio (sem acoplamento direto):
connect(&window, &mixer_window::play_requested,
        &engine, &audio_engine::play);
```

---

## v2.5 — Final Integrado (estado atual do repositório)

**Estado:** tudo implementado, 72 testes passando, CI em Ubuntu e macOS.

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure  # 72/72 ✅
```
