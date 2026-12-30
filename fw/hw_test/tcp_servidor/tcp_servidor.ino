/* Tesis: Invernadero 2021 
 * Este codigo sirve para probar el WiFi y gestionar conecciones de clientes al servidor TCP en el ESP32
 */

#include "Arduino.h"
#include <WiFi.h>

#include "Adafruit_AHTX0.h"
#include <ArduinoJson.h>

#define ONBOARD_LED         25

#define I2C_AHT20_BUS       1
#define I2C_AHT20_BUS_SDA   23
#define I2C_AHT20_BUS_SCL   22

/* ************** Parametros de Prueba ************* */
const char* ssid     = "ALEJANDRO";
const char* password = "Tetched_T1!";

const uint32_t puerto_servidor      = 8383;

TwoWire                 i2c_aht20   = TwoWire(I2C_AHT20_BUS);
Adafruit_AHTX0          onboard_th;
StaticJsonDocument<400> doc;
char                    data_buffer[400] = { 0 };

/* ************** Parametros de Prueba ************* */
WiFiServer Server(puerto_servidor);

void setup() 
{
    Serial.begin(115200);
    delay(1000);

    // Reiniciar sistema WiFi y conecciones previas
    WiFi.disconnect(true);
    delay(100);

    // GPIO Setup
    pinMode(        Vext,   OUTPUT);
    pinMode( ONBOARD_LED,   OUTPUT);

    // I2C Setup
    i2c_aht20.begin(I2C_AHT20_BUS_SDA, I2C_AHT20_BUS_SCL);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());

    Server.begin();
}

WiFiClient RemoteClient;
void loop() 
{
    if (Server.hasClient())
    {
        // If we are already connected to another computer, 
        // then reject the new connection. Otherwise accept
        // the connection. 
        if (RemoteClient.connected())
        {
            Serial.println("Connection rejected");
            Server.available().stop();
        }
        else
        {
            Serial.println("Connection accepted");
            RemoteClient = Server.available();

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
                
                // Reportar por TCP/IP
                doc["temp"]     = temp.temperature;
                doc["humedad"]  = humidity.relative_humidity;

                serializeJson(doc, data_buffer, 400);
                RemoteClient.write(data_buffer, strlen(data_buffer));
            } 
            else 
            {
                Serial.println("[ERROR] AHT20 Sensor...");
            }

            // Apagar V_ext
            digitalWrite(Vext, HIGH);
        }
    }

    delay(1000);
}
