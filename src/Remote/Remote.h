#pragma once

#include "RemoteButton.h"
#include "RemoteSource.h"

// Kid-facing remote. poll() updates the latest button; the direction helpers
// stay true until another button or stop arrives, so holding a direction works.
class Remote {
public:
  explicit Remote(RemoteSource& source);

  void begin();
  bool poll();
  Button button() const;
  bool pressed(Button b) const;

  bool up() const;
  bool down() const;
  bool left() const;
  bool right() const;
  bool ok() const;
  bool stop() const;

private:
  RemoteSource& source_;
  Button button_;
};
