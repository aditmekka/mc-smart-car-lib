#pragma once

#include <Arduino.h>

#include "RemoteSource.h"

// Reads single-character commands from any serial port: HC-05 over hardware
// Serial or SoftwareSerial, USB serial, or a WiFi module bridged over UART.
class SerialRemoteSource : public RemoteSource {
public:
  // For a port the sketch starts itself (e.g. SoftwareSerial).
  explicit SerialRemoteSource(Stream& port);

  // For a hardware serial port; begin() starts it at baud.
  SerialRemoteSource(HardwareSerial& port, unsigned long baud = 9600);

  void begin() override;
  bool read(Button& out) override;

private:
  Stream& port_;
  HardwareSerial* hardware_;
  unsigned long baud_;
};
