/*
  XNetSerial.cpp - Base class implementation for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.
*/

#include "XNetSerial.h"

void XNetSerial::initializeBase(uint8_t address, uint8_t controlPin, uint8_t serialPin) {
    _address = address;
    _controlPin = controlPin;
    _serialPin = serialPin;
    _initialized = false;

    // Configure control pin for MAX485
    pinMode(_controlPin, OUTPUT);
    digitalWrite(_controlPin, LOW);  // Set to receive mode initially
}

uint8_t XNetSerial::calculateParity(uint8_t data) {
    bool parity = false;
    uint8_t temp = data & 0x7F;  // Mask out bit 7

    // Count set bits
    while (temp) {
        parity = !parity;
        temp &= (temp - 1);  // Clear lowest set bit
    }

    // Set parity bit if odd number of bits
    if (parity) {
        data |= 0x80;
    }

    return data;
}
