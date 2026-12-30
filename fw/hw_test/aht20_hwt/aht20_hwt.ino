/* Tesis: Invernadero 2021 
 * Este codigo sirve para probar el circuito del AHT20
 */

#include "Arduino.h"

#include "Adafruit_AHTX0.h"

#include "heltec.h"

/* Board Settings */
#define UART_BAUDRATE       115200
#define ONBOARD_LED         25

#define I2C_AHT20_BUS       1
#define I2C_AHT20_BUS_SDA   23
#define I2C_AHT20_BUS_SCL   22

TwoWire         i2c_aht20 = TwoWire(I2C_AHT20_BUS);
Adafruit_AHTX0  onboard_th;

void setup() {
  // Serial Setup
  Serial.begin(UART_BAUDRATE);

  // GPIO Setup
  pinMode(        Vext,   OUTPUT);
  pinMode( ONBOARD_LED,   OUTPUT);

  // V_ext Enable
  digitalWrite( Vext,     HIGH);

  // // I2C Setup
  i2c_aht20.begin(I2C_AHT20_BUS_SDA, I2C_AHT20_BUS_SCL);
}

void loop() {
  // Prender V_ext 
  digitalWrite(Vext,  LOW);
  delay(500);

  if (true == onboard_th.begin(&i2c_aht20, 0))
  {
    digitalWrite(ONBOARD_LED,       true);

    // Pedir medidas
    sensors_event_t humidity, temp;
    onboard_th.getEvent(&humidity, &temp);

    digitalWrite(ONBOARD_LED,      false);

    // Reportar
    Serial.print("\u001b[1000D["); Serial.print(temp.temperature); Serial.print(" C | "); Serial.print(humidity.relative_humidity); Serial.print("% rH]");
  } 
  else 
  {
    Serial.println("[ERROR] AHT20 Sensor...");
  }

  // Apagar V_ext
  digitalWrite(Vext, HIGH);
}
