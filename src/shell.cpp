#include <cstddef>
#include <string>
#include <string.h>

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "shell.h"
#include "Esp.h"
#include "config.h"


extern Adafruit_ILI9341 tft;

CommandResult help() {
    try {
        tft.setTextColor(GREEN);
        tft.write("-> help.\n -> fetch \n");
        return SUCCESS;
    } catch (...) {
        return ERROR;
    }
}

CommandResult fetch() {
    try {
        char buffer[110];
        unsigned int psram = (ESP.getPsramSize() - ESP.getFreePsram()) / 1024;
        unsigned int heap = (ESP.getHeapSize() - ESP.getFreeHeap()) / 1024;

        snprintf(buffer, sizeof(buffer),
            "RAM: %u/%lu KB\n"
            "PSRAM: %u/%lu KB\n"
            "CPU: %lu MHz",
            heap, ESP.getHeapSize() / 1024,
            psram, ESP.getPsramSize() / 1024,
            ESP.getCpuFreqMHz()
        );
        tft.setTextColor(GREEN);
        tft.write(buffer);
        tft.write('\n');
        return SUCCESS;
    } catch (...) {
        return ERROR;
    }
}   

ShellCommand commands[] = {
    {"help", help},
    {"fetch", fetch}
};

CommandResult execute(std::string input) {
    size_t commandsSize = sizeof(commands) / sizeof(commands[0]);

    if (input.empty()) return SUCCESS;

    for (size_t i = 0; i < commandsSize; i++) {
        if (strcmp(input.c_str(), commands[i].name) == 0) {
            CommandResult result = commands[i].command();
            return result;
        }
    }

    tft.setTextColor(RED);
    tft.write("Command not found\n");
    return COMMAND_NOT_FOUND;
}