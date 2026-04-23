// transport.cpp — Observer: controle de transporte
#include "sintonia/patterns/transport.hpp"

void transport::play() {
    state_ = state::playing;
    notify_play();
}

void transport::stop() {
    state_ = state::stopped;
    notify_stop();
}

void transport::record() {
    state_ = state::recording;
    notify_record();
}

void transport::seek(double position_seconds) {
    position_ = position_seconds;
    notify_seek(position_seconds);
}
