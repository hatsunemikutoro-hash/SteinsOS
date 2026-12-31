#include "headers/keyboard.h"

void readSerial(void *parameter) {
  bool debug = *(bool*)parameter;
  for (;;) {
    if (Serial.available() >= 2) {

      char key = Serial.read();
      char pressed = Serial.read() != 0;

      KeyEvent event;
      event.character = key;
      event.pressed = (int8_t)pressed;


      if (keyQueue != 0) {
        xQueueSend(keyQueue, &event, 0);
      }

      if (debug == true) {
        Serial.println(key);
        Serial.println(pressed);

        UBaseType_t restante = uxTaskGetStackHighWaterMark(NULL);
        Serial.print("Quanto gastou na tarefa: ");
        Serial.println(restante);
      }

    }

    vTaskDelay(pdMS_TO_TICKS(1));
  }
}