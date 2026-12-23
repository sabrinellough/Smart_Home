/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial
/* Fill in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID "TMPL2k2DsP69x"
#define BLYNK_TEMPLATE_NAME "domotique"
#define BLYNK_AUTH_TOKEN "2_ZtVVdkocLdkiByVPGp0Vj_ZwdDld4E"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Stepper.h>
#include "DHT.h"
#include <ESP32Servo.h>
// Your WiFi credentials

char ssid[] = "Orange-484D";
char pass[] = "J1JB16235TH";



#define IN1 21
#define IN2 19
#define IN3 18
#define IN4 5
#define pushButton 15
#define brocheCapteur 36
#define RAIN_PIN   33     // Broche analogique pour le capteur de pluie port 36
#define WINDOW_PIN 22
#define DHTPIN 23
#define DHTPINex 12
#define DHTTYPE DHT11
#define VENTILATEUR_PIN 14
#define chauf 27
//DHT11 dht(23);
// DHT11 dhtExt(12);
const int stepsPerRevolution = 2048;
// initialize the stepper library
Stepper myStepper(stepsPerRevolution, IN1, IN3, IN2, IN4);
DHT dht(DHTPIN, DHTTYPE);
DHT dhtExt(DHTPINex, DHTTYPE);
Servo windowServo;

void setup()
{
  // Debug console
  Serial.begin(115200);
  digitalWrite(RAIN_PIN, LOW);
  windowServo.setPeriodHertz(50); // PWM frequency for SG90
  windowServo.attach(WINDOW_PIN, 500, 2400);
  pinMode(VENTILATEUR_PIN, OUTPUT);
  pinMode(chauf, OUTPUT);
  windowServo.attach(WINDOW_PIN);
  dht.begin();
  dhtExt.begin();
  pinMode(pushButton, INPUT_PULLUP);
  myStepper.setSpeed(10);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  //système d'aération
   int val = lireCapteur();
  Serial.print("Sortie Numérique : ");
  Serial.println(val);
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  float tempExtr = dhtExt.readTemperature();

  // Lecture du niveau de pluie
  int rainValue = analogRead(RAIN_PIN);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");
  Serial.print("Humidité: ");
  Serial.print(humidity);
  Serial.println(" %");
  Serial.print("Temperature externe: ");
  Serial.print(tempExtr);
  Serial.println(" °C");
  Serial.print("Rain: ");
  Serial.println(rainValue);
  digitalWrite(VENTILATEUR_PIN, HIGH);
  if (humidity > 35) {
    if ((tempExtr < 26) and (tempExtr > 19)) {
      if (rainValue > 600) {
        Serial.println("\tRain not detected");
        digitalWrite(VENTILATEUR_PIN, HIGH);
        digitalWrite(chauf, LOW);
        //windowServo.write(100);
        //openWindow();
        for (int i = 0; i <= 90; i++) {
          windowServo.write(i);
           delay(4000);
  }
      }
    }

    if (val < 600)  {
      Serial.println("\tRain detected");
       // closeWindow ();
        //windowServo.write(100);
      for (int i = 90; i >= 0; i--) {
        windowServo.write(i);
        delay(2000);
          }
      if (temperature > 26) {
        digitalWrite(VENTILATEUR_PIN, LOW);
        digitalWrite(chauf, LOW);
        }
      if (temperature < 24) {
          digitalWrite(VENTILATEUR_PIN, HIGH);
          digitalWrite(chauf, HIGH);
        }
        if ((temperature < 26) and (temperature > 23) ) {
          digitalWrite(VENTILATEUR_PIN, HIGH);
          digitalWrite(chauf, LOW);
        }
      }
    
  }
  if (humidity < 35) {
   // closeWindow ();
    for (int i = 90; i >= 0; i--) {
      windowServo.write(i);
       delay(2000);
          }
    if (temperature > 26) {
      digitalWrite(VENTILATEUR_PIN, LOW);
      digitalWrite(chauf, LOW);
    }
    if (temperature < 24) {
      digitalWrite(VENTILATEUR_PIN, HIGH);
      digitalWrite(chauf, HIGH);
    }
    if ((temperature < 26) and (temperature > 23) ) {
      digitalWrite(VENTILATEUR_PIN, HIGH);
      digitalWrite(chauf, LOW);
    }
    delay(2000);
  }
    if (temperature > 26) {
      digitalWrite(VENTILATEUR_PIN, LOW);
      digitalWrite(chauf, LOW);
    }
    if (temperature < 24) {
      digitalWrite(VENTILATEUR_PIN, HIGH);
      digitalWrite(chauf, HIGH);
    }
    if ((temperature < 26) and (temperature > 23) ) {
      digitalWrite(VENTILATEUR_PIN, HIGH);
      digitalWrite(chauf, LOW);
    }

  //controler le porte du garage
  Serial.println(digitalRead(pushButton));//affichage de la valeur du bouton
  if (digitalRead(pushButton) == LOW) {
    Serial.println("button pressed");
    myStepper.step(3850);
    delay(4000); // ouvrir porte
    myStepper.step(-3700);
    // delay(4000);
  }
  if (digitalRead(pushButton) == HIGH) {
    Serial.println("button not pressed");
    myStepper.step(0);
  }
  Blynk.run();
  Blynk.virtualWrite(V0, humidity);
  
  Blynk.virtualWrite(V1, temperature);
  Blynk.virtualWrite(V2, tempExtr);
  delay(2000);
}
void openWindow() {
  windowServo.write(100); // Ouvrir la fenêtre à 90 degrés
}

void closeWindow() {
  windowServo.write(0); // Fermer la fenêtre
}
// Cette fonction renvoie la sortie du capteur
int lireCapteur() {
  digitalWrite(RAIN_PIN, HIGH);  // Allumer le capteur
  delay(10);  // Attendre que l'alimentation se stabilise
  int val = digitalRead(brocheCapteur);  // Lire la sortie du capteur
  digitalWrite(RAIN_PIN, LOW);  // Éteindre le capteur
  return val;  // Renvoyer la valeur
}
