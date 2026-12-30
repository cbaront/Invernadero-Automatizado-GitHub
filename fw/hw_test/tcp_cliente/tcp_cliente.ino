/* Tesis: Invernadero 2021 
 * Este codigo sirve para probar el WiFi y conectarse como cliente TCP
 */

#include "Arduino.h"
#include <WiFi.h>
#include "time.h"

#include "Adafruit_AHTX0.h"
#include <ArduinoJson.h>

#define ONBOARD_LED         25

#define I2C_AHT20_BUS       1
#define I2C_AHT20_BUS_SDA   23
#define I2C_AHT20_BUS_SCL   22

#define GPIO_MOTOR_1        2
#define GPIO_MOTOR_2        17

/* ************** Parametros de Prueba ************* */
const char* ssid     = "ALEJANDRO";
const char* password = "Tetched_T1!";

const IPAddress servidor_ip(192,168,0,18);
const uint32_t  servidor_puerto     = 8383;

const char* ntp_server_address      = "time.google.com";
const long gmt_offset_sec           = -18000;
const int  day_light_offset_sec     = 0;

TwoWire                 i2c_aht20   = TwoWire(I2C_AHT20_BUS);
Adafruit_AHTX0          onboard_th;
StaticJsonDocument<400> doc;
char                    data_buffer[400] = { 0 };

struct tm               time_info;
unsigned long           time_millis_origin;

/* ************** Parametros de Prueba ************* */
WiFiClient tcp_client;

void setup() 
{
    Serial.begin(115200);
    delay(1000);

    // Reiniciar sistema WiFi y conecciones previas
    WiFi.disconnect(true);
    delay(100);

    // GPIO Setup
    pinMode(         Vext,   OUTPUT);
    pinMode(  ONBOARD_LED,   OUTPUT);
    pinMode( GPIO_MOTOR_1,   OUTPUT);
    pinMode( GPIO_MOTOR_2,   OUTPUT);

    // Apagar V_ext
    digitalWrite(        Vext,  HIGH);
    digitalWrite(GPIO_MOTOR_1,  LOW);
    digitalWrite(GPIO_MOTOR_2,  LOW);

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

    while (false == tcp_client.connect(servidor_ip, servidor_puerto))
    {
        Serial.println("[ERROR] Connection to TCP server failed! Trying again...");
        delay(2000);
    }

    Serial.println("[  OK ] Connected to TCP Server.");

    // Get time from NTP server
    configTime(gmt_offset_sec, day_light_offset_sec, ntp_server_address);
    time_millis_origin = millis();
}

void loop() 
{
    if ((true == tcp_client.connected()) || (true == tcp_client.available()))
    {
        // Prender V_ext 
        digitalWrite(Vext,  LOW);
        delay(30);

        if (true == onboard_th.begin(&i2c_aht20, 0))
        {
            digitalWrite(ONBOARD_LED,       true);

            // Pedir medidas
            sensors_event_t humidity, temp;
            onboard_th.getEvent(&humidity, &temp);

            digitalWrite(ONBOARD_LED,      false);

            if (true == getLocalTime(&time_info))
            {
                // Reportar
                unsigned int sub_second_millis = (millis() - time_millis_origin) % 1000;
                char timestamp[30] = { 0 };
                sprintf(timestamp, "%02d-%02d-%02d %02d:%02d:%02d.%03d", 
                    time_info.tm_year - 100,
                    time_info.tm_mon,
                    time_info.tm_mday,
                    time_info.tm_hour,
                    time_info.tm_min,
                    time_info.tm_sec,
                    sub_second_millis
                );

                Serial.print(timestamp); Serial.print(" [  OK ] ["); Serial.print(temp.temperature); Serial.print(" C | "); Serial.print(humidity.relative_humidity); Serial.println("% rH]");
                
                // Reportar por TCP/IP
                doc["time"]     = mktime(&time_info);
                doc["temp"]     = temp.temperature;
                doc["humd"]     = humidity.relative_humidity;

                serializeJson(doc, data_buffer, 400);

                tcp_client.write(data_buffer, strlen(data_buffer));

                if (90.0 < humidity.relative_humidity)
                {
                    digitalWrite(GPIO_MOTOR_1, HIGH);
                }
                else
                {
                    digitalWrite(GPIO_MOTOR_1, LOW);
                }
            }
            else
            {
                Serial.println("[ERROR] Time system error!");
            }
        } 
        else 
        {
            Serial.println("[ERROR] AHT20 Sensor...");
        }

        // Apagar V_ext
        digitalWrite(Vext, HIGH);
    }

    delay(2000);
}
