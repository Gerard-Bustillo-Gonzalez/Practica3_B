// This example code is in the Public Domain (or CC0 licensed, at your option.)
// By Evandro Copercini - 2018
//
// This example creates a bridge between Serial and Classical Bluetooth (SPP)
// and also demonstrate that SerialBT have the same functionalities of a normal Serial

#include "BluetoothSerial.h"   // Librería para usar Bluetooth serie en ESP32

// Comprobación de que el Bluetooth está habilitado en la configuración de la placa
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to and enable it
#endif

BluetoothSerial SerialBT;      // Crear un objeto BluetoothSerial llamado SerialBT

void setup() {
  Serial.begin(115200);        // Iniciar comunicación serie por USB a 115200 baudios
  SerialBT.begin("ESP32test"); // Iniciar Bluetooth con nombre "ESP32test" (visible para otros dispositivos)
  Serial.println("The device started, now you can pair it with bluetooth!");
}

void loop() {
  // Si hay datos disponibles en el puerto serie USB (desde el ordenador)
  if (Serial.available()) {
    // Leer un byte desde USB y enviarlo por Bluetooth
    SerialBT.write(Serial.read());
  }
  // Si hay datos disponibles en el Bluetooth (desde el móvil)
  if (SerialBT.available()) {
    // Leer un byte desde Bluetooth y enviarlo al USB (monitor serie)
    Serial.write(SerialBT.read());
  }
  delay(20); // Pequeña pausa para no saturar el procesador
}