# Caller - Système de Contrôle de Relais Distribué

## Vue d'ensemble

**Caller** est un système de contrôle de relais distribué basé sur Arduino Nano et RS485. Chaque Arduino Nano est équipé d'un bouton et d'un relais, et tous les Arduinos fonctionnent en synchronisation.

## Fonctionnement

### Comportement du bouton

- **Appui court** (< 1 seconde) : Activation du relais sur TOUS les Arduinos (broadcast)
- **Appui long** (≥ 1 seconde) : Désactivation du relais LOCAL uniquement (cet Arduino)
- Chaque appui court affecte TOUS les relais, chaque appui long affecte seulement le relais local

### Architecture

Le système utilise une communication RS485 entre les Arduinos :
- Chaque Arduino détecte son propre bouton
- **Appui court** : Envoie une commande en broadcast à tous les Arduinos
- **Appui long** : Exécute une commande localement (pas de broadcast)
- Réseau asynchrone : les Arduinos fonctionnent de manière indépendante
- Permet un contrôle global (appui court) et un contrôle individuel (appui long)

## Structure du projet

```
Caller/
├── caller.ino            # Programme principal (identique sur tous les Arduino)
├── RS485_config.h        # Configuration des pins et IDs
├── RS485_comm.h          # Classe de communication RS485
├── EXAMPLES.md           # Exemples d'utilisation
└── README.md             # Ce fichier
```

## Configuration matérielle

### Pins utilisés

| Pin   | Fonction | Type |
|-------|----------|------|
| D4    | Bouton   | INPUT_PULLUP |
| D5    | Relais   | OUTPUT |
| D9    | RX RS485 | SoftwareSerial |
| D6    | TX RS485 | SoftwareSerial |
| D7    | DE RS485 | OUTPUT |
| D8    | RE RS485 | OUTPUT |
| D2    | ID Node  | INPUT_PULLUP |

### Wiring du MAX485

**Arduino Pro Micro → MAX485**
```
D9  (RX)  → RO  (Receiver Output)
D6  (TX)  → DI  (Driver Input)
D7  (DE)  → DE  (Driver Enable)
D8  (RE)  → RE  (Receiver Enable, actif bas)
GND       → GND
```

Le signal du MAX485 peut ensuite être connecté à un module sans fil RT18A01 pour transmettre les données RS485 sans fil entre les stations.

**Note importante sur DE/RE :**
Sur la plupart des modules MAX485, DE et RE sont connectés ensemble et contrôlés par le même signal. Dans ce cas, connectez simplement D10 à DE (et RE s'il est accessible). Le code gère automatiquement la logique (HIGH = transmission, LOW = réception).

Si votre module MAX485 a DE et RE séparés :
- Connectez D10 à DE (Driver Enable)
- Connectez D10 à RE via une porte logique NON (inversion) OU laissez RE non connecté si votre module gère cela automatiquement

**MAX485 → MAX485 (Bus RS485)**
```
NANO 1         NANO 2
   A _________ A
   B _________ B
   GND _______ GND
```

### Configuration des nœuds

Utilisez le pin D2 pour identifier chaque Arduino :

| Arduino | D2 | ID |
|---------|----|----|
| ID 1    | GND / Flottant | 0x01 |
| ID 2    | +5V | 0x02 |

## Installation

### Préparation
1. Câbler deux Arduino Nano avec deux modules MAX485 selon le schéma
2. Configurer le pin D2 de chaque Arduino pour son ID
3. Connecter un bouton sur A0 (normalement ouvert, pull-up interne utilisé)
4. Connecter un relais/LED sur D5

### Upload du code
1. Ouvrir `caller.ino` dans l'IDE Arduino
2. Compiler et uploader le **même code** sur tous les Arduino Nano
3. Chaque Arduino détecte automatiquement son ID via D2

## Protocole de communication

### Commandes

| Code | Nom | Déclencheur | Scope |
|------|-----|-------------|-------|
| 0x01 | CMD_RELAY_ON | Appui court | Broadcast (tous les Arduinos) |
| 0x02 | CMD_RELAY_OFF | Appui long | Local (cet Arduino uniquement) |

### Format du message
```
[START] [SOURCE] [TARGET] [COMMAND] [VALUE] [CHECKSUM]
 0xFF    0x01-02  0x01-02   0x01-02   0x00    XOR
```

### Flux de communication

**Appui court (< 1 seconde):**
```
Arduino 1          Bus RS485          Arduino 2
Détecte appui court
    |
    +---> Envoie CMD_RELAY_ON --------->  Reçoit et active
    |                                      son relais
Active son relais
```

**Appui long (≥ 1 seconde):**
```
Arduino 1          Bus RS485          Arduino 2
Détecte appui long
    |
Désactive son relais
(aucune transmission)
                                      (reste dans son état)
```

## Évolution et améliorations futures

- [ ] Support de plus de 2 nœuds (utiliser D2 + D3 pour 4 IDs)
- [ ] Indication visuelle de l'état (LED, écran)
- [ ] Configuration EEPROM pour persister les IDs
- [ ] Feedback du statut du relais
- [ ] Système de timeout/watchdog
- [ ] CRC au lieu de checksum simple

## Dépannage

### Pas de communication
- Vérifier les connexions RS485 (A, B, GND)
- Vérifier que D10 bascule entre HIGH et LOW
- Vérifier les tensions d'alimentation (5V pour Arduino et MAX485)
- Tester avec le Serial Monitor (9600 baud)

### Bouton non détecté
- Vérifier le câblage du bouton sur A0
- S'assurer que le bouton ramène A0 à GND quand appuyé
- Vérifier que INPUT_PULLUP est activé
- Augmenter DEBOUNCE_DELAY si le bouton est instable

### Relais ne s'active pas
- Vérifier la broche D5
- Tester avec une LED pour déboguer
- Vérifier que la sortie ne fournit pas trop de courant (max 20mA)
- Ajouter un transistor/MOSFET si le relais demande plus d'ampérages

## Configuration avancée

### Modifier la durée d'appui long
Dans `caller.ino`, ligne ~33:
```cpp
#define LONG_PRESS_DURATION 1000  // En millisecondes
// < 1000ms = appui court = active TOUS les relais
// >= 1000ms = appui long = désactive relais LOCAL uniquement
```

### Changer la broche du bouton
Dans `caller.ino`, ligne ~31:
```cpp
#define BUTTON_PIN A0  // Ou tout autre pin
```

### Changer la broche du relais
Dans `RS485_config.h`, ligne ~22:
```cpp
#define OUTPUT_PIN 5  // Ou tout autre pin
```

### Ajouter un Arduino supplémentaire
1. Ajouter un nouveau `#define NANO_ID_3 0x03` dans `RS485_config.h`
2. Adapter le code pour supporter plus de 2 nœuds (actuellement limité à 2)
3. Utiliser D2 + D3 pour 4 combinaisons d'ID
