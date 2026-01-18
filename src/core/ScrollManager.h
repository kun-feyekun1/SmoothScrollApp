#pragma once
#ifndef SCROLL_MANAGER_H
#define SCROLL_MANAGER_H

#include <windows.h>
#include <atomic>
#include <memory>
#include <vector>
#include <functional>

class ScrollManager {
public:
    struct ScrollSettings {
        double inertia = 0.92;
        double friction = 0.95;
        double acceleration = 1.5;
        double maxVelocity = 50.0;
        int scrollSteps = 10;
        bool enableHorizontal = true;
        bool enableVertical = true;
    };

    ScrollManager();
    ~ScrollManager();

    bool Initialize();
    void Shutdown();
    
    void SetSettings(const ScrollSettings& settings);
    ScrollSettings GetSettings() const;
    
    void Enable(bool enable);
    bool IsEnabled() const;

    static ScrollManager& GetInstance();

private:
    class Impl;
    std::unique_ptr<Impl> pImpl;
};

#endif // SCROLL_MANAGER_H