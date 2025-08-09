/*
  XNetSerialSPI.h - SPI implementation for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.

  SPI-specific implementation using an external UART9-to-SPI converter
  Based on the protocol described in attiny_uart9_to_spi.cpp
*/

#ifndef XNetSerialSPI_h
#define XNetSerialSPI_h

#include "XNetSerial.h"
#include <SPI.h>

// Protocol constants for SPI/UART9 converter
#define SPI_PROTOCOL_NO_DATA        0x00    // 00000000 - No data to transmit
#define SPI_PROTOCOL_FIRST_BYTE     0x80    // 10xxxxxx - First byte marker
#define SPI_PROTOCOL_SECOND_BYTE    0x40    // 01xxxxxx - Second byte marker
#define SPI_PROTOCOL_CONTROL        0xC0    // 11xxxxxx - Control/Error messages

// Control messages (11dddddd format)
#define SPI_MSG_HELLO               0xC0    // 11000000 - "Hello" start communication
#define SPI_MSG_GOODBYE             0xC1    // 11000001 - "Goodbye" end communication
#define SPI_MSG_WAIT                0xC2    // 11000010 - Wait message, no data
#define SPI_MSG_SERIAL_ERROR        0xC8    // 11001000 - Serial transmission error
#define SPI_MSG_SERIAL_OVERFLOW     0xC9    // 11001001 - Serial buffer overflow
#define SPI_MSG_CHECKSUM_ERROR      0xCA    // 11001010 - Checksum error
#define SPI_MSG_UNKNOWN_MESSAGE     0xCB    // 11001011 - Unknown message received

/**
 * @brief SPI-specific implementation of XpressNet serial communication
 *
 * This class implements XpressNet serial communication through an external
 * SPI-to-UART9 converter (typically an ATtiny). The converter handles the
 * 9-bit UART communication with XpressNet while providing an 8-bit SPI interface.
 */
class XNetSerialSPI : public XNetSerial {
public:
    /**
     * @brief Constructor
     */
    XNetSerialSPI();

    /**
     * @brief Destructor
     */
    virtual ~XNetSerialSPI();

    /**
     * @brief Initialize the SPI interface for XpressNet communication
     * @param address XpressNet address (1-31) - passed to converter
     * @param controlPin SPI Chip Select pin
     * @param serialPin Not used for SPI (compatibility parameter)
     * @return true if initialization successful
     */
    virtual bool begin(uint8_t address, uint8_t controlPin, uint8_t serialPin = 0) override;

    /**
     * @brief Check if SPI interface is available and ready
     * @return true if ready
     */
    virtual bool isReady() override;

    /**
     * @brief Receive a byte from SPI converter (reconstructed from 9-bit UART)
     * @return received data (16-bit: 8 data bits + parity bit) or -1 if no data
     */
    virtual int receive() override;

    /**
     * @brief Transmit a byte through SPI converter (converted to 9-bit UART)
     * @param data byte to transmit
     */
    virtual void transmit(uint8_t data) override;

    /**
     * @brief Set transmission mode (handled by converter)
     * @param enable true to enable transmission, false for reception
     */
    virtual void setTransmitMode(bool enable) override;

    /**
     * @brief Wait for transmission to complete
     */
    virtual void waitTransmitComplete() override;

    /**
     * @brief Enable/disable interrupts (not applicable for SPI polling)
     * @param enable ignored for SPI implementation
     */
    virtual void enableInterrupts(bool enable) override;

    /**
     * @brief Check if there are transmission errors reported by converter
     * @return true if errors detected
     */
    virtual bool hasErrors() override;

    /**
     * @brief Clear any transmission errors
     */
    virtual void clearErrors() override;

    /**
     * @brief Send configuration to the SPI converter
     * @param address XpressNet address to configure
     * @return true if configuration successful
     */
    bool configureConverter(uint8_t address);

    /**
     * @brief Send hello message to establish communication
     * @return true if successful
     */
    bool sendHello();

    /**
     * @brief Send goodbye message to end communication
     * @return true if successful
     */
    bool sendGoodbye();

private:
    uint8_t _csPin;              ///< SPI Chip Select pin
    bool _communicationActive;   ///< Communication state with converter
    bool _hasError;              ///< Error flag
    uint16_t _lastReceived;      ///< Last received 9-bit data
    bool _dataAvailable;         ///< Flag indicating if data is available

    // SPI settings
    SPISettings _spiSettings;    ///< SPI configuration

    /**
     * @brief Configure SPI interface
     */
    void configureSPI();

    /**
     * @brief Exchange data with SPI converter
     * @param txByte1 First byte to send
     * @param txByte2 Second byte to send
     * @param rxByte1 Reference to store received first byte
     * @param rxByte2 Reference to store received second byte
     * @return true if exchange successful
     */
    bool spiExchange(uint8_t txByte1, uint8_t txByte2, uint8_t& rxByte1, uint8_t& rxByte2);

    /**
     * @brief Send data to converter for transmission
     * @param data9bit 9-bit data to transmit
     * @return true if successful
     */
    bool sendToConverter(uint16_t data9bit);

    /**
     * @brief Receive data from converter
     * @param data9bit Reference to store received 9-bit data
     * @return true if data received, false if no data or error
     */
    bool receiveFromConverter(uint16_t& data9bit);

    /**
     * @brief Convert 9-bit data to two SPI bytes (protocol encoding)
     * @param data9bit 9-bit input data
     * @param firstByte Reference to store first SPI byte (10xxxxxx format)
     * @param secondByte Reference to store second SPI byte (01xxxxxx format)
     */
    void encode9bitToSPI(uint16_t data9bit, uint8_t& firstByte, uint8_t& secondByte);

    /**
     * @brief Convert two SPI bytes to 9-bit data (protocol decoding)
     * @param firstByte First SPI byte (should be 10xxxxxx format)
     * @param secondByte Second SPI byte (should be 01xxxxxx format)
     * @param data9bit Reference to store decoded 9-bit data
     * @return true if decoding successful, false if invalid format
     */
    bool decodeSPIto9bit(uint8_t firstByte, uint8_t secondByte, uint16_t& data9bit);

    /**
     * @brief Count number of set bits in a value (for checksum)
     * @param value Input value
     * @return Number of bits set to 1
     */
    uint8_t countBits(uint16_t value);

    /**
     * @brief Verify checksum of received data
     * @param firstByte First received byte containing checksum
     * @param reconstructedData Reconstructed 9-bit data
     * @return true if checksum is correct
     */
    bool verifyChecksum(uint8_t firstByte, uint16_t reconstructedData);
};

#endif // XNetSerialSPI_h
