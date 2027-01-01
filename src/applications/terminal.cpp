#include "config.h"
#include "keyboard.h"
#include "graphics.h"
#include "shell.h"

void TerminalDesktop(void *parameter) {
  tft.fillScreen(BLACK);
  tft.setTextSize(TEXT_SIZE);
  tft.setTextColor(CYAN);
  tft.write("Skuld shell v0.1 type - help or any command\n");

  KeyEvent event;
  std::string input;
  input.reserve(TERMINAL_BUFFER);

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
          
          if (!input.empty()) {
            input.pop_back();
            tft.fillRect(cursorX - width, cursorY, width, height, BLACK);
          }
          
          if (cursorX > 0) {
            tft.setCursor(cursorX - width, cursorY);
          }
        } else {
            if (input.size() < TERMINAL_BUFFER) {
                tft.write(event.character);
                input.push_back(event.character);
            }
            
        }
      }
    }

    vTaskDelay(pdMS_TO_TICKS(100));

  }
}