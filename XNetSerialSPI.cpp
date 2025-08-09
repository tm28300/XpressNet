/*
  XNetSerialSPI.cpp - SPI implementation for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.
*/

#include "XNetSerialSPI.h"

XNetSerialSPI::XNetSerialSPI() : XNetSerial() {
    _csPin = 0;
    _communicationActive = false;
    _hasError = false;
    _lastReceived = 0;
    _dataAvailable = false;

    // Configure SPI settings for the converter
    // Based on typical ATtiny SPI slave capabilities
    _spiSettings = SPISettings(1000000, MSBFIRST, SPI_MODE0);
}

XNetSerialSPI::~XNetSerialSPI() {
    if (_communicationActive) {
        sendGoodbye();
    }
}

bool XNetSerialSPI::begin(uint8_t address, uint8_t controlPin, uint8_t serialPin) {
    initializeBase(address, controlPin, serialPin);

    _csPin = controlPin;  // Use controlPin as CS pin for SPI

    // Initialize SPI
    SPI.begin();
    configureSPI();

    // Configure CS pin
    pinMode(_csPin, OUTPUT);
    digitalWrite(_csPin, HIGH);  // CS inactive

    // Send hello message to establish communication
    if (!sendHello()) {
        return false;
    }

    // Configure converter with XpressNet address
    if (!configureConverter(address)) {
        return false;
    }

    _initialized = true;
    _communicationActive = true;

    return true;
}

bool XNetSerialSPI::isReady() {
    return _initialized && _communicationActive;
}

int XNetSerialSPI::receive() {
    if (!isReady()) {
        return -1;
    }

    uint16_t data9bit;
    if (receiveFromConverter(data9bit)) {
        return (int)data9bit;
    }

    return -1;  // No data available
}

void XNetSerialSPI::transmit(uint8_t data) {
    if (!isReady()) {
        return;
    }

    // For XpressNet, we need to send 8-bit data
    // The parity bit will be calculated by the converter
    uint16_t data9bit = (uint16_t)data;

    sendToConverter(data9bit);
}

void XNetSerialSPI::setTransmitMode(bool enable) {
    // The SPI converter handles TX/RX control automatically
    // We could send a control message to the converter if needed
    // For now, this is handled internally by the converter
}

void XNetSerialSPI::waitTransmitComplete() {
    // With SPI, transmission is synchronous, so this is not needed
    // Add a small delay to ensure converter processing
    delayMicroseconds(50);
}

void XNetSerialSPI::enableInterrupts(bool enable) {
    // SPI communication is polled, interrupts not applicable
    // The converter handles UART interrupts internally
}

bool XNetSerialSPI::hasErrors() {
    return _hasError;
}

void XNetSerialSPI::clearErrors() {
    _hasError = false;
}

bool XNetSerialSPI::configureConverter(uint8_t address) {
    // For now, address configuration is not implemented in the protocol
    // The converter could be extended to accept configuration commands
    // This is a placeholder for future enhancement
    return true;
}

bool XNetSerialSPI::sendHello() {
    uint8_t rxByte1, rxByte2;
    return spiExchange(SPI_MSG_HELLO, SPI_PROTOCOL_NO_DATA, rxByte1, rxByte2);
}

bool XNetSerialSPI::sendGoodbye() {
    if (!_communicationActive) {
        return true;
    }

    uint8_t rxByte1, rxByte2;
    bool success = spiExchange(SPI_MSG_GOODBYE, SPI_PROTOCOL_NO_DATA, rxByte1, rxByte2);
    _communicationActive = false;
    return success;
}

void XNetSerialSPI::configureSPI() {
    // SPI is already configured in constructor with _spiSettings
}

bool XNetSerialSPI::spiExchange(uint8_t txByte1, uint8_t txByte2, uint8_t& rxByte1, uint8_t& rxByte2) {
    if (!_initialized) {
        return false;
    }

    SPI.beginTransaction(_spiSettings);
    digitalWrite(_csPin, LOW);  // Select converter

    // Exchange two bytes as per protocol
    rxByte1 = SPI.transfer(txByte1);
    rxByte2 = SPI.transfer(txByte2);

    digitalWrite(_csPin, HIGH);  // Deselect converter
    SPI.endTransaction();

    return true;
}

