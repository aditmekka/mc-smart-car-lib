#pragma once

#include "RemoteButton.h"

// A transport that turns whatever the remote sends into Button events.
// Implement this to add a new remote type; kid sketches never change.
class RemoteSource {
public:
  virtual ~RemoteSource() {}
  virtual void begin() = 0;
  // Returns true and sets out when an event is waiting.
  // out may be Button::None, which is the explicit stop event.
  virtual bool read(Button& out) = 0;
};
