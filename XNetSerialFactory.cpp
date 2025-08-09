/*
  XNetSerialFactory.cpp - Factory for creating XNetSerial instances
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.
*/

#include "XNetSerialFactory.h"

// Include platform-specific implementations
#if defined(__AVR__)
#include "XNetSerialAVR.h"
#elif defined(ESP8266) || defined(ESP32)
#include "XNetSerialESP.h"
#endif

// Include SPI implementation (available on all platforms)
#include "XNetSerialSPI.h"

XNetSerial* XNetSerialFactory::createInstance(InterfaceType type) {
    switch (type) {
        case INTERFACE_SPI:
            return new XNetSerialSPI();

        case INTERFACE_UART:
#if defined(__AVR__)
            return new XNetSerialAVR();
#elif defined(ESP8266) || defined(ESP32)
            return new XNetSerialESP();
#else
            return nullptr;  // UART not supported on this platform
#endif

        case INTERFACE_AUTO:
        default:
            // Auto-detect: prefer native UART, fallback to SPI
#if defined(__AVR__)
            return new XNetSerialAVR();
#elif defined(ESP8266) || defined(ESP32)
            return new XNetSerialESP();
#else
            // On unsupported platforms, try SPI as fallback
            return new XNetSerialSPI();
#endif
    }
}

const char* XNetSerialFactory::getPlatformName() {
#if defined(__AVR_ATmega1280__) || defined(__AVR_ATmega2560__)
    return "Arduino MEGA";
#elif defined(__AVR_ATmega32U4__)
    return "Arduino Leonardo";
#elif defined(__AVR_ATmega1284P__) || defined(__AVR_ATmega644P__)
    return "Sanguino";
#elif defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)
    return "Arduino UNO/NANO";
#elif defined(__AVR__)
    return "Generic AVR";
#elif defined(ESP8266)
    return "ESP8266";
#elif defined(ESP32)
    return "ESP32";
#else
    return "Generic Platform (SPI only)";
#endif
}

bool XNetSerialFactory::isPlatformSupported(InterfaceType type) {
    switch (type) {
        case INTERFACE_SPI:
            // SPI is supported on all Arduino-compatible platforms
            return true;

        case INTERFACE_UART:
#if defined(__AVR__) || defined(ESP8266) || defined(ESP32)
            return true;
#else
            return false;
#endif

        case INTERFACE_AUTO:
        default:
            // Auto mode always supported (will fallback to SPI if needed)
            return true;
    }
}
