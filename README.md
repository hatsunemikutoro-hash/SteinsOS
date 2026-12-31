# Steins OS

Steins OS is an operating system-like project designed for the ESP32-S3 WROOM-1 N16R8 microcontroller, featuring an ILI9341 TFT SPI display.

![Steins OS Terminal](imgs/terminal.png)

## Project Goal

The goal of this project is to create a desktop-like daily computing experience on a microcontroller with limited RAM and storage.

The long-term vision is to develop a comfortable, computer-like environment with useful tools and functionality for microcontrollers, while continuously expanding what can be achieved within hardware constraints.

## Software Roadmap

- Modular KeyEvent system ✅
- FreeRTOS integration for running multiple applications concurrently ✅
- Terminal capable of displaying keyboard input ✅
- Serial keyboard support through a Python driver ✅
- Shell
- A system monitor similar to btop
- Custom neofetch implementation (why not? LOL)
- Desktop environment
- Wallpapers
- Text editor
- Mini C compiler
- Games
- Wi-Fi
- Bluetooth

## Hardware Roadmap

- Female-to-female jumper wires for better cable management
- 3D-printed enclosure
- Full USB keyboard support
- Full USB mouse support

## How to Use

### Requirements
- ESP32-S3 WROOM-1
- ILI9341 TFT Display (240×320, SPI)
- PlatformIO
- Visual Studio Code (or any compatible IDE)

### Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/hatsunemikutoro-hash/SteinsOS.git
   ```
2. Open the project in VS Code with PlatformIO.
3. Connect the ESP32-S3 and the ILI9341 display.
4. Build and upload the firmware using PlatformIO.

### Note
Steins OS is currently under development. Features and requirements may change over time.

## Contributing

Steins OS is an open-source project, and contributions are welcome!

Anyone interested in following the project's development, experimenting with the code, making their own modifications, or helping improve and expand its features is welcome to participate.

Feel free to fork the repository, explore the code, experiment with new ideas, and submit contributions.

The goal is to learn, experiment, and push the boundaries of what microcontrollers can do.

Let's build something interesting together!