// Configuration RS485 commune pour le système de communication

#ifndef RS485_CONFIG_H
#define RS485_CONFIG_H

// Pins pour la communication RS485 (SoftwareSerial)
#define RS485_RX_PIN 9      // Broche de réception (RO)
#define RS485_TX_PIN 6      // Broche de transmission (DI)

// Broches de contrôle du MAX485
#define RS485_DE_PIN 7      // Broche DE (Driver Enable)
#define RS485_RE_PIN 8      // Broche RE (Receiver Enable, actif bas)
                            // HIGH = transmission, LOW = réception

// Vitesse de communication (baud rate)
#define RS485_BAUD_RATE 9600

// Configuration des nœuds
#define NANO_ID_1 0x01      // Identifiant du premier Nano
#define NANO_ID_2 0x02      // Identifiant du second Nano
#define RS485_NODE_ID 0x01  // ID fixe utilisé localement pour les checksums
#define RS485_BROADCAST_ID 0xFF  // Broadcast vers tous les nœuds

// Pins d'entrée/sortie numériques
#define INPUT_PIN A0        // Pin d'entrée (analogique ou digitale)
#define OUTPUT_PIN 5        // Pin de sortie (PWM possible)

// Timeout de communication (ms)
#define RS485_TIMEOUT 1000

#endif
