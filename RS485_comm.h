// Classe pour gérer la communication RS485
#include "RS485_config.h"
#include <SoftwareSerial.h>

#ifndef RS485_COMM_H
#define RS485_COMM_H

class RS485Comm {
private:
  SoftwareSerial* serial;
  uint8_t dePin;
  uint8_t rePin;
  uint8_t nodeId;
  
public:
  // Constructeur
  RS485Comm(uint8_t de_pin, uint8_t re_pin, uint8_t node_id) {
    dePin = de_pin;
    rePin = re_pin;
    nodeId = node_id;
    serial = new SoftwareSerial(RS485_RX_PIN, RS485_TX_PIN);
  }
  
  // Initialisation
  void begin() {
    pinMode(dePin, OUTPUT);
    pinMode(rePin, OUTPUT);
    digitalWrite(dePin, LOW);  // Mode réception par défaut
    digitalWrite(rePin, LOW);  // Activer la réception
    serial->begin(RS485_BAUD_RATE);
  }
  
  // Envoyer des données
  void sendData(uint8_t targetId, uint8_t command, uint8_t value) {
    // Format: [START] [SOURCE] [TARGET] [COMMAND] [VALUE] [CHECKSUM]
    digitalWrite(dePin, HIGH);  // Mode transmission
    digitalWrite(rePin, HIGH);  // Désactiver la réception
    delay(10);  // Stabilisation
    
    uint8_t checksum = nodeId ^ targetId ^ command ^ value;
    
    serial->write(0xFF);        // START byte
    serial->write(nodeId);      // Source
    serial->write(targetId);    // Destinataire
    serial->write(command);     // Commande
    serial->write(value);       // Valeur
    serial->write(checksum);    // Checksum
    
    serial->flush();
    delay(10);  // Stabilisation
    digitalWrite(dePin, LOW);  // Mode réception
    digitalWrite(rePin, LOW);  // Activer la réception
  }
  
  // Recevoir des données
  bool receiveData(uint8_t &sourceId, uint8_t &command, uint8_t &value) {
    if (serial->available() >= 6) {  // Au moins 6 bytes attendus
      if (serial->read() == 0xFF) {  // START byte
        sourceId = serial->read();
        uint8_t targetId = serial->read();
        command = serial->read();
        value = serial->read();
        uint8_t receivedChecksum = serial->read();
        
        // Vérifier la checksum
        uint8_t calculatedChecksum = sourceId ^ targetId ^ command ^ value;
        
        // Vérifier que c'est pour nous ou broadcast
        if ((targetId == nodeId || targetId == RS485_BROADCAST_ID) && receivedChecksum == calculatedChecksum) {
          return true;
        }
      }
    }
    return false;
  }
  
  // Vérifier si des données sont disponibles
  bool available() {
    return serial->available();
  }
  
  // Nettoyer le buffer
  void flush() {
    while (serial->available()) {
      serial->read();
    }
  }
  
  ~RS485Comm() {
    delete serial;
  }
};

#endif
