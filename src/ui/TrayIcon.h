#pragma once
#ifndef TRAY_ICON_H
#define TRAY_ICON_H

#include <windows.h>
#include <string>

class TrayIcon {
public:
    TrayIcon(HWND hParent, HINSTANCE hInstance);
    ~TrayIcon();
    
    bool Create();
    void Destroy();
    void UpdateTooltip(const std::wstring& tooltip);
    void ShowBalloonTip(const std::wstring& title, const std::wstring& message, DWORD iconType = NIIF_INFO);

private:
    HWND hParent;
    HINSTANCE hInstance;
    NOTIFYICONDATA nid;
    bool isCreated = false;
};

#endif // TRAY_ICON_H