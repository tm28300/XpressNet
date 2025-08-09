/*
  XNetSerial.h - Base class for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.

  Base class defining the interface for XpressNet serial communication
  across different microcontrollers (AVR, ESP8266, ESP32)
*/

#ifndef XNetSerial_h
#define XNetSerial_h

#include <Arduino.h>

/**
 * @brief Base class for XpressNet serial communication
 *
 * This abstract class defines the interface for serial communication
 * used by the XpressNet protocol. Different microcontrollers will
 * implement this interface according to their hardware capabilities.
 */
class XNetSerial {
public:
    /**
     * @brief Constructor
     */
    XNetSerial() {}

    /**
     * @brief Virtual destructor
     */
    virtual ~XNetSerial() {}

    /**
     * @brief Initialize the serial port for XpressNet communication
     * @param address XpressNet address (1-31)
     * @param controlPin Pin for MAX485 send/receive control
     * @param serialPin Serial pin (for ESP8266/ESP32 only)
     * @return true if initialization successful
     */
    virtual bool begin(uint8_t address, uint8_t controlPin, uint8_t serialPin = 0) = 0;

    /**
     * @brief Check if serial port is available and ready
     * @return true if ready
     */
    virtual bool isReady() = 0;

    /**
     * @brief Receive a byte from serial port (with 9th bit support)
     * @return received data (16-bit: 8 data bits + parity bit) or -1 if no data
     */
    virtual int receive() = 0;

    /**
     * @brief Transmit a byte to serial port
     * @param data byte to transmit
     */
    virtual void transmit(uint8_t data) = 0;

    /**
     * @brief Set transmission mode (enable TX)
     * @param enable true to enable transmission, false for reception
     */
    virtual void setTransmitMode(bool enable) = 0;

    /**
     * @brief Wait for transmission to complete
     */
    virtual void waitTransmitComplete() = 0;

    /**
     * @brief Enable/disable interrupts for serial reception
     * @param enable true to enable interrupts
     */
    virtual void enableInterrupts(bool enable) = 0;

    /**
     * @brief Check if there are transmission errors
     * @return true if errors detected
     */
    virtual bool hasErrors() = 0;

    /**
     * @brief Clear any transmission errors
     */
    virtual void clearErrors() = 0;

    /**
     * @brief Calculate parity bit for XpressNet call byte
     * @param data input byte
     * @return byte with parity bit set if needed
     */
    virtual uint8_t calculateParity(uint8_t data);

    /**
     * @brief Get the baud rate used for XpressNet
     * @return baud rate (should be 62500)
     */
    virtual uint32_t getBaudRate() const { return 62500; }

protected:
    uint8_t _address;        ///< XpressNet address
    uint8_t _controlPin;     ///< MAX485 control pin
    uint8_t _serialPin;      ///< Serial pin (ESP only)
    bool _initialized;       ///< Initialization status

    /**
     * @brief Initialize common parameters
     */
    void initializeBase(uint8_t address, uint8_t controlPin, uint8_t serialPin = 0);
};

#endif // XNetSerial_h
