#include "TrayIcon.h"
#include "../Utils/Logger.h"

TrayIcon::TrayIcon(HWND hParent, HINSTANCE hInstance) 
    : hParent(hParent), hInstance(hInstance) {
    
    ZeroMemory(&nid, sizeof(nid));
    nid.cbSize = sizeof(NOTIFYICONDATA);
    nid.hWnd = hParent;
    nid.uID = 100;
    nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid.uCallbackMessage = WM_TRAYICON;
    nid.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(101));
    wcscpy_s(nid.szTip, L"Smooth Scroll App");
}

TrayIcon::~TrayIcon() {
    Destroy();
}

bool TrayIcon::Create() {
    if (!isCreated) {
        if (Shell_NotifyIcon(NIM_ADD, &nid)) {
            isCreated = true;
            LOG_INFO("Tray icon created successfully");
            return true;
        } else {
            LOG_ERROR("Failed to create tray icon");
            return false;
        }
    }
    return true;
}

void TrayIcon::Destroy() {
    if (isCreated) {
        Shell_NotifyIcon(NIM_DELETE, &nid);
        isCreated = false;
        LOG_INFO("Tray icon destroyed");
    }
}

void TrayIcon::UpdateTooltip(const std::wstring& tooltip) {
    if (isCreated) {
        wcscpy_s(nid.szTip, tooltip.c_str());
        nid.uFlags = NIF_TIP;
        Shell_NotifyIcon(NIM_MODIFY, &nid);
    }
}

void TrayIcon::ShowBalloonTip(const std::wstring& title, const std::wstring& message, DWORD iconType) {
    if (isCreated) {
        nid.uFlags = NIF_INFO;
        wcscpy_s(nid.szInfoTitle, title.c_str());
        wcscpy_s(nid.szInfo, message.c_str());
        nid.dwInfoFlags = iconType;
        nid.uTimeout = 3000;
        
        Shell_NotifyIcon(NIM_MODIFY, &nid);
        
        // Reset for next time
        nid.szInfo[0] = L'\0';
        nid.szInfoTitle[0] = L'\0';
    }
}