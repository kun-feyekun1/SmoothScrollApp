#pragma once
#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <windows.h>
#include <string>
#include <memory>

class MainWindow {
public:
    MainWindow();
    ~MainWindow();
    
    bool Create();
    void Show();
    void Hide();
    void Close();
    
    HWND GetHandle() const { return hWnd; }
    
    static MainWindow* GetInstance();

private:
    static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    
    void InitializeControls();
    void UpdateControls();
    void LoadSettings();
    void SaveSettings();
    
    HWND hWnd = nullptr;
    HINSTANCE hInstance = nullptr;
    
    // Controls
    HWND hTrackInertia = nullptr;
    HWND hTrackFriction = nullptr;
    HWND hTrackAcceleration = nullptr;
    HWND hTrackMaxVelocity = nullptr;
    HWND hCheckHorizontal = nullptr;
    HWND hCheckVertical = nullptr;
    HWND hCheckStartup = nullptr;
    HWND hBtnApply = nullptr;
    HWND hBtnReset = nullptr;
    HWND hBtnAbout = nullptr;
    
    // Labels
    HWND hLabelInertia = nullptr;
    HWND hLabelFriction = nullptr;
    HWND hLabelAcceleration = nullptr;
    HWND hLabelMaxVelocity = nullptr;
    
    std::unique_ptr<class TrayIcon> trayIcon;
};

#endif // MAIN_WINDOW_H