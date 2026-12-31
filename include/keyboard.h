
#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

extern QueueHandle_t keyQueue;

struct KeyEvent {
  char character;
  int8_t pressed;
};

void readSerial(void *parameter);

#endif