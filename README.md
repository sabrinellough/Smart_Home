# Smart_Home
# 🏠 Smart Home – Système domotique (ESP32 + Arduino UNO)

Maquette de maison intelligente pilotée à distance : contrôle d'accès par badge RFID, éclairage automatique, porte de garage motorisée, ventilation selon la température et l'humidité, détection de fuite de gaz et supervision depuis une application mobile et un tableau de bord web (Blynk).

> Mini-projet **Systèmes à microprocesseurs** – Institut Supérieur d'Informatique (ISI), Université de Tunis El Manar – 2023-2024
> Encadrant : M. Ali Chaabani

## 🎬 Démo

[▶ Voir la vidéo de démonstration](videos/demo_smart_home.mp4)

| Contrôle d'accès RFID | Éclairage et détection de mouvement | Porte de garage |
|---|---|---|
| Ouverture de la porte avec un badge autorisé | Le capteur PIR allume la lumière à l'approche | Ouverture et fermeture motorisées à distance |

## ✨ Fonctionnalités

- **Contrôle d'accès** : un module RFID autorise ou refuse l'entrée, et un servomoteur ouvre la porte.
- **Éclairage intelligent** : allumage et extinction à distance depuis l'application, ou automatiquement par détecteur de mouvement et capteur de luminosité la nuit.
- **Porte de garage** : ouverture et fermeture depuis un simple bouton du smartphone.
- **Climat et aération** : le DHT11 mesure température et humidité. Le ventilateur (commandé par relais), le chauffage ou l'ouverture de la fenêtre se déclenchent selon les seuils, en tenant compte de la pluie extérieure.
- **Sécurité** : détection de fuite de gaz et de fumée avec alarme sonore (buzzer).
- **Supervision à distance** : application mobile et interface web (Blynk) avec affichage des mesures en direct.
- **Simulation de présence** : scénarios d'éclairage et de volets en l'absence des occupants, validés sous Proteus (Isis).

## 🧩 Architecture

Le système est divisé en deux parties indépendantes :

| Partie | Rôle |
|---|---|
| **ESP32** | Équipements intérieurs : éclairage, climat, aération, gaz, connexion Wi-Fi/Bluetooth, communication avec l'application |
| **Arduino UNO** | Contrôle d'accès sécurisé (RFID) et automatismes locaux |

## 🔧 Matériel

| Composant | Utilisation |
|---|---|
| ESP32 | Cerveau principal, Wi-Fi et Bluetooth |
| Arduino UNO (ATmega328P) | Contrôle d'accès et automatismes |
| Module RFID | Badge d'accès |
| Capteur PIR | Détection de mouvement |
| Photorésistance | Mesure de la luminosité |
| DHT11 | Température et humidité |
| Capteur de gaz / fumée (MQ) | Détection de fuite et d'incendie |
| Capteur de pluie | Commande des ouvrants |
| Servomoteurs | Porte principale, garage, fenêtre |
| Moteur pas à pas | Mécanisme de la porte de garage |
| Ventilateur + relais | Aération |
| LED, lampe, buzzer | Éclairage et alertes |

## 💻 Logiciels

- **Arduino IDE** : programmation de l'ESP32 et de l'Arduino UNO
- **Blynk** : application mobile et tableau de bord web
- **Proteus (Isis)** : simulation
- **Draw.io** : diagrammes (cas d'utilisation, organigrammes)



- Sabrine Ellough

