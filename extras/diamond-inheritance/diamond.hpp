#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// diamond.hpp — Herança múltipla e problema do diamante
// Sintonia v1.4 — Cap. 16 da apostila POO UFPB 2026.1
//
// Hierarquia:
//         sound_source          ← base virtual compartilhada
//        /             \
//   oscillator       sampler    ← herdam VIRTUALMENTE de sound_source
//        \             /
//          looper               ← herda de oscillator E sampler
//
// UML:
//   sound_source ◁─── oscillator ─── looper
//   sound_source ◁─── sampler ────── looper
//   (herança virtual: sound_source aparece UMA VEZ em looper)
// ─────────────────────────────────────────────────────────────────────────────
#include <iostream>
#include <string>
#include <vector>

// ── Classe base: sound_source ─────────────────────────────────────────────────

/// @brief Fonte de som abstrata — base virtual do diamante.
///
/// Ao usar "virtual" na herança, garantimos que oscillator e sampler
/// compartilham UMA ÚNICA instância de sound_source em looper.
class sound_source {
public:
    explicit sound_source(std::string name) : name_{std::move(name)} {
        std::cout << "  [construtor] sound_source(\"" << name_ << "\")\n";
    }
    virtual ~sound_source() {
        std::cout << "  [destrutor]  ~sound_source(\"" << name_ << "\")\n";
    }

    /// @brief Gera samples de áudio — cada subclasse implementa sua síntese.
    virtual void generate(std::vector<float>& buf, float sample_rate) = 0;

    virtual std::string describe() const { return "SoundSource(" + name_ + ")"; }
    const std::string& name() const noexcept { return name_; }

protected:
    std::string name_;
};

// ── Interface Recordable ──────────────────────────────────────────────────────

/// @brief Interface pura: objetos que podem gravar áudio.
///
/// Interface pura (sem estado) — herança múltipla segura: não gera diamante.
class recordable {
public:
    virtual void start_recording() = 0;
    virtual void stop_recording()  = 0;
    virtual bool is_recording()    const noexcept = 0;
    virtual ~recordable()          = default;
};

// ── Oscillator ────────────────────────────────────────────────────────────────

/// @brief Gera ondas sintéticas (senoide, quadrada, dente-de-serra).
///
/// Herda VIRTUALMENTE de sound_source — essencial para o diamante.
class oscillator : public virtual sound_source {
public:
    enum class wave_type { sine, square, sawtooth };

    explicit oscillator(std::string name, wave_type wt = wave_type::sine)
        : sound_source{std::move(name)}, wave_type_{wt}
    {
        std::cout << "  [construtor] oscillator\n";
    }
    ~oscillator() override {
        std::cout << "  [destrutor]  ~oscillator\n";
    }

    void generate(std::vector<float>& buf, float sample_rate) override;

    std::string describe() const override {
        return "Oscillator(" + name_ + ", " + wave_name() + ")";
    }

private:
    wave_type wave_type_;
    float     phase_ = 0.0f;

    std::string wave_name() const {
        switch (wave_type_) {
            case wave_type::sine:     return "sine";
            case wave_type::square:   return "square";
            case wave_type::sawtooth: return "sawtooth";
        }
        return "unknown";
    }
};

// ── Sampler ───────────────────────────────────────────────────────────────────

/// @brief Reproduz amostras de áudio pré-gravadas.
///
/// Herda VIRTUALMENTE de sound_source — essencial para o diamante.
class sampler : public virtual sound_source {
public:
    explicit sampler(std::string name, std::vector<float> sample_data = {})
        : sound_source{std::move(name)}, sample_data_{std::move(sample_data)}
    {
        std::cout << "  [construtor] sampler\n";
    }
    ~sampler() override {
        std::cout << "  [destrutor]  ~sampler\n";
    }

    void generate(std::vector<float>& buf, float sample_rate) override;
    void load_sample(std::vector<float> data) { sample_data_ = std::move(data); }

    std::string describe() const override {
        return "Sampler(" + name_ + ", " + std::to_string(sample_data_.size()) + " samples)";
    }

private:
    std::vector<float> sample_data_;
    size_t             playhead_ = 0;
};

// ── Looper — o vértice inferior do diamante ───────────────────────────────────

/// @brief Looper: combina síntese (oscillator) e reprodução (sampler).
///
/// Herança múltipla + interface:
///   looper : public oscillator, public sampler, public recordable
///
/// Como oscillator e sampler herdam VIRTUALMENTE de sound_source,
/// looper contém UMA ÚNICA instância de sound_source.
/// Sem herança virtual: looper teria DUAS cópias de sound_source (ambíguo).
class looper : public oscillator,
               public sampler,
               public recordable {
public:
    /// @brief Construtor da classe mais derivada: DEVE inicializar a base virtual.
    ///
    /// Com herança virtual, a responsabilidade de construir sound_source
    /// pertence à classe mais derivada (looper), mesmo que ela não herde
    /// diretamente de sound_source.
    explicit looper(std::string name)
        : sound_source{std::move(name)},   // ← inicializa a base virtual
          oscillator{name_},               // usa o nome já setado
          sampler{name_}
    {
        std::cout << "  [construtor] looper\n";
    }
    ~looper() override {
        std::cout << "  [destrutor]  ~looper\n";
    }

    /// @brief Resolve ambiguidade: decide qual generate() chamar.
    void generate(std::vector<float>& buf, float sample_rate) override {
        if (is_recording_) {
            // Grava: usa o oscillator para gerar
            oscillator::generate(buf, sample_rate);
        } else {
            // Reproduz: usa o sampler
            sampler::generate(buf, sample_rate);
        }
    }

    // ── Interface Recordable ─────────────────────────────────────────────────
    void start_recording() override { is_recording_ = true; }
    void stop_recording()  override { is_recording_ = false; }
    bool is_recording()    const noexcept override { return is_recording_; }

    std::string describe() const override {
        return "Looper(" + name_ + ", recording=" +
               (is_recording_ ? "true" : "false") + ")";
    }

private:
    bool is_recording_ = false;
};

// ── Implementações inline ─────────────────────────────────────────────────────
#include <cmath>

inline void oscillator::generate(std::vector<float>& buf, float sample_rate) {
    const float TWO_PI = 6.2831853f;
    const float freq   = 440.0f;  // Lá 4 — fixo neste exemplo
    for (auto& s : buf) {
        switch (wave_type_) {
            case wave_type::sine:
                s = std::sin(phase_);
                break;
            case wave_type::square:
                s = (std::sin(phase_) >= 0.0f) ? 1.0f : -1.0f;
                break;
            case wave_type::sawtooth:
                s = (phase_ / TWO_PI) * 2.0f - 1.0f;
                break;
        }
        phase_ = std::fmod(phase_ + TWO_PI * freq / sample_rate, TWO_PI);
    }
}

inline void sampler::generate(std::vector<float>& buf, float /*sample_rate*/) {
    if (sample_data_.empty()) {
        std::fill(buf.begin(), buf.end(), 0.0f);
        return;
    }
    for (auto& s : buf) {
        s = sample_data_[playhead_ % sample_data_.size()];
        ++playhead_;
    }
}
