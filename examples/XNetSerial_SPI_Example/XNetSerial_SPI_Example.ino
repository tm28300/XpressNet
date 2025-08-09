/*
  XNetSerial_SPI_Example.ino - Example usage of XNetSerial with SPI interface

  This example demonstrates how to use the XNetSerial SPI implementation
  with an external UART9-to-SPI converter (typically an ATtiny).

  Hardware connections:
  - SPI MOSI: Pin 11 (UNO) / Pin 51 (MEGA)
  - SPI MISO: Pin 12 (UNO) / Pin 50 (MEGA)
  - SPI SCK:  Pin 13 (UNO) / Pin 52 (MEGA)
  - SPI CS:   Pin 10 (configurable)

  The external converter handles:
  - 9-bit UART communication with XpressNet
  - MAX485 transceiver control
  - Protocol conversion between 9-bit UART and 8-bit SPI
*/

#include "XNetSerialFactory.h"
#include "XNetSerial.h"

// XNetSerial instance
XNetSerial* xnetSerial = nullptr;

// XpressNet configuration
const uint8_t XNET_ADDRESS = 30;    // XpressNet address (1-31)
const uint8_t SPI_CS_PIN = 10;      // SPI Chip Select pin

// Status variables
unsigned long lastActivity = 0;
bool communicationEstablished = false;

void setup() {
    Serial.begin(115200);
    Serial.println("XNetSerial SPI Interface Example");
    Serial.println("Using external UART9-to-SPI converter");

    Serial.print("Platform: ");
    Serial.println(XNetSerialFactory::getPlatformName());

    // Create SPI instance specifically
    xnetSerial = XNetSerialFactory::createInstance(XNetSerialFactory::INTERFACE_SPI);
    if (!xnetSerial) {
        Serial.println("Error: Failed to create XNetSerial SPI instance");
        while (1) {
            delay(1000);
        }
    }

    Serial.println("Created XNetSerial SPI instance");

    // Initialize XNetSerial with SPI interface
    // The serialPin parameter is not used for SPI
    bool success = xnetSerial->begin(XNET_ADDRESS, SPI_CS_PIN, 0);
    if (!success) {
        Serial.println("Error: Failed to initialize XNetSerial SPI");
        delete xnetSerial;
        xnetSerial = nullptr;
        while (1) {
            delay(1000);
        }
    }

    Serial.print("XNetSerial SPI initialized successfully at ");
    Serial.print(xnetSerial->getBaudRate());
    Serial.println(" baud (via converter)");

    Serial.println("Communication established with SPI converter");
    communicationEstablished = true;
    lastActivity = millis();

    Serial.println("Ready to communicate on XpressNet via SPI");
    Serial.println("Commands:");
    Serial.println("  's' - Send status request");
    Serial.println("  'p' - Send power on command");
    Serial.println("  'o' - Send power off command");
    Serial.println("  'h' - Send hello to converter");
}

void loop() {
    if (!xnetSerial || !xnetSerial->isReady()) {
        return;
    }

    // Handle serial commands from user
    handleSerialCommands();

    // Check for received XpressNet data
    int receivedData = xnetSerial->receive();
    if (receivedData >= 0) {
        lastActivity = millis();

        bool isCallByte = (receivedData & 0x100) != 0;
        uint8_t dataByte = receivedData & 0xFF;

        Serial.print("RX: 0x");
        Serial.print(dataByte, HEX);
        if (isCallByte) {
            Serial.println(" (Call Byte)");
        } else {
            Serial.println(" (Data Byte)");
        }
    }

    // Check for communication errors
    if (xnetSerial->hasErrors()) {
        Serial.println("Communication error detected (converter reported error)");
        xnetSerial->clearErrors();
        lastActivity = millis();
    }

    // Monitor communication health
    unsigned long now = millis();
    if (communicationEstablished && (now - lastActivity > 30000)) {
        Serial.println("Warning: No XpressNet activity for 30 seconds");
        lastActivity = now;  // Reset to avoid spam
    }

    delay(10);  // Small delay to prevent overwhelming the serial output
}

void handleSerialCommands() {
    if (!Serial.available()) {
        return;
    }

    char cmd = Serial.read();

    switch (cmd) {
        case 's': {
            // Send XpressNet status request (example command)
            Serial.println("Sending status request...");
            sendXpressNetCommand(0x21, 0x24, 0x05);
            break;
        }

        case 'p': {
            // Send power ON command
            Serial.println("Sending power ON command...");
            sendXpressNetCommand(0x21, 0x81, 0xA0);
            break;
        }

        case 'o': {
            // Send power OFF command
            Serial.println("Sending power OFF command...");
            sendXpressNetCommand(0x21, 0x80, 0xA1);
            break;
        }

        case 'h': {
            // Test converter communication
            Serial.println("Testing converter communication...");
            // This would require access to SPI-specific methods
            // For now, just send a simple command
            sendXpressNetCommand(0x21, 0x21, 0x00);
            break;
        }

        default:
            // Ignore unknown commands
            break;
    }
}

void sendXpressNetCommand(uint8_t byte1, uint8_t byte2, uint8_t byte3) {
    if (!xnetSerial || !xnetSerial->isReady()) {
        Serial.println("Error: XNetSerial not ready");
        return;
    }

    Serial.print("TX: 0x");
    Serial.print(byte1, HEX);
    Serial.print(" 0x");
    Serial.print(byte2, HEX);
    Serial.print(" 0x");
    Serial.println(byte3, HEX);

    // Send the command bytes
    xnetSerial->transmit(byte1);
    xnetSerial->waitTransmitComplete();

    xnetSerial->transmit(byte2);
    xnetSerial->waitTransmitComplete();

    xnetSerial->transmit(byte3);
    xnetSerial->waitTransmitComplete();

    lastActivity = millis();
}

// Cleanup function (called on reset/power off if supported)
void cleanup() {
    if (xnetSerial) {
        Serial.println("Cleaning up XNetSerial SPI...");
        delete xnetSerial;
        xnetSerial = nullptr;
    }
}
