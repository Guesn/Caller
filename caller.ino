/*
  SYSTÈME DE CONTRÔLE DE RELAIS DISTRIBUÉ
  Communication RS485 avec MAX485
  
  FONCTIONNEMENT:
  - Chaque Arduino a un bouton sur son entrée et un relais sur sa sortie
  - Appui court sur le bouton: Activation du relais sur TOUS les Arduinos
  - Appui long sur le bouton: Désactivation du relais LOCAL (cet Arduino uniquement)
  
  Pins:
  - D4: Bouton d'entrée (INPUT_PULLUP, GND = appuyé)
  - D5: Relais de sortie
  - D9: RX (RO du MAX485)
  - D6: TX (DI du MAX485)
  - D7: DE (Driver Enable du MAX485)
  - D8: RE (Receiver Enable du MAX485)
  - D2: Détection d'ID (HIGH = ID 2, LOW = ID 1)
*/

#include "RS485_config.h"
#include "RS485_comm.h"

// Commandes
#define CMD_RELAY_ON  0x01
#define CMD_RELAY_OFF 0x02

// Configuration du bouton
#define BUTTON_PIN 4
#define LONG_PRESS_DURATION 1000  // Durée pour un appui long (ms)
#define DEBOUNCE_DELAY 50         // Délai de debounce (ms)

// Pin de détection d'ID
#define ID_PIN 2                  // D2: HIGH = ID 2, LOW = ID 1

// Variables globales
RS485Comm* rs485 = nullptr;
uint8_t myNodeId = 0;
uint8_t otherNodeId = 0;
bool relayState = false;

// État du bouton
volatile bool buttonPressed = false;
volatile unsigned long buttonPressTime = 0;
volatile bool longPressHandled = false;

void setup() {
  // Initialisation des pins
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(ID_PIN, INPUT_PULLUP);
  pinMode(OUTPUT_PIN, OUTPUT);
  digitalWrite(OUTPUT_PIN, LOW);
  relayState = false;
  
  Serial.begin(9600);
  delay(500);
  
  // Détection de l'ID via la pin D2
  // D2 = HIGH → ID 2, D2 = LOW/GND → ID 1
  if (digitalRead(ID_PIN) == HIGH) {
    myNodeId = NANO_ID_2;
    otherNodeId = NANO_ID_1;
  } else {
    myNodeId = NANO_ID_1;
    otherNodeId = NANO_ID_2;
  }
  
  // Initialisation de la communication RS485
  rs485 = new RS485Comm(RS485_DE_PIN, RS485_RE_PIN, myNodeId);
  rs485->begin();
  
  Serial.print("Nœud ");
  Serial.print(myNodeId);
  Serial.println(" initialisé");
  Serial.print("Relais: DÉSACTIVÉ");
}

void loop() {
  uint8_t sourceId, command, value;
  
  // Vérifier les messages reçus
  if (rs485->receiveData(sourceId, command, value)) {
    Serial.print("Reçu: Commande 0x");
    Serial.print(command, HEX);
    
    handleCommand(command, value);
  }
  
  // Gérer l'état du bouton
  handleButton();
  
  delay(10);
}

/**
 * Gérer l'appui sur le bouton avec détection d'appui court/long
 */
void handleButton() {
  static bool lastButtonState = HIGH;
  static unsigned long pressDuration = 0;
  
  bool currentButtonState = digitalRead(BUTTON_PIN);
  
  // Détection du début de l'appui (transition HIGH -> LOW)
  if (currentButtonState == LOW && lastButtonState == HIGH) {
    buttonPressTime = millis();
    buttonPressed = true;
    longPressHandled = false;
    Serial.println("Bouton appuyé");
  }
  
  // Bouton maintenu enfoncé
  if (currentButtonState == LOW && buttonPressed) {
    pressDuration = millis() - buttonPressTime;
    
    // Détection d'appui long (1 seconde)
    if (pressDuration >= LONG_PRESS_DURATION && !longPressHandled) {
      Serial.println("Appui LONG détecté -> Désactivation relais LOCAL");
      handleCommand(CMD_RELAY_OFF, 0);  // Exécuter localement seulement
      longPressHandled = true;
    }
  }
  
  // Détection du relâchement du bouton (transition LOW -> HIGH)
  if (currentButtonState == HIGH && lastButtonState == LOW) {
    pressDuration = millis() - buttonPressTime;
    
    // Si c'était un appui court (< 1 seconde) et pas un appui long
    if (pressDuration < LONG_PRESS_DURATION && !longPressHandled) {
      Serial.println("Appui COURT détecté -> Activation relais");
      broadcastCommand(CMD_RELAY_ON, 0);
    }
    
    buttonPressed = false;
    longPressHandled = false;
  }
  
  lastButtonState = currentButtonState;
}

/**
 * Traiter les commandes reçues
 */
void handleCommand(uint8_t command, uint8_t value) {
  switch(command) {
    case CMD_RELAY_ON:  // Activer le relais
    {
      digitalWrite(OUTPUT_PIN, HIGH);
      relayState = true;
      Serial.println(" -> Relais ACTIVÉ");
      break;
    }
    
    case CMD_RELAY_OFF:  // Désactiver le relais
    {
      digitalWrite(OUTPUT_PIN, LOW);
      relayState = false;
      Serial.println(" -> Relais DÉSACTIVÉ");
      break;
    }
    
    default:
      Serial.println(" -> Commande inconnue");
      break;
  }
}

/**
 * Clignoter une LED de confirmation
 */
void blinkConfirmation(uint8_t times, uint16_t onTime = 100, uint16_t offTime = 100) {
  for (uint8_t i = 0; i < times; ++i) {
    digitalWrite(OUTPUT_PIN, HIGH);
    delay(onTime);
    digitalWrite(OUTPUT_PIN, LOW);
    if (i < times - 1) {
      delay(offTime);
    }
  }
}

/**
 * Envoyer une commande en broadcast à tous les autres Arduinos
 */
void broadcastCommand(uint8_t command, uint8_t value) {
  // Envoyer à l'autre nœud
  rs485->sendData(otherNodeId, command, value);
  
  // Confirmer l'envoi par un clignotement, sans activer le relais local
  blinkConfirmation(3);
}
