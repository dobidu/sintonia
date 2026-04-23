#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// wav_reader.hpp — Leitura de arquivos WAV (formato RIFF)
// Sintonia v0.3 — I/O binário sem dependências externas
//
// Demonstra:
//   - I/O binário com std::ifstream em modo binário
//   - std::optional para resultado que pode falhar sem exceção
//   - Composição: wav_reader HAS-A std::ifstream (RAII)
//   - Leitura de cabeçalho de protocolo binário (RIFF/WAVE)
// ─────────────────────────────────────────────────────────────────────────────
#include <cstdint>
#include <fstream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

// ── Estruturas do cabeçalho RIFF/WAVE ────────────────────────────────────────

/// @brief Cabeçalho RIFF do arquivo WAV (44 bytes para PCM não comprimido).
struct wav_header {
    // Chunk RIFF
    char     riff_id[4];      ///< "RIFF"
    uint32_t file_size;       ///< Tamanho total - 8 bytes
    char     wave_id[4];      ///< "WAVE"
    // Sub-chunk fmt
    char     fmt_id[4];       ///< "fmt "
    uint32_t fmt_size;        ///< Tamanho do fmt (16 para PCM)
    uint16_t audio_format;    ///< 1 = PCM, 3 = IEEE float
    uint16_t num_channels;    ///< 1 = mono, 2 = estéreo
    uint32_t sample_rate;     ///< Ex.: 44100, 48000
    uint32_t byte_rate;       ///< sample_rate * num_channels * bits/8
    uint16_t block_align;     ///< num_channels * bits/8
    uint16_t bits_per_sample; ///< 8, 16, 24 ou 32
    // Sub-chunk data
    char     data_id[4];      ///< "data"
    uint32_t data_size;       ///< Número de bytes de áudio
};

// ── Classe principal ──────────────────────────────────────────────────────────

/// @brief Leitor de arquivos WAV PCM (16-bit e 32-bit float).
///
/// Usa RAII: o arquivo é aberto no construtor e fechado automaticamente.
/// Usa std::optional para indicar ausência de dados sem lançar exceção
/// em casos esperados (arquivo não encontrado, formato não suportado).
class wav_reader {
public:
    // ── Construção ────────────────────────────────────────────────────────────

    /// @brief Abre e valida o arquivo WAV.
    /// @throws std::runtime_error se o arquivo não puder ser aberto.
    /// @throws std::runtime_error se o formato não for RIFF/WAVE PCM ou float.
    explicit wav_reader(const std::string& path);

    // Regra do zero: ifstream cuida do fechamento
    wav_reader(const wav_reader&)            = delete;  // sem cópia de arquivo
    wav_reader& operator=(const wav_reader&) = delete;
    wav_reader(wav_reader&&)                 = default;
    wav_reader& operator=(wav_reader&&)      = default;
    ~wav_reader()                            = default;

    // ── Metadados ─────────────────────────────────────────────────────────────
    uint32_t sample_rate()     const noexcept { return header_.sample_rate; }
    uint16_t num_channels()    const noexcept { return header_.num_channels; }
    uint16_t bits_per_sample() const noexcept { return header_.bits_per_sample; }
    uint32_t num_frames()      const noexcept {
        return header_.data_size / header_.block_align;
    }

    // ── Leitura de amostras ───────────────────────────────────────────────────

    /// @brief Lê todos os samples como floats normalizados em [-1.0, 1.0].
    /// @return vetor de floats (interleaved: L, R, L, R... para estéreo).
    /// @throws std::runtime_error se a leitura falhar.
    std::vector<float> read_samples();

    /// @brief Tenta ler samples; retorna nullopt se o formato não for suportado.
    std::optional<std::vector<float>> try_read_samples() noexcept;

    // ── Factory estática ──────────────────────────────────────────────────────

    /// @brief Tenta abrir e ler um arquivo WAV; retorna nullopt se não conseguir.
    static std::optional<std::vector<float>> load(const std::string& path) noexcept;

private:
    std::ifstream stream_;
    wav_header    header_{};

    void parse_header();
    std::vector<float> decode_pcm16();
    std::vector<float> decode_float32();
};

// ── Escritor WAV ──────────────────────────────────────────────────────────────

/// @brief Gravação de arquivos WAV PCM 16-bit.
class wav_writer {
public:
    /// @brief Salva vetor de floats como WAV PCM 16-bit.
    /// @param path   Caminho do arquivo de saída.
    /// @param samples Samples normalizados em [-1.0, 1.0].
    /// @param sample_rate Taxa de amostragem em Hz.
    /// @param channels Número de canais (1 = mono, 2 = estéreo).
    /// @throws std::runtime_error se não conseguir escrever.
    static void save(const std::string& path,
                     const std::vector<float>& samples,
                     uint32_t sample_rate = 44100,
                     uint16_t channels    = 1);
};

