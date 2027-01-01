#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include <cstdint>
#include "freertos/idf_additions.h"
#include "projdefs.h"


#include "graphics.h"
#include "config.h"
#include "terminal.h"


Adafruit_ILI9341 tft(10, 9, 11, 12, 8);

extern QueueHandle_t keyQueue;

void drawText(int16_t x, int16_t y, const char *string) {
  tft.setCursor(x,y);
  tft.print(string);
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