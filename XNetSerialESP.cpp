/*
  XNetSerialESP.cpp - ESP8266/ESP32 implementation for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.
*/

#include "XNetSerialESP.h"

#if defined(ESP8266) || defined(ESP32)

XNetSerialESP::XNetSerialESP() : XNetSerial() {
    _softSerial = nullptr;
    _hasError = false;
}

XNetSerialESP::~XNetSerialESP() {
    if (_softSerial) {
        delete _softSerial;
        _softSerial = nullptr;
    }
}

bool XNetSerialESP::begin(uint8_t address, uint8_t controlPin, uint8_t serialPin) {
    initializeBase(address, controlPin, serialPin);

    // Create SoftwareSerial instance
    _softSerial = new SoftwareSerial();

    if (!_softSerial) {
        return false;
    }

    configureSoftwareSerial();

    _initialized = true;
    return true;
}

bool XNetSerialESP::isReady() {
    return _initialized && _softSerial && *_softSerial;
}

int XNetSerialESP::receive() {
    if (!isReady()) {
        return -1;
    }

    if (!_softSerial->available()) {
        return -1;  // No data available
    }

    // Read data byte
    uint16_t data = _softSerial->read();

    // Check for parity bit (MARK parity indicates call byte)
    if (_softSerial->readParity()) {
        data |= 0x100;  // Set 9th bit for call byte
    }

    return data;
}

void XNetSerialESP::transmit(uint8_t data) {
    if (!isReady()) {
        return;
    }

    _softSerial->write(data);
}

void XNetSerialESP::setTransmitMode(bool enable) {
    digitalWrite(_controlPin, enable ? HIGH : LOW);

    if (isReady()) {
        _softSerial->enableTx(enable);
    }
}

void XNetSerialESP::waitTransmitComplete() {
    if (!isReady()) {
        return;
    }

    // On ESP, we use a small delay to ensure transmission completion
    // since SoftwareSerial doesn't provide a direct way to check completion
    delayMicroseconds(10);
}

void XNetSerialESP::enableInterrupts(bool enable) {
    // SoftwareSerial on ESP doesn't use interrupts for TX in high-speed mode
    // This is handled internally by the SoftwareSerial library
    if (isReady()) {
        _softSerial->enableIntTx(!enable);  // Disable TX interrupts for high-speed
    }
}

bool XNetSerialESP::hasErrors() {
    return _hasError;
}

void XNetSerialESP::clearErrors() {
    _hasError = false;
}

void XNetSerialESP::configureSoftwareSerial() {
    if (!_softSerial) {
        return;
    }

    // Initialize SoftwareSerial with XpressNet parameters
    // 62500 baud, 8 data bits, 1 stop bit, SPACE parity
    bool success = _softSerial->begin(
        getBaudRate(),                  // 62500 baud
        SWSERIAL_8S1,                  // 8 data bits, 1 stop bit, SPACE parity
        _serialPin,                    // RX pin
        _serialPin,                    // TX pin (half-duplex)
        false,                         // Not inverted
        95                            // Buffer size
    );

    if (!success) {
        Serial.println("Error: Invalid SoftwareSerial pin configuration");
        _hasError = true;
        return;
    }

    // Configure for high-speed half-duplex operation
    _softSerial->enableIntTx(false);  // Turn off TX interrupts for high speed
}

#endif // ESP8266 || ESP32