// ── Implementações (header-only para este exemplo didático) ───────────────────
#ifdef WAV_IO_IMPLEMENTATION

#include <algorithm>
#include <cstring>

wav_reader::wav_reader(const std::string& path)
    : stream_{path, std::ios::binary}
{
    if (!stream_)
        throw std::runtime_error("wav_reader: nao foi possivel abrir: " + path);
    parse_header();
}

void wav_reader::parse_header() {
    // Lê os 44 bytes do cabeçalho de uma vez
    stream_.read(reinterpret_cast<char*>(&header_), sizeof(header_));
    if (stream_.gcount() != sizeof(header_))
        throw std::runtime_error("wav_reader: cabecalho truncado");

    // Valida assinaturas
    if (std::strncmp(header_.riff_id,  "RIFF", 4) != 0 ||
        std::strncmp(header_.wave_id,  "WAVE", 4) != 0 ||
        std::strncmp(header_.fmt_id,   "fmt ", 4) != 0 ||
        std::strncmp(header_.data_id,  "data", 4) != 0)
        throw std::runtime_error("wav_reader: nao e um arquivo WAV PCM valido");

    // Suporta PCM (1) e IEEE float (3)
    if (header_.audio_format != 1 && header_.audio_format != 3)
        throw std::runtime_error("wav_reader: formato de audio nao suportado "
                                 "(apenas PCM e IEEE float)");
}

std::vector<float> wav_reader::read_samples() {
    if (header_.bits_per_sample == 32 && header_.audio_format == 3)
        return decode_float32();
    if (header_.bits_per_sample == 16 && header_.audio_format == 1)
        return decode_pcm16();
    throw std::runtime_error("wav_reader: bits_per_sample nao suportado: "
                             + std::to_string(header_.bits_per_sample));
}

std::vector<float> wav_reader::decode_pcm16() {
    uint32_t num_samples = header_.data_size / sizeof(int16_t);
    std::vector<int16_t> raw(num_samples);
    stream_.read(reinterpret_cast<char*>(raw.data()),
                 static_cast<std::streamsize>(header_.data_size));

    std::vector<float> out(num_samples);
    // Normaliza int16 → float [-1.0, 1.0]
    std::transform(raw.begin(), raw.end(), out.begin(),
        [](int16_t s) { return static_cast<float>(s) / 32768.0f; });
    return out;
}

std::vector<float> wav_reader::decode_float32() {
    uint32_t num_samples = header_.data_size / sizeof(float);
    std::vector<float> out(num_samples);
    stream_.read(reinterpret_cast<char*>(out.data()),
                 static_cast<std::streamsize>(header_.data_size));
    return out;
}

std::optional<std::vector<float>> wav_reader::try_read_samples() noexcept {
    try { return read_samples(); }
    catch (...) { return std::nullopt; }
}

std::optional<std::vector<float>> wav_reader::load(const std::string& path) noexcept {
    try {
        wav_reader r{path};
        return r.read_samples();
    } catch (...) {
        return std::nullopt;
    }
}

void wav_writer::save(const std::string& path,
                      const std::vector<float>& samples,
                      uint32_t sample_rate,
                      uint16_t channels) {
    std::ofstream out{path, std::ios::binary};
    if (!out)
        throw std::runtime_error("wav_writer: nao foi possivel criar: " + path);

    // Monta cabeçalho
    wav_header h{};
    std::memcpy(h.riff_id,  "RIFF", 4);
    std::memcpy(h.wave_id,  "WAVE", 4);
    std::memcpy(h.fmt_id,   "fmt ", 4);
    std::memcpy(h.data_id,  "data", 4);

    h.audio_format    = 1;           // PCM
    h.num_channels    = channels;
    h.sample_rate     = sample_rate;
    h.bits_per_sample = 16;
    h.block_align     = static_cast<uint16_t>(channels * 2);
    h.byte_rate       = sample_rate * h.block_align;
    h.fmt_size        = 16;

    uint32_t data_size = static_cast<uint32_t>(samples.size() * sizeof(int16_t));
    h.data_size        = data_size;
    h.file_size        = 36 + data_size;

    // Escreve cabeçalho
    out.write(reinterpret_cast<const char*>(&h), sizeof(h));

    // Converte float → int16 e escreve
    std::vector<int16_t> pcm(samples.size());
    std::transform(samples.begin(), samples.end(), pcm.begin(),
        [](float s) {
            s = std::max(-1.0f, std::min(1.0f, s));  // clamp
            return static_cast<int16_t>(s * 32767.0f);
        });
    out.write(reinterpret_cast<const char*>(pcm.data()),
              static_cast<std::streamsize>(data_size));
}

#endif // WAV_IO_IMPLEMENTATION
