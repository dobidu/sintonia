#pragma once
// core/buffer.hpp — Template buffer<T> — Sintonia v2.0 — C++17
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <type_traits>

template <typename T>
class buffer {
    static_assert(std::is_arithmetic<T>::value,
                  "buffer<T>: T deve ser um tipo aritmético (int, float, double...)");
public:
    using value_type = T;

    buffer() noexcept = default;

    explicit buffer(std::size_t n, float sr = 44100.0f, T init = T{})
        : data_(n, init), sample_rate_{sr}
    {
        if (sr <= 0.0f) throw std::invalid_argument("sample_rate deve ser positivo");
    }

    buffer(const buffer&)            = default;
    buffer(buffer&&)                 = default;
    buffer& operator=(const buffer&) = default;
    buffer& operator=(buffer&&)      = default;
    ~buffer()                        = default;

    T& operator[](std::size_t i) {
        if (i >= data_.size()) throw std::out_of_range("buffer: indice fora do intervalo");
        return data_[i];
    }
    const T& operator[](std::size_t i) const {
        if (i >= data_.size()) throw std::out_of_range("buffer: indice fora do intervalo");
        return data_[i];
    }
    T&       at_unsafe(std::size_t i)       noexcept { return data_[i]; }
    const T& at_unsafe(std::size_t i) const noexcept { return data_[i]; }

    std::size_t size()        const noexcept { return data_.size(); }
    float       sample_rate() const noexcept { return sample_rate_; }
    bool        empty()       const noexcept { return data_.empty(); }

    auto begin()        noexcept { return data_.begin(); }
    auto end()          noexcept { return data_.end(); }
    auto begin()  const noexcept { return data_.cbegin(); }
    auto end()    const noexcept { return data_.cend(); }

    void clear() noexcept { std::fill(data_.begin(), data_.end(), T{}); }

    template <typename Func>
    void apply(Func f) {
        std::transform(data_.begin(), data_.end(), data_.begin(), f);
    }

    template <typename Func>
    buffer<T> transformed(Func f) const {
        buffer<T> r{data_.size(), sample_rate_};
        std::transform(data_.begin(), data_.end(), r.data_.begin(), f);
        return r;
    }

    template <typename U>
    buffer<U> convert_to(float scale = 1.0f) const {
        static_assert(std::is_arithmetic<U>::value, "U deve ser tipo aritmético");
        buffer<U> r{data_.size(), sample_rate_};
        for (std::size_t i = 0; i < data_.size(); ++i)
            r.at_unsafe(i) = static_cast<U>(static_cast<float>(data_[i]) * scale);
        return r;
    }

    double rms() const noexcept {
        if (data_.empty()) return 0.0;
        double sq = 0.0;
        for (const auto& s : data_) sq += static_cast<double>(s) * static_cast<double>(s);
        return std::sqrt(sq / static_cast<double>(data_.size()));
    }

    T peak() const noexcept {
        if (data_.empty()) return T{};
        double best = 0.0;
        T result{};
        for (const auto& s : data_) {
            double a = std::abs(static_cast<double>(s));
            if (a > best) { best = a; result = s; }
        }
        return static_cast<T>(std::abs(static_cast<double>(result)));
    }

    buffer<T>& operator+=(const buffer<T>& rhs) {
        if (data_.size() != rhs.data_.size())
            throw std::invalid_argument("buffer+=: tamanhos incompativeis");
        for (std::size_t i = 0; i < data_.size(); ++i)
            data_[i] = static_cast<T>(data_[i] + rhs.data_[i]);
        return *this;
    }
    buffer<T>& operator*=(double f) noexcept {
        for (auto& s : data_) s = static_cast<T>(static_cast<double>(s) * f);
        return *this;
    }
    bool operator==(const buffer<T>& rhs) const noexcept {
        return sample_rate_ == rhs.sample_rate_ && data_ == rhs.data_;
    }
    bool operator!=(const buffer<T>& rhs) const noexcept { return !(*this == rhs); }

private:
    std::vector<T> data_;
    float          sample_rate_ = 44100.0f;
    template <typename U> friend class buffer;
};

template <typename T>
buffer<T> operator+(buffer<T> lhs, const buffer<T>& rhs) { lhs += rhs; return lhs; }
template <typename T>
buffer<T> operator*(buffer<T> lhs, double f) { lhs *= f; return lhs; }
template <typename T>
buffer<T> operator*(double f, buffer<T> rhs) { rhs *= f; return rhs; }
