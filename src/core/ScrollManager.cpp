#include "ScrollManager.h"
#include "../Utils/MathUtils.h"
#include "../Utils/Logger.h"
#include <cmath>
#include <thread>
#include <chrono>

#include <algorithm>  // Add this
using namespace std::chrono;  // Add this

class ScrollManager::Impl {
public:
    Impl() : isRunning(false), isEnabled(true) {}
    ~Impl() { Stop(); }

    bool Initialize() {
        if (!SetHook()) {
            LOG_ERROR("Failed to set mouse hook");
            return false;
        }
        
        StartScrollThread();
        LOG_INFO("ScrollManager initialized successfully");
        return true;
    }

    void Shutdown() {
        Stop();
        RemoveHook();
    }

    void SetSettings(const ScrollSettings& newSettings) {
        settings = newSettings;
    }

    ScrollSettings GetSettings() const {
        return settings;
    }

    void Enable(bool enable) {
        isEnabled = enable;
    }

    bool IsEnabled() const {
        return isEnabled;
    }

private:
    ScrollSettings settings;
    std::atomic<bool> isRunning;
    std::atomic<bool> isEnabled;
    std::thread scrollThread;
    HHOOK mouseHook = nullptr;
    
    struct ScrollState {
        double velocityX = 0.0;
        double velocityY = 0.0;
        double positionX = 0.0;
        double positionY = 0.0;
        bool isScrolling = false;
    } scrollState;

    bool SetHook() {
        mouseHook = SetWindowsHookEx(WH_MOUSE_LL, MouseProc, GetModuleHandle(nullptr), 0);
        return mouseHook != nullptr;
    }

    void RemoveHook() {
        if (mouseHook) {
            UnhookWindowsHookEx(mouseHook);
            mouseHook = nullptr;
        }
    }

    void StartScrollThread() {
        isRunning = true;
        scrollThread = std::thread([this]() { ScrollThreadFunc(); });
    }

    void Stop() {
        isRunning = false;
        if (scrollThread.joinable()) {
            scrollThread.join();
        }
    }

    void ScrollThreadFunc() {
        using namespace std::chrono;
        auto lastTime = steady_clock::now();

        while (isRunning) {
            auto currentTime = steady_clock::now();
            auto deltaTime = duration_cast<duration<double>>(currentTime - lastTime).count();
            lastTime = currentTime;

            UpdateScroll(deltaTime);
            
            std::this_thread::sleep_for(milliseconds(1));
        }
    }

    void UpdateScroll(double deltaTime) {
        if (!isEnabled || !scrollState.isScrolling) {
            return;
        }

        // Apply physics
        scrollState.velocityX *= settings.friction;
        scrollState.velocityY *= settings.friction;

        // Apply inertia
        scrollState.positionX += scrollState.velocityX * deltaTime * 60.0;
        scrollState.positionY += scrollState.velocityY * deltaTime * 60.0;

        // Generate scroll events
        int scrollX = static_cast<int>(scrollState.positionX);
        int scrollY = static_cast<int>(scrollState.positionY);

        if (abs(scrollX) > 0 || abs(scrollY) > 0) {
            SendScrollEvents(scrollX, scrollY);
            
            scrollState.positionX -= scrollX;
            scrollState.positionY -= scrollY;
        }

        // Check if scrolling should stop
        if (fabs(scrollState.velocityX) < 0.1 && fabs(scrollState.velocityY) < 0.1) {
            scrollState.isScrolling = false;
        }
    }

    void SendScrollEvents(int scrollX, int scrollY) {
        INPUT inputs[2] = {};
        int inputCount = 0;

        if (settings.enableHorizontal && scrollX != 0) {
            inputs[inputCount].type = INPUT_MOUSE;
            inputs[inputCount].mi.dwFlags = MOUSEEVENTF_HWHEEL;
            inputs[inputCount].mi.mouseData = static_cast<DWORD>(scrollX * WHEEL_DELTA);
            inputCount++;
        }

        if (settings.enableVertical && scrollY != 0) {
            inputs[inputCount].type = INPUT_MOUSE;
            inputs[inputCount].mi.dwFlags = MOUSEEVENTF_WHEEL;
            inputs[inputCount].mi.mouseData = static_cast<DWORD>(scrollY * WHEEL_DELTA);
            inputCount++;
        }

        if (inputCount > 0) {
            SendInput(inputCount, inputs, sizeof(INPUT));
        }
    }

    static LRESULT CALLBACK MouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
        if (nCode >= 0) {
            auto* pMouse = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);
            auto& instance = ScrollManager::GetInstance();
            auto* impl = instance.pImpl.get();

            if (wParam == WM_MOUSEWHEEL || wParam == WM_MOUSEHWHEEL) {
                int delta = GET_WHEEL_DELTA_WPARAM(pMouse->mouseData) / WHEEL_DELTA;
                
                if (impl->isEnabled) {
                    if (wParam == WM_MOUSEWHEEL) {
                        impl->scrollState.velocityY += delta * impl->settings.acceleration;
                        impl->scrollState.velocityY = MathUtils::Clamp(
                            impl->scrollState.velocityY, 
                            -impl->settings.maxVelocity, 
                            impl->settings.maxVelocity
                        );
                    } else {
                        impl->scrollState.velocityX += delta * impl->settings.acceleration;
                        impl->scrollState.velocityX = MathUtils::Clamp(
                            impl->scrollState.velocityX, 
                            -impl->settings.maxVelocity, 
                            impl->settings.maxVelocity
                        );
                    }
                    
                    impl->scrollState.isScrolling = true;
                    return 1; // Block original scroll
                }
            }
        }
        
        return CallNextHookEx(nullptr, nCode, wParam, lParam);
    }
};

// ScrollManager implementation
ScrollManager::ScrollManager() : pImpl(std::make_unique<Impl>()) {}
ScrollManager::~ScrollManager() = default;

bool ScrollManager::Initialize() { return pImpl->Initialize(); }
void ScrollManager::Shutdown() { pImpl->Shutdown(); }
void ScrollManager::SetSettings(const ScrollSettings& settings) { pImpl->SetSettings(settings); }
ScrollManager::ScrollSettings ScrollManager::GetSettings() const { return pImpl->GetSettings(); }
void ScrollManager::Enable(bool enable) { pImpl->Enable(enable); }
bool ScrollManager::IsEnabled() const { return pImpl->IsEnabled(); }

ScrollManager& ScrollManager::GetInstance() {
    static ScrollManager instance;
    return instance;
}