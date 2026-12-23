#include "SPI.h"
#include "MFRC522.h"
#include <Servo.h>

#define PIN_MQ2 A0
#define buz  6
#define RST_PIN 9 // RES pin
#define SS_PIN  10 // SDA (SS) pin
#define buzzer 3
#define PIR  2
#define Lampe  7
int LDRSensor = 5;


byte readCard[4];
String cardID1 = "8335ED17";
String cardID2 = "B34E780C";// remplacer par l'ID de votre tag
String tagID = "";

Servo monServo;
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(9600);
   monServo.attach(8);
  SPI.begin();
  mfrc522.PCD_Init();
 // pinMode(8, OUTPUT);
  pinMode(buzzer, OUTPUT);
     pinMode(PIR, INPUT);
   pinMode(LDRSensor, INPUT);
   pinMode(Lampe, OUTPUT);
   digitalWrite(Lampe, LOW);
     pinMode(buz, OUTPUT);
  pinMode(PIN_MQ2, INPUT);
}

void loop() {
   Serial.println("VALUE : " + String(analogRead(PIN_MQ2)));
   if (analogRead(PIN_MQ2) > 500){
    digitalWrite(buz, HIGH);
    delay(200);
    digitalWrite(buz, LOW);}
    
   if (analogRead(PIN_MQ2) < 500){ 
    digitalWrite(buz, LOW); }
    
  int sensorData = digitalRead(LDRSensor);
  Serial.print("Valeur du capteur: ");
  Serial.println(sensorData);
  Serial.print("Valeur du capteurVMVT: ");
  Serial.println(digitalRead(PIR));
   if ((digitalRead(LDRSensor) == HIGH)and (digitalRead(PIR) == HIGH)){
      
        digitalWrite(Lampe, HIGH);
        delay(10000);
         digitalWrite(Lampe, LOW);
   }
   if (digitalRead(LDRSensor) == LOW) {
      digitalWrite(Lampe, LOW);
   }
  while (getID()) {
    if (tagID == cardID1){
      Serial.println("Access Granted!");
      digitalWrite(buzzer, LOW);
      for (int i = 0; i <= 180; i++) {
      monServo.write(i);
      delay(50);
  }
    }
    else {
      Serial.println("Access Denied!");
      digitalWrite(buzzer, HIGH);
      delay(100);
    }
    Serial.print("ID: ");
    Serial.println(tagID);
    delay(2000);
    digitalWrite(buzzer, LOW);
  }
}

boolean getID() {
  if (! mfrc522.PICC_IsNewCardPresent()) {
    return false;
  }

  if (! mfrc522.PICC_ReadCardSerial()) {
    return false;
  }

  tagID = "";
  
  for (uint8_t i = 0; i < 4; i++) {
    tagID.concat(String(mfrc522.uid.uidByte[i], HEX));
  }

  tagID.toUpperCase();
  mfrc522.PICC_HaltA();
  return true;
}
