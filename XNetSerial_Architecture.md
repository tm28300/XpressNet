# XNetSerial Architecture

Cette nouvelle architecture orientée objet pour la gestion des échanges série de la librairie XpressNet offre une approche modulaire et extensible.

## Structure de l'architecture

### Classe de base : `XNetSerial`
- **Fichier** : `XNetSerial.h` / `XNetSerial.cpp`
- **Rôle** : Classe abstraite définissant l'interface commune pour tous les microcontrôleurs
- **Méthodes virtuelles pures** :
  - `begin()` : Initialisation du port série
  - `receive()` : Réception de données (avec support 9 bits)
  - `transmit()` : Transmission de données
  - `setTransmitMode()` : Contrôle de la direction TX/RX
  - `waitTransmitComplete()` : Attente de fin de transmission
  - `enableInterrupts()` : Activation/désactivation des interruptions
  - `hasErrors()` / `clearErrors()` : Gestion des erreurs

### Classes dérivées

#### `XNetSerialAVR`
- **Fichiers** : `XNetSerialAVR.h` / `XNetSerialAVR.cpp`
- **Cible** : Microcontrôleurs AVR (Arduino UNO, MEGA, Leonardo, Sanguino)
- **Fonctionnalités** :
  - Utilise les UART matériels (UART0 ou UART1 selon le MCU)
  - Support natif du mode 9 bits
  - Gestion des interruptions série (ISR)
  - Configuration automatique des registres selon le MCU

#### `XNetSerialESP`
- **Fichiers** : `XNetSerialESP.h` / `XNetSerialESP.cpp`
- **Cible** : ESP8266 et ESP32
- **Fonctionnalités** :
  - Utilise SoftwareSerial avec support de parité
  - Mode half-duplex sur un seul pin
  - Détection du bit de parité pour les Call Bytes

#### `XNetSerialSPI`
- **Fichiers** : `XNetSerialSPI.h` / `XNetSerialSPI.cpp`
- **Cible** : Toutes les plateformes supportant SPI
- **Fonctionnalités** :
  - Interface avec convertisseur externe UART9-to-SPI (ATtiny)
  - Protocole de conversion entre 9 bits UART et 8 bits SPI
  - Gestion des erreurs et contrôle de flux via messages de contrôle
  - Checksum automatique pour vérification d'intégrité

### Factory Pattern : `XNetSerialFactory`
- **Fichiers** : `XNetSerialFactory.h` / `XNetSerialFactory.cpp`
- **Rôle** : Création automatique de la bonne instance selon la plateforme
- **Méthodes** :
  - `createInstance(InterfaceType)` : Crée l'instance appropriée
  - `getPlatformName()` : Retourne le nom de la plateforme
  - `isPlatformSupported(InterfaceType)` : Vérifie le support de la plateforme
- **Types d'interface** :
  - `INTERFACE_AUTO` : Détection automatique (défaut)
  - `INTERFACE_UART` : Force l'utilisation UART
  - `INTERFACE_SPI` : Force l'utilisation SPI

## Avantages de cette architecture

1. **Séparation des responsabilités** : Chaque classe gère un type de microcontrôleur spécifique
2. **Extensibilité** : Facile d'ajouter de nouveaux microcontrôleurs
3. **Maintenabilité** : Code spécifique isolé dans chaque classe
4. **Réutilisabilité** : Interface commune pour tous les microcontrôleurs
5. **Test** : Possibilité de créer des mocks pour les tests

## Configuration automatique

L'architecture détecte automatiquement le microcontrôleur à la compilation et sélectionne l'interface appropriée :

### Mode INTERFACE_AUTO (défaut)
- **Arduino UNO/NANO** : Utilise UART0 (XNetSerialAVR)
- **Arduino MEGA** : Utilise UART1 (XNetSerialAVR)
- **Arduino Leonardo** : Utilise UART1 (XNetSerialAVR)
- **Sanguino** : Utilise UART1 (XNetSerialAVR)
- **ESP8266/ESP32** : Utilise SoftwareSerial (XNetSerialESP)
- **Autres plateformes** : Utilise SPI (XNetSerialSPI)

### Mode INTERFACE_UART (forcé)
- Utilise exclusivement l'interface UART native ou SoftwareSerial
- Échoue sur les plateformes non supportées

### Mode INTERFACE_SPI (forcé)
- Utilise exclusivement l'interface SPI avec convertisseur externe
- Disponible sur toutes les plateformes supportant SPI

## Protocole XpressNet

La communication XpressNet utilise :
- **62500 bauds**
- **9 bits** : 8 bits de données + 1 bit de parité
- **Half-duplex** avec contrôle MAX485
- **Call Bytes** : Bit de parité = 1 (adressage)
- **Data Bytes** : Bit de parité = 0 (données)

## Utilisation

```cpp
#include "XNetSerialFactory.h"

// Création automatique de l'instance
XNetSerial* xnetSerial = XNetSerialFactory::createInstance();

// Ou sélection manuelle de l'interface
XNetSerial* spiSerial = XNetSerialFactory::createInstance(
    XNetSerialFactory::INTERFACE_SPI
);

// Initialisation
xnetSerial->begin(address, controlPin, serialPin);

// Réception
int data = xnetSerial->receive();
if (data >= 0) {
    bool isCallByte = (data & 0x100) != 0;
    uint8_t dataByte = data & 0xFF;
}

// Transmission
xnetSerial->setTransmitMode(true);
xnetSerial->transmit(0x21);
xnetSerial->waitTransmitComplete();
xnetSerial->setTransmitMode(false);
```

## Migration

Cette nouvelle architecture peut coexister avec l'ancienne implémentation. La migration peut se faire progressivement en remplaçant les appels directs aux fonctions série par l'utilisation des nouvelles classes.

## Exemple complet

Voir les exemples :
- `examples/XNetSerial_Example/XNetSerial_Example.ino` : Exemple général avec sélection d'interface
- `examples/XNetSerial_SPI_Example/XNetSerial_SPI_Example.ino` : Exemple spécifique SPI

## Interface SPI

L'interface SPI utilise un convertisseur externe (ATtiny) qui :
- Gère la communication UART 9 bits avec XpressNet
- Convertit les données en protocole SPI 8 bits
- Implémente la détection d'erreurs et le contrôle de flux

Voir `XNetSerial_SPI_Guide.md` pour plus de détails sur l'interface SPI.
