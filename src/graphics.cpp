#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include <cstdint>
#include "HardwareSerial.h"
#include "freertos/idf_additions.h"
#include "projdefs.h"

#include <string>

#include "keyboard.h"
#include "graphics.h"
#include "config.h"
#include "shell.h"

Adafruit_ILI9341 tft(10, 9, 11, 12, 8);

extern QueueHandle_t keyQueue;

void drawText(int16_t x, int16_t y, const char *string) {
  tft.setCursor(x,y);
  tft.print(string);
} 

void TerminalDesktop(void *parameter) {
  tft.fillScreen(BLACK);
  tft.setTextSize(TEXT_SIZE);
  tft.setTextColor(CYAN);
  tft.write("Skuld shell v0.1 type - help or any command\n");

  KeyEvent event;
  std::string input;

  tft.setTextColor(ORANGE);

  while (true) {
    
    if (xQueueReceive(keyQueue, &event, 0) == pdTRUE) {
      if (event.pressed) {

        if (event.character == '\r') {

          tft.write('\n');

          CommandResult result = execute(input);

          Serial.println(result);
          Serial.println(input.c_str());

          input.erase(input.begin(), input.end());
          tft.setTextColor(ORANGE);
        }

        else if ((int)event.character == 8) {
          int16_t width = 6 * TEXT_SIZE;
          int16_t height = 8 * TEXT_SIZE;
          
          int16_t cursorX = tft.getCursorX();
          int16_t cursorY = tft.getCursorY();

          input.pop_back();

          tft.fillRect(cursorX - width, cursorY, width, height, BLACK);
          
          if (cursorX > 0) {
            tft.setCursor(cursorX - width, cursorY);
          }
        } else {
          tft.write(event.character);
          input.push_back(event.character);
        }
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));

  }
}

void bootScreen(void *parameter) {
  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(BLACK);

  tft.drawRGBBitmap(70, 96, logo_os, 181, 49);

  vTaskDelay(pdMS_TO_TICKS(1500));

  xTaskCreate(TerminalDesktop, "Terminal", 4096, NULL, 1, NULL);

  vTaskDelete(NULL);
}