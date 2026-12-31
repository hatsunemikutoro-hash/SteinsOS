#include <Adafruit_GFX.h>
#include <Arduino.h>
#include <Adafruit_ILI9341.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "headers/keyboard.h"
#include "headers/graphics.h"

bool Serialdebug = true;
QueueHandle_t keyQueue;

void setup() {
  Serial.begin(115200);

  keyQueue = xQueueCreate(16, sizeof(KeyEvent));

  xTaskCreate(
    readSerial,
    "Tela",
    4096,
    &Serialdebug,
    1,
    NULL
  );

  xTaskCreate(
    bootScreen,
    "Boot",
    4096,
    NULL,
    1,
    NULL
  );
}

void loop() {
  vTaskDelay(portMAX_DELAY);

}
