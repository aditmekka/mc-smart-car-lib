#include "Remote.h"

Remote::Remote(RemoteSource& source) : source_(source), button_(Button::None) {}

void Remote::begin() { source_.begin(); }

bool Remote::poll() {
  bool arrived = false;
  Button event;
  while (source_.read(event)) {
    button_ = event;
    arrived = true;
  }
  return arrived;
}

Button Remote::button() const { return button_; }

bool Remote::pressed(Button b) const { return button_ == b; }

bool Remote::up() const { return pressed(Button::Up); }
bool Remote::down() const { return pressed(Button::Down); }
bool Remote::left() const { return pressed(Button::Left); }
bool Remote::right() const { return pressed(Button::Right); }
bool Remote::ok() const { return pressed(Button::Ok); }
bool Remote::stop() const { return pressed(Button::None); }
