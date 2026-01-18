# Smooth Scroll Application for Windows 11 Pro

A professional smooth scrolling utility for Windows 11 Pro, built with modern C++ and Win32 API.

## Features

- **Physics-based Smooth Scrolling**: Natural scrolling with inertia and friction
- **Customizable Settings**: Adjust inertia, friction, acceleration, and max velocity
- **Horizontal & Vertical Scrolling**: Toggle horizontal and vertical scrolling independently
- **System Tray Integration**: Runs in system tray with easy access
- **Startup Options**: Configure to start with Windows
- **Professional UI**: Clean, modern settings interface
- **Logging**: Comprehensive logging for debugging

## Building the Project

### Prerequisites
- CMake 3.20 or higher
- Visual Studio 2022 or MinGW-w64
- Windows 11 Pro SDK

### Build Instructions

1. Clone or extract the project
2. Create a build directory:
   ```bash
   mkdir build && cd build




<!-- For MinGW-w64: -->
<!-- bash -->
mkdir build
cd build
cmake .. -G "MinGW Makefiles"
cmake --build .
