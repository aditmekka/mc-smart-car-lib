#include "SerialRemoteSource.h"

#include "RemoteProtocol.h"

SerialRemoteSource::SerialRemoteSource(Stream& port)
    : port_(port), hardware_(nullptr), baud_(0) {}

SerialRemoteSource::SerialRemoteSource(HardwareSerial& port, unsigned long baud)
    : port_(port), hardware_(&port), baud_(baud) {}

void SerialRemoteSource::begin() {
  if (hardware_ != nullptr) {
    hardware_->begin(baud_);
  }
}

bool SerialRemoteSource::read(Button& out) {
  while (port_.available() > 0) {
    int c = port_.read();
    if (c < 0) return false;
    if (decodeRemoteChar(static_cast<char>(c), out)) return true;
  }
  return false;
}
