#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); 

const int trigPin = 12;
const int echoPin = 11;
const int bombaPin = 9;   
const int fsrPin = A0;    

void setup() {
  Serial.begin(9600);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(bombaPin, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SISTEMA LISTO");
  
  Serial.println("SISTEMA LISTO - Iniciando lecturas...");
  
  delay(1000);
  lcd.clear();
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH);
  float distancia = duration * 0.034 / 2;
  int peso = analogRead(fsrPin);

  int potencia = map(peso, 200, 1000, 100, 255);
  potencia = constrain(potencia, 0, 255);

  lcd.setCursor(0, 0);
  lcd.print("D:");
  lcd.print((int)distancia); 
  lcd.print("cm P:");
  lcd.print(peso);
  lcd.print("   ");

  Serial.print("Dist: ");
  Serial.print((int)distancia);
  Serial.print("cm \tPeso: ");
  Serial.print(peso);

  if (distancia > 2 && distancia < 15 && peso > 250) {
    analogWrite(bombaPin, potencia); 
    
    int flujoPorcentaje = map(potencia, 100, 255, 30, 100);
    
    lcd.setCursor(0, 1);
    lcd.print("FLUJO: ");
    lcd.print(flujoPorcentaje);
    lcd.print("%    ");
    
    Serial.print("\tEstado: BOMBEANDO \tFlujo: ");
    Serial.print(flujoPorcentaje);
    Serial.println("%");
    
  } else {
    digitalWrite(bombaPin, LOW);
    
    lcd.setCursor(0, 1);
    lcd.print("ESTADO: ESPERA  ");
    
    Serial.println("\tEstado: ESPERA");
  }

  delay(150);
}