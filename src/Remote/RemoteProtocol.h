#pragma once

#include "RemoteButton.h"

// Default serial protocol, one character per event:
//   U D L R  directions        O  ok        B  back
//   * #      star, hash        0-9 digits   S  stop (Button::None)
// Returns true and sets out when c is a recognised command;
// returns false and leaves out untouched for anything else.
inline bool decodeRemoteChar(char c, Button& out) {
  switch (c) {
    case 'U': out = Button::Up; return true;
    case 'D': out = Button::Down; return true;
    case 'L': out = Button::Left; return true;
    case 'R': out = Button::Right; return true;
    case 'O': out = Button::Ok; return true;
    case 'B': out = Button::Back; return true;
    case '*': out = Button::Star; return true;
    case '#': out = Button::Hash; return true;
    case '0': out = Button::Digit0; return true;
    case '1': out = Button::Digit1; return true;
    case '2': out = Button::Digit2; return true;
    case '3': out = Button::Digit3; return true;
    case '4': out = Button::Digit4; return true;
    case '5': out = Button::Digit5; return true;
    case '6': out = Button::Digit6; return true;
    case '7': out = Button::Digit7; return true;
    case '8': out = Button::Digit8; return true;
    case '9': out = Button::Digit9; return true;
    case 'S': out = Button::None; return true;
    default: return false;
  }
}
