#pragma once
// ─────────────────────────────────────────────────────────────────────────────
// transport.hpp — Padrão Observer: controle de transporte (play/stop/record)
// Sintonia v2.3
// ─────────────────────────────────────────────────────────────────────────────
#include <vector>
#include <algorithm>
#include <string>

// ── Interface do Observer ─────────────────────────────────────────────────────
/// @brief Observer do transporte — recebe notificações de play/stop/record.
class transport_observer {
public:
    virtual void on_play()   = 0;
    virtual void on_stop()   = 0;
    virtual void on_record() = 0;
    virtual void on_seek(double position_seconds) = 0;
    virtual ~transport_observer() = default;
};

// ── Subject (Observable) ──────────────────────────────────────────────────────
/// @brief Controla o estado de transporte e notifica observers.
///
/// Não possui propriedade dos observers — apenas referências (raw pointers).
/// O chamador é responsável por garantir que os observers vivam mais que o transport.
class transport {
public:
    enum class state { stopped, playing, recording };

    void add_observer(transport_observer* o) {
        if (o) observers_.push_back(o);
    }
    void remove_observer(transport_observer* o) {
        observers_.erase(
            std::remove(observers_.begin(), observers_.end(), o),
            observers_.end());
    }

    void play();
    void stop();
    void record();
    void seek(double position_seconds);

    state   current_state()    const noexcept { return state_; }
    double  position_seconds() const noexcept { return position_; }
    bool    is_playing()       const noexcept { return state_ == state::playing; }
    bool    is_recording()     const noexcept { return state_ == state::recording; }

private:
    std::vector<transport_observer*> observers_;
    state  state_    = state::stopped;
    double position_ = 0.0;

    void notify_play()   { for (auto* o : observers_) o->on_play();   }
    void notify_stop()   { for (auto* o : observers_) o->on_stop();   }
    void notify_record() { for (auto* o : observers_) o->on_record(); }
    void notify_seek(double pos) {
        for (auto* o : observers_) o->on_seek(pos);
    }
};
