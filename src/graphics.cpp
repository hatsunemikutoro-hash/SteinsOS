#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <cstdint>
#include "headers/graphics.h"
#include "HardwareSerial.h"
#include "freertos/idf_additions.h"
#include "headers/keyboard.h"
#include "projdefs.h"

#define TEXT_SIZE 2

Adafruit_ILI9341 tft(10, 9, 11, 12, 8);

extern QueueHandle_t keyQueue;

void drawText(int16_t x, int16_t y, const char *string) {
  tft.setCursor(x,y);
  tft.print(string);
} 

void TerminalDesktop(void *parameter) {
  tft.fillScreen(ILI9341_BLACK);
  tft.setTextSize(TEXT_SIZE);

  KeyEvent event;

  tft.setTextColor(ILI9341_ORANGE);

  while (true) {
    
    if (xQueueReceive(keyQueue, &event, 0) == pdTRUE) {
      if (event.pressed) {

        if (event.character == '\r') {
          tft.write('\n');
        }

        else if ((int)event.character == 8) {
          int16_t width = 6 * TEXT_SIZE;
          int16_t height = 8 * TEXT_SIZE;
          
          int16_t cursorX = tft.getCursorX();
          int16_t cursorY = tft.getCursorY();

          tft.fillRect(cursorX - width, cursorY, width, height, ILI9341_BLACK);
          
          if (cursorX > 0) {
            tft.setCursor(cursorX - width, cursorY);
          }
        } else {
          tft.write(event.character);
        }
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));

  }
}

void bootScreen(void *parameter) {
  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(ILI9341_BLACK);

  tft.drawRGBBitmap(70, 96, logo_os, 181, 49);

  vTaskDelay(pdMS_TO_TICKS(1500));

  xTaskCreate(TerminalDesktop, "Terminal", 4096, NULL, 1, NULL);

  vTaskDelete(NULL);
}