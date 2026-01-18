#include "MainWindow.h"
#include "TrayIcon.h"
#include "../Core/ScrollManager.h"
#include "../Core/SettingsManager.h"
#include "../Utils/Logger.h"
#include <commctrl.h>
#include <string>
#include <sstream>
#include <iomanip>

#pragma comment(lib, "comctl32.lib")

MainWindow* MainWindow::GetInstance() {
    static MainWindow instance;
    return &instance;
}

MainWindow::MainWindow() : hInstance(GetModuleHandle(nullptr)) {
    INITCOMMONCONTROLSEX icex = { sizeof(INITCOMMONCONTROLSEX) };
    icex.dwICC = ICC_WIN95_CLASSES;
    InitCommonControlsEx(&icex);
}

MainWindow::~MainWindow() {
    Close();
}

bool MainWindow::Create() {
    WNDCLASSEX wc = { sizeof(WNDCLASSEX) };
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"SmoothScrollWindow";
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(101));
    
    if (!RegisterClassEx(&wc)) {
        LOG_ERROR("Failed to register window class");
        return false;
    }
    
    hWnd = CreateWindowEx(
        0,
        L"SmoothScrollWindow",
        L"Smooth Scroll Settings",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 500,
        nullptr, nullptr, hInstance, this
    );
    
    if (!hWnd) {
        LOG_ERROR("Failed to create window");
        return false;
    }
    
    InitializeControls();
    LoadSettings();
    
    trayIcon = std::make_unique<TrayIcon>(hWnd, hInstance);
    trayIcon->Create();
    
    return true;
}

void MainWindow::Show() {
    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);
}

void MainWindow::Hide() {
    ShowWindow(hWnd, SW_HIDE);
}

void MainWindow::Close() {
    if (hWnd) {
        DestroyWindow(hWnd);
        hWnd = nullptr;
    }
}

LRESULT CALLBACK MainWindow::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainWindow* pThis = nullptr;
    
    if (msg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
        pThis = reinterpret_cast<MainWindow*>(pCreate->lpCreateParams);
        SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
    } else {
        pThis = reinterpret_cast<MainWindow*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
    }
    
    if (pThis) {
        return pThis->HandleMessage(msg, wParam, lParam);
    }
    
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

LRESULT MainWindow::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            return 0;
            
        case WM_COMMAND: {
            WORD id = LOWORD(wParam);
            WORD event = HIWORD(wParam);
            
            if (event == BN_CLICKED) {
                if (id == 101) { // Apply button
                    SaveSettings();
                    MessageBox(hWnd, L"Settings applied successfully!", L"Success", MB_OK | MB_ICONINFORMATION);
                } else if (id == 102) { // Reset button
                    if (MessageBox(hWnd, L"Reset all settings to defaults?", L"Confirm Reset", 
                                 MB_YESNO | MB_ICONQUESTION) == IDYES) {
                        SettingsManager().ResetToDefaults();
                        LoadSettings();
                    }
                } else if (id == 103) { // About button
                    MessageBox(hWnd, 
                        L"Smooth Scroll App v1.0.0\n\n"
                        L"A professional smooth scrolling utility for Windows 11 Pro\n"
                        L"Created with modern C++ and Win32 API",
                        L"About Smooth Scroll", 
                        MB_OK | MB_ICONINFORMATION);
                }
            } else if (event == BN_CLICKED && (id == 104 || id == 105 || id == 106)) {
                // Checkbox clicked - update immediately
                SaveSettings();
            }
            break;
        }
        
        case WM_HSCROLL: {
            HWND hTrack = reinterpret_cast<HWND>(lParam);
            if (hTrack == hTrackInertia || hTrack == hTrackFriction || 
                hTrack == hTrackAcceleration || hTrack == hTrackMaxVelocity) {
                UpdateControls();
                SaveSettings();
            }
            break;
        }
        
        case WM_CLOSE:
            Hide();
            return 0;
            
        case WM_DESTROY:
            trayIcon->Destroy();
            PostQuitMessage(0);
            return 0;
            
        case WM_TRAYICON: {
            if (lParam == WM_RBUTTONUP) {
                POINT pt;
                GetCursorPos(&pt);
                
                HMENU hMenu = CreatePopupMenu();
                AppendMenu(hMenu, MF_STRING, 1001, L"Show Window");
                AppendMenu(hMenu, MF_SEPARATOR, 0, nullptr);
                AppendMenu(hMenu, MF_STRING, 1002, L"Exit");
                
                SetForegroundWindow(hWnd);
                TrackPopupMenu(hMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hWnd, nullptr);
                DestroyMenu(hMenu);
            } else if (lParam == WM_LBUTTONDBLCLK) {
                Show();
            }
            break;
        }
        
        case WM_SYSCOMMAND:
            if (wParam == SC_MINIMIZE) {
                Hide();
                return 0;
            }
            break;
    }
    
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

