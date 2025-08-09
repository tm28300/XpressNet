/*
  XNetSerial_Example.ino - Example usage of the new XNetSerial architecture

  This example demonstrates how to use the new object-oriented
  XNetSerial classes instead of the original hardcoded approach.

  Supports multiple interfaces:
  - UART (native or SoftwareSerial)
  - SPI (with external converter)
*/

#include "XNetSerialFactory.h"
#include "XNetSerial.h"

// XNetSerial instance
XNetSerial* xnetSerial = nullptr;

// XpressNet configuration
const uint8_t XNET_ADDRESS = 30;    // XpressNet address (1-31)
const uint8_t CONTROL_PIN = 9;      // Control pin (MAX485 or SPI CS)

#if defined(ESP8266) || defined(ESP32)
const uint8_t SERIAL_PIN = D7;      // Serial pin for ESP
#else
const uint8_t SERIAL_PIN = 0;       // Not used for AVR
#endif

// Interface selection (change this to test different interfaces)
// Options: INTERFACE_AUTO, INTERFACE_UART, INTERFACE_SPI
const XNetSerialFactory::InterfaceType INTERFACE_TYPE = XNetSerialFactory::INTERFACE_AUTO;

void setup() {
    Serial.begin(115200);
    Serial.println("XNetSerial Architecture Example");

    // Show interface type
    switch (INTERFACE_TYPE) {
        case XNetSerialFactory::INTERFACE_AUTO:
            Serial.println("Interface: AUTO (platform-specific)");
            break;
        case XNetSerialFactory::INTERFACE_UART:
            Serial.println("Interface: UART (native/SoftwareSerial)");
            break;
        case XNetSerialFactory::INTERFACE_SPI:
            Serial.println("Interface: SPI (external converter)");
            break;
    }

    // Check platform support
    if (!XNetSerialFactory::isPlatformSupported(INTERFACE_TYPE)) {
        Serial.print("Error: Interface not supported on ");
        Serial.println(XNetSerialFactory::getPlatformName());
        while (1) {
            delay(1000);
        }
    }

    Serial.print("Platform: ");
    Serial.println(XNetSerialFactory::getPlatformName());

    // Create XNetSerial instance
    xnetSerial = XNetSerialFactory::createInstance(INTERFACE_TYPE);
    if (!xnetSerial) {
        Serial.println("Error: Failed to create XNetSerial instance");
        while (1) {
            delay(1000);
        }
    }

    // Initialize XNetSerial
    bool success = xnetSerial->begin(XNET_ADDRESS, CONTROL_PIN, SERIAL_PIN);
    if (!success) {
        Serial.println("Error: Failed to initialize XNetSerial");
        delete xnetSerial;
        xnetSerial = nullptr;
        while (1) {
            delay(1000);
        }
    }

    Serial.print("XNetSerial initialized successfully at ");
    Serial.print(xnetSerial->getBaudRate());
    Serial.println(" baud");

    // Enable interrupts for reception (UART only)
    if (INTERFACE_TYPE != XNetSerialFactory::INTERFACE_SPI) {
        xnetSerial->enableInterrupts(true);
    }

    Serial.println("Ready to communicate on XpressNet");
    Serial.println("Commands: 's'=status, 'p'=power on, 'o'=power off");
}
}

void loop() {
    if (!xnetSerial || !xnetSerial->isReady()) {
        return;
    }

    // Handle user commands
    handleUserCommands();

    // Check for received data
    int receivedData = xnetSerial->receive();
    if (receivedData >= 0) {
        bool isCallByte = (receivedData & 0x100) != 0;
        uint8_t dataByte = receivedData & 0xFF;

        Serial.print("Received: 0x");
        Serial.print(dataByte, HEX);
        if (isCallByte) {
            Serial.println(" (Call Byte)");
        } else {
            Serial.println(" (Data Byte)");
        }
    }

    // Check for errors
    if (xnetSerial->hasErrors()) {
        Serial.println("Communication error detected");
        xnetSerial->clearErrors();
    }

    delay(10);  // Small delay to prevent overwhelming the serial output
}

void handleUserCommands() {
    if (!Serial.available()) {
        return;
    }

    char cmd = Serial.read();

    switch (cmd) {
        case 's': {
            // Send status request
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

        default:
            // Ignore unknown commands
            break;
    }
}

void sendXpressNetCommand(uint8_t byte1, uint8_t byte2, uint8_t byte3) {
    Serial.print("Sending: 0x");
    Serial.print(byte1, HEX);
    Serial.print(" 0x");
    Serial.print(byte2, HEX);
    Serial.print(" 0x");
    Serial.println(byte3, HEX);

    // Set to transmit mode
    xnetSerial->setTransmitMode(true);

    // Send command bytes
    xnetSerial->transmit(byte1);
    xnetSerial->waitTransmitComplete();

    xnetSerial->transmit(byte2);
    xnetSerial->waitTransmitComplete();

    xnetSerial->transmit(byte3);
    xnetSerial->waitTransmitComplete();

    // Set back to receive mode
    xnetSerial->setTransmitMode(false);

    Serial.println("Command sent successfully");
}

// Cleanup function (called on reset/power off if supported)
void cleanup() {
    if (xnetSerial) {
        delete xnetSerial;
        xnetSerial = nullptr;
    }
}
