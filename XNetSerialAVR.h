/*
  XNetSerialAVR.h - AVR implementation for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.

  AVR-specific implementation for Arduino UNO, MEGA, Leonardo
  Supports hardware UART with 9-bit communication
*/

#ifndef XNetSerialAVR_h
#define XNetSerialAVR_h

#include "XNetSerial.h"

#if defined(__AVR__)

/**
 * @brief AVR-specific implementation of XpressNet serial communication
 *
 * This class implements XpressNet serial communication for AVR-based
 * Arduino boards (UNO, MEGA, Leonardo) using hardware UART with
 * 9-bit support for parity detection.
 */
class XNetSerialAVR : public XNetSerial {
public:
    /**
     * @brief Constructor
     */
    XNetSerialAVR();

    /**
     * @brief Destructor
     */
    virtual ~XNetSerialAVR();

    /**
     * @brief Initialize the AVR UART for XpressNet communication
     * @param address XpressNet address (1-31)
     * @param controlPin Pin for MAX485 send/receive control
     * @param serialPin Not used for AVR (hardware UART)
     * @return true if initialization successful
     */
    virtual bool begin(uint8_t address, uint8_t controlPin, uint8_t serialPin = 0) override;

    /**
     * @brief Check if UART is available and ready
     * @return true if ready
     */
    virtual bool isReady() override;

    /**
     * @brief Receive a byte from UART (with 9th bit support)
     * @return received data (16-bit: 8 data bits + parity bit) or -1 if no data
     */
    virtual int receive() override;

    /**
     * @brief Transmit a byte to UART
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
     * @brief Enable/disable interrupts for UART reception
     * @param enable true to enable interrupts
     */
    virtual void enableInterrupts(bool enable) override;

    /**
     * @brief Check if there are UART transmission errors
     * @return true if errors detected
     */
    virtual bool hasErrors() override;

    /**
     * @brief Clear any UART transmission errors
     */
    virtual void clearErrors() override;

    /**
     * @brief Static interrupt handler for UART reception
     * Called by ISR routines
     */
    static void handleInterrupt();

private:
    static XNetSerialAVR* _instance;  ///< Static instance for interrupt handling

    /**
     * @brief Configure UART registers for 62500 baud, 9-bit mode
     */
    void configureUART();

    /**
     * @brief Get the appropriate UART registers for the current MCU
     */
    void getUARTRegisters();

    // UART register pointers (set based on MCU type)
    volatile uint8_t* _ucsra;     ///< UART Control and Status Register A
    volatile uint8_t* _ucsrb;     ///< UART Control and Status Register B
    volatile uint8_t* _ucsrc;     ///< UART Control and Status Register C
    volatile uint8_t* _ubrrh;     ///< UART Baud Rate Register High
    volatile uint8_t* _ubrrl;     ///< UART Baud Rate Register Low
    volatile uint8_t* _udr;       ///< UART Data Register

    // Bit positions (differ between MCUs)
    uint8_t _rxen_bit;      ///< Receive Enable bit
    uint8_t _txen_bit;      ///< Transmit Enable bit
    uint8_t _rxcie_bit;     ///< RX Complete Interrupt Enable bit
    uint8_t _ucsz2_bit;     ///< Character Size bit 2
    uint8_t _ucsz1_bit;     ///< Character Size bit 1
    uint8_t _ucsz0_bit;     ///< Character Size bit 0
    uint8_t _rxc_bit;       ///< RX Complete bit
    uint8_t _txc_bit;       ///< TX Complete bit
    uint8_t _udre_bit;      ///< UART Data Register Empty bit
    uint8_t _fe_bit;        ///< Frame Error bit
    uint8_t _dor_bit;       ///< Data OverRun bit
    uint8_t _pe_bit;        ///< Parity Error bit
};

#endif // __AVR__

#endif // XNetSerialAVR_h