void MainWindow::InitializeControls() {
    int yPos = 20;
    const int spacing = 35;
    const int labelWidth = 100;
    const int trackWidth = 200;
    const int valueWidth = 50;
    
    // Inertia control
    CreateWindow(L"STATIC", L"Inertia:", WS_CHILD | WS_VISIBLE, 
                 20, yPos, labelWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    hTrackInertia = CreateWindow(TRACKBAR_CLASS, L"", WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS,
                                 120, yPos, trackWidth, 30, hWnd, nullptr, hInstance, nullptr);
    SendMessage(hTrackInertia, TBM_SETRANGE, TRUE, MAKELONG(50, 100));
    SendMessage(hTrackInertia, TBM_SETTICFREQ, 5, 0);
    
    hLabelInertia = CreateWindow(L"STATIC", L"0.92", WS_CHILD | WS_VISIBLE,
                                 330, yPos, valueWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    yPos += spacing;
    
    // Friction control
    CreateWindow(L"STATIC", L"Friction:", WS_CHILD | WS_VISIBLE,
                 20, yPos, labelWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    hTrackFriction = CreateWindow(TRACKBAR_CLASS, L"", WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS,
                                  120, yPos, trackWidth, 30, hWnd, nullptr, hInstance, nullptr);
    SendMessage(hTrackFriction, TBM_SETRANGE, TRUE, MAKELONG(50, 100));
    SendMessage(hTrackFriction, TBM_SETTICFREQ, 5, 0);
    
    hLabelFriction = CreateWindow(L"STATIC", L"0.95", WS_CHILD | WS_VISIBLE,
                                  330, yPos, valueWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    yPos += spacing;
    
    // Acceleration control
    CreateWindow(L"STATIC", L"Acceleration:", WS_CHILD | WS_VISIBLE,
                 20, yPos, labelWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    hTrackAcceleration = CreateWindow(TRACKBAR_CLASS, L"", WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS,
                                      120, yPos, trackWidth, 30, hWnd, nullptr, hInstance, nullptr);
    SendMessage(hTrackAcceleration, TBM_SETRANGE, TRUE, MAKELONG(10, 30));
    SendMessage(hTrackAcceleration, TBM_SETTICFREQ, 2, 0);
    
    hLabelAcceleration = CreateWindow(L"STATIC", L"1.5", WS_CHILD | WS_VISIBLE,
                                      330, yPos, valueWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    yPos += spacing;
    
    // Max Velocity control
    CreateWindow(L"STATIC", L"Max Velocity:", WS_CHILD | WS_VISIBLE,
                 20, yPos, labelWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    hTrackMaxVelocity = CreateWindow(TRACKBAR_CLASS, L"", WS_CHILD | WS_VISIBLE | TBS_AUTOTICKS,
                                     120, yPos, trackWidth, 30, hWnd, nullptr, hInstance, nullptr);
    SendMessage(hTrackMaxVelocity, TBM_SETRANGE, TRUE, MAKELONG(10, 100));
    SendMessage(hTrackMaxVelocity, TBM_SETTICFREQ, 10, 0);
    
    hLabelMaxVelocity = CreateWindow(L"STATIC", L"50", WS_CHILD | WS_VISIBLE,
                                     330, yPos, valueWidth, 20, hWnd, nullptr, hInstance, nullptr);
    
    yPos += spacing + 10;
    
    // Checkboxes
    hCheckHorizontal = CreateWindow(L"BUTTON", L"Enable Horizontal Scrolling",
                                    WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                                    20, yPos, 200, 25, hWnd, (HMENU)104, hInstance, nullptr);
    yPos += 30;
    
    hCheckVertical = CreateWindow(L"BUTTON", L"Enable Vertical Scrolling",
                                  WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                                  20, yPos, 200, 25, hWnd, (HMENU)105, hInstance, nullptr);
    yPos += 30;
    
    hCheckStartup = CreateWindow(L"BUTTON", L"Start with Windows",
                                 WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                                 20, yPos, 200, 25, hWnd, (HMENU)106, hInstance, nullptr);
    
    yPos += 40;
    
    // Buttons
    hBtnApply = CreateWindow(L"BUTTON", L"Apply",
                             WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                             20, yPos, 80, 30, hWnd, (HMENU)101, hInstance, nullptr);
    
    hBtnReset = CreateWindow(L"BUTTON", L"Reset to Defaults",
                             WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                             120, yPos, 120, 30, hWnd, (HMENU)102, hInstance, nullptr);
    
    hBtnAbout = CreateWindow(L"BUTTON", L"About",
                             WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                             260, yPos, 80, 30, hWnd, (HMENU)103, hInstance, nullptr);
}

void MainWindow::UpdateControls() {
    auto formatDouble = [](double value, int precision = 2) -> std::wstring {
        std::wstringstream ss;
        ss << std::fixed << std::setprecision(precision) << value;
        return ss.str();
    };
    
    int inertiaPos = SendMessage(hTrackInertia, TBM_GETPOS, 0, 0);
    double inertia = inertiaPos / 100.0;
    SetWindowText(hLabelInertia, formatDouble(inertia).c_str());
    
    int frictionPos = SendMessage(hTrackFriction, TBM_GETPOS, 0, 0);
    double friction = frictionPos / 100.0;
    SetWindowText(hLabelFriction, formatDouble(friction).c_str());
    
    int accelPos = SendMessage(hTrackAcceleration, TBM_GETPOS, 0, 0);
    double acceleration = accelPos / 10.0;
    SetWindowText(hLabelAcceleration, formatDouble(acceleration, 1).c_str());
    
    int velocityPos = SendMessage(hTrackMaxVelocity, TBM_GETPOS, 0, 0);
    SetWindowText(hLabelMaxVelocity, std::to_wstring(velocityPos).c_str());
}

void MainWindow::LoadSettings() {
    SettingsManager settings;
    
    int inertia = static_cast<int>(settings.GetDouble("inertia", 0.92) * 100);
    SendMessage(hTrackInertia, TBM_SETPOS, TRUE, inertia);
    
    int friction = static_cast<int>(settings.GetDouble("friction", 0.95) * 100);
    SendMessage(hTrackFriction, TBM_SETPOS, TRUE, friction);
    
    int acceleration = static_cast<int>(settings.GetDouble("acceleration", 1.5) * 10);
    SendMessage(hTrackAcceleration, TBM_SETPOS, TRUE, acceleration);
    
    int maxVelocity = static_cast<int>(settings.GetDouble("maxVelocity", 50.0));
    SendMessage(hTrackMaxVelocity, TBM_SETPOS, TRUE, maxVelocity);
    
    SendMessage(hCheckHorizontal, BM_SETCHECK, 
                settings.GetBool("enableHorizontal", true) ? BST_CHECKED : BST_UNCHECKED, 0);
    
    SendMessage(hCheckVertical, BM_SETCHECK,
                settings.GetBool("enableVertical", true) ? BST_CHECKED : BST_UNCHECKED, 0);
    
    SendMessage(hCheckStartup, BM_SETCHECK,
                settings.GetBool("startWithWindows", false) ? BST_CHECKED : BST_UNCHECKED, 0);
    
    UpdateControls();
}

void MainWindow::SaveSettings() {
    SettingsManager settings;
    
    int inertiaPos = SendMessage(hTrackInertia, TBM_GETPOS, 0, 0);
    settings.SetDouble("inertia", inertiaPos / 100.0);
    
    int frictionPos = SendMessage(hTrackFriction, TBM_GETPOS, 0, 0);
    settings.SetDouble("friction", frictionPos / 100.0);
    
    int accelPos = SendMessage(hTrackAcceleration, TBM_GETPOS, 0, 0);
    settings.SetDouble("acceleration", accelPos / 10.0);
    
    int velocityPos = SendMessage(hTrackMaxVelocity, TBM_GETPOS, 0, 0);
    settings.SetDouble("maxVelocity", static_cast<double>(velocityPos));
    
    settings.SetBool("enableHorizontal", 
        SendMessage(hCheckHorizontal, BM_GETCHECK, 0, 0) == BST_CHECKED);
    
    settings.SetBool("enableVertical",
        SendMessage(hCheckVertical, BM_GETCHECK, 0, 0) == BST_CHECKED);
    
    settings.SetBool("startWithWindows",
        SendMessage(hCheckStartup, BM_GETCHECK, 0, 0) == BST_CHECKED);
    
    settings.SaveSettings();
    
    // Apply to scroll manager
    ScrollManager::ScrollManager::ScrollSettings scrollSettings;
    scrollSettings.inertia = settings.GetDouble("inertia");
    scrollSettings.friction = settings.GetDouble("friction");
    scrollSettings.acceleration = settings.GetDouble("acceleration");
    scrollSettings.maxVelocity = settings.GetDouble("maxVelocity");
    scrollSettings.enableHorizontal = settings.GetBool("enableHorizontal");
    scrollSettings.enableVertical = settings.GetBool("enableVertical");
    
    ScrollManager::GetInstance().SetSettings(scrollSettings);
}