/*
  XNetSerialFactory.h - Factory for creating XNetSerial instances
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.

  Factory class to create the appropriate XNetSerial implementation
  based on the target microcontroller
*/

#ifndef XNetSerialFactory_h
#define XNetSerialFactory_h

#include "XNetSerial.h"

/**
 * @brief Factory class for creating XNetSerial instances
 *
 * This class provides static methods to create the appropriate
 * XNetSerial implementation based on the target microcontroller.
 */
class XNetSerialFactory {
public:
    /**
     * @brief Communication interface types
     */
    enum InterfaceType {
        INTERFACE_AUTO,     ///< Automatically detect best interface for platform
        INTERFACE_UART,     ///< Force UART interface (native or SoftwareSerial)
        INTERFACE_SPI       ///< Force SPI interface (with external converter)
    };

    /**
     * @brief Create an XNetSerial instance for the current platform
     * @param type Interface type to create (default: auto-detect)
     * @return Pointer to XNetSerial instance (caller owns the pointer)
     */
    static XNetSerial* createInstance(InterfaceType type = INTERFACE_AUTO);

    /**
     * @brief Get the platform name
     * @return String describing the current platform
     */
    static const char* getPlatformName();

    /**
     * @brief Check if the current platform is supported
     * @param type Interface type to check (default: auto-detect)
     * @return true if platform is supported
     */
    static bool isPlatformSupported(InterfaceType type = INTERFACE_AUTO);

private:
    // Private constructor - this is a utility class
    XNetSerialFactory() {}
};

#endif // XNetSerialFactory_h
