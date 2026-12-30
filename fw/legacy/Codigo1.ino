

#include "DHT.h"
#define PIN 2


// Creamos una variable del tipo DHT (definida en la librería que hemos incluído)
DHT dht;

#include <LiquidCrystal_I2C.h>
#include<Wire.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

String readString;

///////////////////////////////////////////////////////////////////////////////////////////////////////////
//Parámetros de encendido de ventiladores
int Temp = 21;
int Temp1 = 20;
///////////////////////////////////////////////////////////////////////////////////////////////////////////

void setup() {

  pinMode(8, OUTPUT);
  pinMode(7, OUTPUT);
  Serial.begin(9600);
  Serial.println();
  Serial.println("Status\tHumedad (%)\tTemperatura(C)\t(F)");
  dht.setup(2); // Sensor conectado al pin 2
}
void loop() {

///////////////////////////////////////////////////////////////////////////////////////////////////////////
//Encendido sistema de ventilación (Caliente - Normal)
  float t = dht.getTemperature();
  if (t >= Temp) {
    digitalWrite(8, HIGH);                    
  }                                                    
  if (t < Temp) {
    digitalWrite(8, LOW);
  }
  delay(3000);
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//Encendido sistema de ventilación (Frio - Normal)
  if (t <= Temp1) {
    digitalWrite(7, HIGH);
  }
  if (t > Temp1) {
    digitalWrite(7, LOW);
  }
  delay(3000); 
///////////////////////////////////////////////////////////////////////////////////////////////////////////
  delay(dht.getMinimumSamplingPeriod()); // Esperamos el tiempo mínimo establecido por el sensor
///////////////////////////////////////////////////////////////////////////////////////////////////////////
  
 // Obtenemos la humedad y la temperatura (en grados)
  float humidity = dht.getHumidity();
  float temperature = dht.getTemperature();
  Serial.print(dht.getStatusString());
  Serial.print("\t");
  Serial.print(humidity);
  Serial.print("\t\t");
  Serial.print(temperature);
  Serial.print("\t\t");
  Serial.println(dht.toFahrenheit(temperature)); // Convertimos la temperatura de Celsius a Fahrenheit
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//Datos mostrados en la LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("HUMEDAD:");
  lcd.setCursor(9, 0);
  lcd.print(humidity);
  lcd.print("%");
  lcd.setCursor(15, 0);
  //delay(3000);
  lcd.setCursor(1, 1);
  lcd.print("TEMP:");
  lcd.setCursor(9, 1);
  lcd.print(temperature);
  lcd.print((char)223);
  lcd.setCursor(11, 1);
  delay(3000);
///////////////////////////////////////////////////////////////////////////////////////////////////////////
//Metodo para controlar los ventiladores desde la aplicacion movil
  char estado = Serial.read();
  if(Serial.available()>0){
    estado = Serial.read();
  }

  if(estado == 'a'){
    digitalWrite(8, HIGH);
  }
  if(estado == 'b'){
    digitalWrite(8, LOW);
  }  
  if(estado == 'c'){
    digitalWrite(7, HIGH);
  }
  if(estado == 'd'){
    digitalWrite(7, HIGH);
  } 
}
