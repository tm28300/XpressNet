/*
  XNetSerialAVR.cpp - AVR implementation for XpressNet serial communication
  Copyright (c) 2024 Philipp Gahtow  All rights reserved.
*/

#include "XNetSerialAVR.h"

#if defined(__AVR__)

#include <avr/interrupt.h>

// Static instance for interrupt handling
XNetSerialAVR* XNetSerialAVR::_instance = nullptr;

XNetSerialAVR::XNetSerialAVR() : XNetSerial() {
    _instance = this;
    getUARTRegisters();
}

XNetSerialAVR::~XNetSerialAVR() {
    if (_instance == this) {
        _instance = nullptr;
    }
}

bool XNetSerialAVR::begin(uint8_t address, uint8_t controlPin, uint8_t serialPin) {
    initializeBase(address, controlPin, serialPin);

    // Disable interrupts during UART configuration
    cli();

    configureUART();

    // Enable interrupts
    sei();

    _initialized = true;
    return true;
}

bool XNetSerialAVR::isReady() {
    return _initialized;
}

int XNetSerialAVR::receive() {
    // Check if data is available
    if (!(*_ucsra & (1 << _rxc_bit))) {
        return -1;  // No data available
    }

    // Check for errors
    if (hasErrors()) {
        clearErrors();
        return -1;  // Error occurred
    }

    // Read 9th bit first (from UCSRB)
    uint8_t ninth_bit = (*_ucsrb >> 1) & 0x01;

    // Read data byte
    uint8_t data = *_udr;

    // Combine data with 9th bit
    return ((ninth_bit << 8) | data);
}

void XNetSerialAVR::transmit(uint8_t data) {
    // Wait for empty transmit buffer
    while (!(*_ucsra & (1 << _udre_bit))) {
        // Wait
    }

    // Send data
    *_udr = data;
}

void XNetSerialAVR::setTransmitMode(bool enable) {
    digitalWrite(_controlPin, enable ? HIGH : LOW);
}

void XNetSerialAVR::waitTransmitComplete() {
    // Wait for transmission complete
    while (!(*_ucsra & (1 << _txc_bit))) {
        // Wait
    }

    // Clear TXC flag
    *_ucsra |= (1 << _txc_bit);
}

void XNetSerialAVR::enableInterrupts(bool enable) {
    if (enable) {
        *_ucsrb |= (1 << _rxcie_bit);   // Enable RX interrupt
    } else {
        *_ucsrb &= ~(1 << _rxcie_bit);  // Disable RX interrupt
    }
}

bool XNetSerialAVR::hasErrors() {
    return (*_ucsra & ((1 << _fe_bit) | (1 << _dor_bit) | (1 << _pe_bit))) != 0;
}

void XNetSerialAVR::clearErrors() {
    // Reading UDR clears error flags on most AVR MCUs
    volatile uint8_t dummy = *_udr;
    (void)dummy;  // Suppress unused variable warning
}

void XNetSerialAVR::handleInterrupt() {
    // This will be called by the actual ISR
    // Implementation depends on how we integrate with existing XpressNet code
    // For now, this is a placeholder
}

void XNetSerialAVR::configureUART() {
    // Set baud rate to 62500 (16MHz / 16 / 62500 - 1 = 15)
    *_ubrrh = 0;
    *_ubrrl = 15;

    // Clear USART control registers
    *_ucsra = 0;

    // Enable RX, TX, RX interrupt, and 9-bit mode
    *_ucsrb = (1 << _rxen_bit) | (1 << _txen_bit) | (1 << _rxcie_bit) | (1 << _ucsz2_bit);

    // Set 8-bit character size (with UCSZ2=1 for 9-bit mode)
    *_ucsrc = (1 << _ucsz1_bit) | (1 << _ucsz0_bit);
}

void XNetSerialAVR::getUARTRegisters() {
    // Set register pointers and bit positions based on MCU type

#if defined(__AVR_ATmega1280__) || defined(__AVR_ATmega2560__) || defined(__AVR_ATmega32U4__)
    // Arduino MEGA, Leonardo - use UART1
    _ucsra = &UCSR1A;
    _ucsrb = &UCSR1B;
    _ucsrc = &UCSR1C;
    _ubrrh = &UBRR1H;
    _ubrrl = &UBRR1L;
    _udr = &UDR1;

    _rxen_bit = RXEN1;
    _txen_bit = TXEN1;
    _rxcie_bit = RXCIE1;
    _ucsz2_bit = UCSZ12;
    _ucsz1_bit = UCSZ11;
    _ucsz0_bit = UCSZ10;
    _rxc_bit = RXC1;
    _txc_bit = TXC1;
    _udre_bit = UDRE1;
    _fe_bit = FE1;
    _dor_bit = DOR1;
    _pe_bit = UPE1;

#elif defined(__AVR_ATmega1284P__) || defined(__AVR_ATmega644P__)
    // Sanguino - use UART1
    _ucsra = &UCSR1A;
    _ucsrb = &UCSR1B;
    _ucsrc = &UCSR1C;
    _ubrrh = &UBRR1H;
    _ubrrl = &UBRR1L;
    _udr = &UDR1;

    _rxen_bit = RXEN1;
    _txen_bit = TXEN1;
    _rxcie_bit = RXCIE1;
    _ucsz2_bit = UCSZ12;
    _ucsz1_bit = UCSZ11;
    _ucsz0_bit = UCSZ10;
    _rxc_bit = RXC1;
    _txc_bit = TXC1;
    _udre_bit = UDRE1;
    _fe_bit = FE1;
    _dor_bit = DOR1;
    _pe_bit = UPE1;

#else
    // Arduino UNO and others - use UART0
    _ucsra = &UCSR0A;
    _ucsrb = &UCSR0B;
    _ucsrc = &UCSR0C;
    _ubrrh = &UBRR0H;
    _ubrrl = &UBRR0L;
    _udr = &UDR0;

    _rxen_bit = RXEN0;
    _txen_bit = TXEN0;
    _rxcie_bit = RXCIE0;
    _ucsz2_bit = UCSZ02;
    _ucsz1_bit = UCSZ01;
    _ucsz0_bit = UCSZ00;
    _rxc_bit = RXC0;
    _txc_bit = TXC0;
    _udre_bit = UDRE0;
    _fe_bit = FE0;
    _dor_bit = DOR0;
    _pe_bit = UPE0;
#endif
}

// ISR implementations
#if defined(__AVR_ATmega1280__) || defined(__AVR_ATmega2560__) || defined(__AVR_ATmega32U4__) || defined(__AVR_ATmega1284P__) || defined(__AVR_ATmega644P__)
ISR(USART1_RX_vect) {
    if (XNetSerialAVR::_instance) {
        XNetSerialAVR::_instance->handleInterrupt();
    }
}
#else
ISR(USART_RX_vect) {
    if (XNetSerialAVR::_instance) {
        XNetSerialAVR::_instance->handleInterrupt();
    }
}
#endif

#endif // __AVR__
