//-----------------------------------------------------
//Universidad del Valle de Guatemala
//BE3029- Electrónica Digital 2
//Victor Soto 23497 Y Javier Ochoa 23758
//sot23497@uvg.edu.gt
//23/09/2025
//Nombre:Proyecto 3
//Mcu:ESP32 dev kit
//Entradas:Sensor I2C y botones
//Salidas:Pantalla
//-----------------------------------------------------


//-----------------------------------------------------
//Librerias
#include <Arduino.h>
#include <stdint.h>
#include "driver/ledc.h"
#include "Wire.h"
#include <Adafruit_NeoPixel.h>
//-----------------------------------------------------

//-----------------------------------------------------
//Prototipo de funciones
void I2CTemperatura();
void setAllPixelsColor(uint32_t color);
//-----------------------------------------------------

//-----------------------------------------------------
//Variables
#define Sensor_ADDR 0x48
float tempC;
#define NEO 18
uint32_t amarillo;
uint32_t rojo;
uint32_t morado;
uint32_t naranja;
uint32_t verde;
Adafruit_NeoPixel pixels(3,NEO, NEO_GRB + NEO_KHZ800);
//-----------------------------------------------------
void setup() {
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, 16, 17);
  delay(200);
  //------I2C-----------------
  Wire.begin();
  Serial.println("ESP32 I2C Maestro iniciado.");
  //--------------------------
  pixels.begin();
  amarillo = pixels.Color(255, 255, 0);
  rojo = pixels.Color(255, 0, 0);
  morado = pixels.Color(150, 0, 128);
  naranja = pixels.Color(255, 50, 0);
  verde = pixels.Color(0, 255, 0);
  pixels.clear();
  setAllPixelsColor(morado);
}

void loop(){

  if (Serial2.available()) {
    setAllPixelsColor(verde);
    char c = Serial2.read();
    if (c == 'R') {
      I2CTemperatura(); 
      setAllPixelsColor(naranja);    // Actualizar tempC
      Serial2.print(tempC); // Enviar temperatura al STM32
      Serial.println(tempC);
      Serial2.print("\n");
    }
  }

  delay(10);
}
void I2CTemperatura(){
  Wire.beginTransmission(Sensor_ADDR);
  Wire.write(0x00);//Se avisa que se va a leer ese registro pues es el que contiene la temperatura
  Wire.endTransmission();

  Wire.requestFrom(Sensor_ADDR, 2);//Ya se hace la lectura pero solo dos bytes del registro que se pidió

  if (Wire.available() == 2) {
    uint8_t tempE=Wire.read(); //Primer Byte parte entera de la temperatura
    uint8_t tempD=Wire.read(); //Segundo Byte parte decimal de la temperatura

    int16_t temp_raw = (tempE<< 8) |tempD; //Ya se unifica la temperatura
    temp_raw >>= 7;//Hay 7 bits que no contienen nada por eso es que se quitan

    tempC = temp_raw * 0.5;//Ya se convierte a una temperatura común  por la resolución de 0.5

    Serial.print("Temperatura: ");
    Serial.print(tempC);
    Serial.println(" °C");
  }
}
void setAllPixelsColor(uint32_t color) {
    pixels.clear();
    for(int i = 0; i <3; i++) { 
        pixels.setPixelColor(i, color);
    }
    pixels.show(); 
}