#include "Core/ScrollManager.h"
#include "UI/MainWindow.h"
#include "Utils/Logger.h"
#include <windows.h>
#include <shellapi.h>
#include "SettingsManager.h"

#pragma comment(linker, "/SUBSYSTEM:WINDOWS")

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
                   LPSTR lpCmdLine, int nCmdShow) {
    
    // Check if already running
    HANDLE hMutex = CreateMutex(nullptr, TRUE, L"Global\\SmoothScrollApp");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        MessageBox(nullptr, L"Smooth Scroll App is already running!", 
                   L"Application Running", MB_OK | MB_ICONINFORMATION);
        return 0;
    }
    
    // Initialize logger
    Logger::GetInstance().EnableConsole(true);
    LOG_INFO("Smooth Scroll Application Starting...");
    
    // Initialize scroll manager
    if (!ScrollManager::GetInstance().Initialize()) {
        LOG_ERROR("Failed to initialize scroll manager");
        MessageBox(nullptr, L"Failed to initialize scroll manager. Application will exit.", 
                   L"Initialization Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    
    // Load settings and apply
    SettingsManager settings;
    ScrollManager::ScrollManager::ScrollSettings scrollSettings;
    scrollSettings.inertia = settings.GetDouble("inertia");
    scrollSettings.friction = settings.GetDouble("friction");
    scrollSettings.acceleration = settings.GetDouble("acceleration");
    scrollSettings.maxVelocity = settings.GetDouble("maxVelocity");
    scrollSettings.enableHorizontal = settings.GetBool("enableHorizontal");
    scrollSettings.enableVertical = settings.GetBool("enableVertical");
    
    ScrollManager::GetInstance().SetSettings(scrollSettings);
    ScrollManager::GetInstance().Enable(true);
    
    // Create main window
    MainWindow* mainWindow = MainWindow::GetInstance();
    if (!mainWindow->Create()) {
        LOG_ERROR("Failed to create main window");
        return 1;
    }
    
    // Show or hide window based on settings
    if (settings.GetBool("startMinimized", true)) {
        mainWindow->Hide();
    } else {
        mainWindow->Show();
    }
    
    LOG_INFO("Application initialized successfully");
    
    // Main message loop
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    // Cleanup
    ScrollManager::GetInstance().Shutdown();
    ReleaseMutex(hMutex);
    CloseHandle(hMutex);
    
    LOG_INFO("Application shutdown");
    
    return static_cast<int>(msg.wParam);
}