bool XNetSerialSPI::sendToConverter(uint16_t data9bit) {
    uint8_t firstByte, secondByte;
    encode9bitToSPI(data9bit, firstByte, secondByte);

    uint8_t rxByte1, rxByte2;
    return spiExchange(firstByte, secondByte, rxByte1, rxByte2);
}

bool XNetSerialSPI::receiveFromConverter(uint16_t& data9bit) {
    uint8_t rxByte1, rxByte2;

    // Send "no data" to request data from converter
    if (!spiExchange(SPI_PROTOCOL_NO_DATA, SPI_PROTOCOL_NO_DATA, rxByte1, rxByte2)) {
        return false;
    }

    // Check for control messages
    if ((rxByte1 & 0xC0) == SPI_PROTOCOL_CONTROL) {
        switch (rxByte1) {
            case SPI_MSG_SERIAL_ERROR:
            case SPI_MSG_SERIAL_OVERFLOW:
            case SPI_MSG_CHECKSUM_ERROR:
            case SPI_MSG_UNKNOWN_MESSAGE:
                _hasError = true;
                return false;

            case SPI_MSG_WAIT:
                // No data available
                return false;

            default:
                // Unknown control message
                return false;
        }
    }

    // Check if we have no data
    if (rxByte1 == SPI_PROTOCOL_NO_DATA && rxByte2 == SPI_PROTOCOL_NO_DATA) {
        return false;
    }

    // Decode SPI bytes to 9-bit data
    return decodeSPIto9bit(rxByte1, rxByte2, data9bit);
}

void XNetSerialSPI::encode9bitToSPI(uint16_t data9bit, uint8_t& firstByte, uint8_t& secondByte) {
    // Extract bits according to protocol: aaabbbbbb -> 10000aaa and 01bbbbbb
    uint8_t high3Bits = (data9bit >> 6) & 0x07;  // Extract bits 8,7,6
    uint8_t low6Bits = data9bit & 0x3F;           // Extract bits 5,4,3,2,1,0

    // Calculate checksum (number of bits set)
    uint8_t numBitsSet = countBits(data9bit) & 0x07;

    // Create first byte: 10000aaa with checksum in bits 3,4,5
    firstByte = SPI_PROTOCOL_FIRST_BYTE | (numBitsSet << 3) | high3Bits;

    // Create second byte: 01bbbbbb
    secondByte = SPI_PROTOCOL_SECOND_BYTE | low6Bits;
}

bool XNetSerialSPI::decodeSPIto9bit(uint8_t firstByte, uint8_t secondByte, uint16_t& data9bit) {
    // Verify byte markers
    if ((firstByte & 0xC0) != SPI_PROTOCOL_FIRST_BYTE ||
        (secondByte & 0xC0) != SPI_PROTOCOL_SECOND_BYTE) {
        return false;
    }

    // Extract data bits
    uint8_t high3Bits = firstByte & 0x07;         // Extract aaa
    uint8_t low6Bits = secondByte & 0x3F;         // Extract bbbbbb

    // Reconstruct 9-bit data
    data9bit = ((uint16_t)high3Bits << 6) | low6Bits;

    // Verify checksum
    if (!verifyChecksum(firstByte, data9bit)) {
        _hasError = true;
        return false;
    }

    return true;
}

uint8_t XNetSerialSPI::countBits(uint16_t value) {
    uint8_t count = 0;
    while (value) {
        count += value & 1;
        value >>= 1;
    }
    return count;
}

bool XNetSerialSPI::verifyChecksum(uint8_t firstByte, uint16_t reconstructedData) {
    // Extract checksum from first byte (bits 3,4,5)
    uint8_t receivedChecksum = (firstByte >> 3) & 0x07;

    // Calculate expected checksum
    uint8_t expectedChecksum = countBits(reconstructedData) & 0x07;

    return (receivedChecksum == expectedChecksum);
}
