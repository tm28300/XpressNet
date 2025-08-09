/*
  XNetSerialESP.h - ESP8266/ESP32 implementation for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.

  ESP-specific implementation using SoftwareSerial with parity support
*/

#ifndef XNetSerialESP_h
#define XNetSerialESP_h

#include "XNetSerial.h"

#if defined(ESP8266) || defined(ESP32)

#include <SoftwareSerial.h>

/**
 * @brief ESP-specific implementation of XpressNet serial communication
 *
 * This class implements XpressNet serial communication for ESP8266 and ESP32
 * using SoftwareSerial with parity support for 9-bit communication.
 */
class XNetSerialESP : public XNetSerial {
public:
    /**
     * @brief Constructor
     */
    XNetSerialESP();

    /**
     * @brief Destructor
     */
    virtual ~XNetSerialESP();

    /**
     * @brief Initialize the ESP SoftwareSerial for XpressNet communication
     * @param address XpressNet address (1-31)
     * @param controlPin Pin for MAX485 send/receive control
     * @param serialPin Serial pin for SoftwareSerial (TX/RX)
     * @return true if initialization successful
     */
    virtual bool begin(uint8_t address, uint8_t controlPin, uint8_t serialPin = 0) override;

    /**
     * @brief Check if SoftwareSerial is available and ready
     * @return true if ready
     */
    virtual bool isReady() override;

    /**
     * @brief Receive a byte from SoftwareSerial (with parity detection)
     * @return received data (16-bit: 8 data bits + parity bit) or -1 if no data
     */
    virtual int receive() override;

    /**
     * @brief Transmit a byte to SoftwareSerial
     * @param data byte to transmit
     */
    virtual void transmit(uint8_t data) override;

    /**
     * @brief Set transmission mode (enable TX)
     * @param enable true to enable transmission, false for reception
     */
    virtual void setTransmitMode(bool enable) override;

    /**
     * @brief Wait for transmission to complete
     */
    virtual void waitTransmitComplete() override;

    /**
     * @brief Enable/disable interrupts (not used on ESP with SoftwareSerial)
     * @param enable ignored on ESP
     */
    virtual void enableInterrupts(bool enable) override;

    /**
     * @brief Check if there are transmission errors
     * @return true if errors detected
     */
    virtual bool hasErrors() override;

    /**
     * @brief Clear any transmission errors
     */
    virtual void clearErrors() override;

private:
    SoftwareSerial* _softSerial;  ///< SoftwareSerial instance
    bool _hasError;               ///< Error flag

    /**
     * @brief Configure SoftwareSerial for XpressNet communication
     */
    void configureSoftwareSerial();
};

#endif // ESP8266 || ESP32

#endif // XNetSerialESP_h
