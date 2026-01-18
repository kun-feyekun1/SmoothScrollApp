
cmake_minimum_required(VERSION 3.20)
project(SmoothScrollApp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Windows specific settings
if(WIN32)
    add_definitions(-DWIN32_LEAN_AND_MEAN)
    add_definitions(-DNOMINMAX)
    add_definitions(-DUNICODE -D_UNICODE)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SUBSYSTEM:WINDOWS")
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

# Source files
set(SOURCES
    src/main.cpp
    src/Core/ScrollManager.cpp
    src/Core/SettingsManager.cpp
    src/UI/MainWindow.cpp
    src/UI/TrayIcon.cpp
    src/Utils/Logger.cpp
    src/Utils/MathUtils.cpp
)

# Headers
set(HEADERS
    src/Core/ScrollManager.h
    src/Core/SettingsManager.h
    src/UI/MainWindow.h
    src/UI/TrayIcon.h
    src/Utils/Logger.h
    src/Utils/MathUtils.h
)

# Resource file
set(RESOURCES resources/app.rc)

# Create executable
add_executable(SmoothScrollApp ${SOURCES} ${HEADERS} ${RESOURCES})

# Link libraries
target_link_libraries(SmoothScrollApp
    user32
    gdi32
    comctl32
    shell32
    ole32
    winmm
    shlwapi
)

# Set Windows subsystem
if(WIN32)
    set_target_properties(SmoothScrollApp PROPERTIES
        WIN32_EXECUTABLE TRUE
        LINK_FLAGS "/ENTRY:mainCRTStartup"
    )
endif()

# Copy resources
file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_BINARY_DIR}/bin)


# Update CMakeLists.txt (Add Point.h to includes)
# Add this to your CMakeLists.txt after the existing include_directories

# Include directories
# include_directories(${CMAKE_SOURCE_DIR}/include)
# include_directories(${CMAKE_SOURCE_DIR}/src)

# # Update the headers list
# set(HEADERS
#     include/Point.h
#     src/Core/ScrollManager.h
#     src/Core/SettingsManager.h
#     src/UI/MainWindow.h
#     src/UI/TrayIcon.h
#     src/Utils/Logger.h
#     src/Utils/MathUtils.h
# )

# # Update sources to include MathUtils.cpp
# set(SOURCES
#     src/main.cpp
#     src/Core/ScrollManager.cpp
#     src/Core/SettingsManager.cpp
#     src/UI/MainWindow.cpp
#     src/UI/TrayIcon.cpp
#     src/Utils/Logger.cpp
#     src/Utils/MathUtils.cpp
# )