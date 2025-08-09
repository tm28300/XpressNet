# XNetSerial SPI Interface

## Vue d'ensemble

L'interface SPI de XNetSerial permet d'utiliser un convertisseur externe UART9-to-SPI (basé sur ATtiny) pour communiquer avec le bus XpressNet. Cette approche offre plusieurs avantages :

- **Universalité** : Fonctionne sur toutes les plateformes supportant SPI
- **Isolation** : Le convertisseur gère la complexité du protocole 9 bits
- **Fiabilité** : Hardware dédié pour la gestion temps-réel du bus XpressNet

## Architecture

```
[Arduino/ESP] <--SPI--> [ATtiny Converter] <--UART9--> [XpressNet Bus]
```

Le convertisseur ATtiny :
- Gère la communication UART 9 bits avec XpressNet à 62500 bauds
- Contrôle le transceiver MAX485 (direction TX/RX)
- Convertit les données entre protocole 9 bits et SPI 8 bits
- Implémente la détection d'erreurs et le contrôle de flux

## Protocole SPI

### Format des données

Les données 9 bits XpressNet (`aaabbbbbb`) sont encodées en deux octets SPI :
- **Premier octet** : `10cccaaa` (marqueur `10`, checksum `ccc`, bits hauts `aaa`)
- **Second octet** : `01bbbbbb` (marqueur `01`, bits bas `bbbbbb`)

### Messages de contrôle

Les messages commençant par `11` sont des messages de contrôle :

| Code | Description |
|------|-------------|
| `11000000` | "Bonjour" - début de communication |
| `11000001` | "Au revoir" - fin de communication |
| `11000010` | Attente - pas de données |
| `11001000` | Erreur de transmission série |
| `11001001` | Débordement tampon série |
| `11001010` | Erreur de checksum |
| `11001011` | Message non reconnu |

### Checksum

Le checksum est calculé comme le nombre de bits à 1 dans la donnée 9 bits, modulo 8.

## Utilisation

### Création de l'instance

```cpp
#include "XNetSerialFactory.h"

// Créer spécifiquement une instance SPI
XNetSerial* xnetSerial = XNetSerialFactory::createInstance(
    XNetSerialFactory::INTERFACE_SPI
);
```

### Initialisation

```cpp
const uint8_t XNET_ADDRESS = 30;
const uint8_t SPI_CS_PIN = 10;

bool success = xnetSerial->begin(XNET_ADDRESS, SPI_CS_PIN);
```

### Communication

```cpp
// Transmission
xnetSerial->transmit(0x21);
xnetSerial->waitTransmitComplete();

// Réception
int data = xnetSerial->receive();
if (data >= 0) {
    bool isCallByte = (data & 0x100) != 0;
    uint8_t dataByte = data & 0xFF;
}

// Gestion d'erreurs
if (xnetSerial->hasErrors()) {
    xnetSerial->clearErrors();
}
```

## Câblage

### Connexions SPI (Arduino UNO)
- **MOSI** : Pin 11 → ATtiny
- **MISO** : Pin 12 ← ATtiny
- **SCK** : Pin 13 → ATtiny
- **CS** : Pin 10 → ATtiny (configurable)

### Connexions SPI (Arduino MEGA)
- **MOSI** : Pin 51 → ATtiny
- **MISO** : Pin 50 ← ATtiny
- **SCK** : Pin 52 → ATtiny
- **CS** : Pin 10 → ATtiny (configurable)

### Alimentation
- **VCC** : 5V ou 3.3V selon l'ATtiny
- **GND** : Commun

## Convertisseur ATtiny

Le code du convertisseur est disponible dans `attiny_uart9_to_spi.cpp`. Fonctionnalités :

- **UART 9 bits** à 62500 bauds
- **Contrôle MAX485** automatique
- **Tampon de réception** avec détection de débordement
- **Détection d'erreurs** de transmission
- **LED de statut** pour diagnostic
- **Watchdog timer** pour fiabilité

### Configuration ATtiny

```cpp
// Pins recommandées (ATtiny85)
#define UART_RX_PIN     PB0
#define UART_TX_PIN     PB1
#define MAX485_CTRL_PIN PB2
#define SPI_MISO_PIN    PB3
#define SPI_MOSI_PIN    PB4
#define SPI_SCK_PIN     PB5
#define LED_PIN         PB6
```

## Avantages de l'interface SPI

1. **Compatibilité étendue** : Fonctionne sur tous les microcontrôleurs avec SPI
2. **Isolation galvanique** possible avec des isolateurs SPI
3. **Distances plus importantes** qu'avec UART direct
4. **Hardware dédié** pour la gestion temps-réel
5. **Debugging facilité** avec des analyseurs logiques
6. **Évolutivité** : Plusieurs convertisseurs sur le même bus SPI

## Limitations

1. **Complexité hardware** : Nécessite un convertisseur externe
2. **Latence supplémentaire** due à la double conversion
3. **Coût** : Composant supplémentaire requis
4. **Configuration** : Le convertisseur doit être programmé séparément

## Exemples

Voir `examples/XNetSerial_SPI_Example/` pour un exemple complet d'utilisation de l'interface SPI avec commands interactives.
