/*
  Exemples d'utilisation du système RS485 avec Arduino Nano
  
  Ces exemples montrent comment utiliser la classe RS485Comm
  pour communiquer entre les nœuds.
*/

// ===== EXEMPLE 1: Communication simple =====
/*
// Dans setup() du Nano 1:
RS485Comm rs485(10, NANO_ID_1);
rs485.begin();

// Dans loop() du Nano 1:
// Envoyer la commande "définir sortie" au Nano 2 avec valeur 200
rs485.sendData(NANO_ID_2, 0x02, 200);
delay(500);

// Nano 2 recevra automatiquement et activera sa sortie D5 à 200
*/

// ===== EXEMPLE 2: Boucle de rétroaction =====
/*
// Configuration: L'entrée A0 d'un Nano contrôle la sortie D5 de l'autre

Nano 1:
  if (rs485.receiveData(sourceId, command, value)) {
    if (command == 0x01) {  // Commande "lire entrée"
      // Appliquer la valeur reçue à notre sortie
      analogWrite(OUTPUT_PIN, value);
    }
  }

Nano 2: (même logique)
  Fait la même chose en miroir
*/

// ===== EXEMPLE 3: Synchronisation de capteurs =====
/*
// Nano 1 lit son capteur et l'envoie à Nano 2
int sensorValue1 = analogRead(INPUT_PIN);
sensorValue1 = map(sensorValue1, 0, 1023, 0, 255);
rs485.sendData(NANO_ID_2, 0x01, (uint8_t)sensorValue1);

// Nano 2 reçoit et peut traiter les deux valeurs
static int lastSensorValue1 = 0;
if (rs485.receiveData(sourceId, command, value)) {
  if (command == 0x01) {
    lastSensorValue1 = value;
    int sensorValue2 = analogRead(INPUT_PIN);
    // Maintenant vous avez les deux valeurs de capteur
  }
}
*/

// ===== EXEMPLE 4: Protocole personnalisé =====
/*
On peut étendre le protocole de communication pour ajouter:
- Plus de commandes (0x03, 0x04, etc.)
- Des séquences multi-messages
- Un système de requête/réponse

Commandes proposées:
  0x01 = GET_INPUT     (lire entrée)
  0x02 = SET_OUTPUT    (définir sortie)
  0x03 = GET_STATUS    (demander l'état)
  0x04 = HEARTBEAT     (vérifier la connexion)
  0x05 = CONFIG        (configuration)
*/

// ===== EXEMPLE 5: Mode maître-esclave =====
/*
Nano 1 (Maître):
  - Envoie des requêtes au Nano 2
  - Reçoit les réponses
  
Nano 2 (Esclave):
  - Attend les requêtes du Nano 1
  - Répond avec ses données

Le code fourni fonctionne déjà en mode quasi-bidirectionnel.
Pour un mode strict maître/esclave, décommenter les envois 
périodiques et garder uniquement les réceptions.
*/

// ===== DÉPANNAGE =====
/*
1. Si les messages ne passent pas:
   - Vérifier que les pins D8, D9, D10 sont correctes
   - Vérifier la vitesse baud (9600)
   - Vérifier les tensions d'alimentation
   - Vérifier les connexions du bus RS485

2. Si les données sont corrompues:
   - Vérifier la checksum dans le message
   - Ajouter des capacités de découplage près du MAX485
   - Ajouter des terminaisons RS485 (120Ω)

3. Problèmes de timing:
   - L'intervalle d'envoi (500ms) peut être ajusté
   - Ajouter des logs Serial pour debugger

4. Étendre à plus de nœuds:
   - Changer NANO_ID_1 et NANO_ID_2 en NANO_ID_1/2/3/...
   - Adapter la logique de routing dans receiveData()
   - Éventuellement implémenter un système de broadcast
*/
