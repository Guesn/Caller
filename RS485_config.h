// Configuration RS485 commune pour le système de communication

#ifndef RS485_CONFIG_H
#define RS485_CONFIG_H

// Pins pour la communication RS485 (SoftwareSerial)
#define RS485_RX_PIN 8      // Broche de réception
#define RS485_TX_PIN 9      // Broche de transmission

// Broche de contrôle du MAX485 (Direction)
#define RS485_DIR_PIN 10    // Broche DE (Driver Enable) et RE (Receiver Enable)
                            // HIGH = Transmission, LOW = Réception

// Vitesse de communication (baud rate)
#define RS485_BAUD_RATE 9600

// Configuration des nœuds
#define NANO_ID_1 0x01      // Identifiant du premier Nano
#define NANO_ID_2 0x02      // Identifiant du second Nano

// Pins d'entrée/sortie numériques
#define INPUT_PIN A0        // Pin d'entrée (analogique ou digitale)
#define OUTPUT_PIN 5        // Pin de sortie (PWM possible)

// Timeout de communication (ms)
#define RS485_TIMEOUT 1000

#endif
