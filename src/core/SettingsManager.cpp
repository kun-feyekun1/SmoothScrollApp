#include "SettingsManager.h"
#include "../Utils/Logger.h"
#include <fstream>
#include <sstream>
#include <shlobj.h>
#include <filesystem>

SettingsManager::SettingsManager() {
    LoadSettings();
}

SettingsManager::~SettingsManager() {
    SaveSettings();
}

std::wstring SettingsManager::GetConfigPath() const {
    wchar_t appDataPath[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, appDataPath))) {
        std::wstring path(appDataPath);
        path += L"\\SmoothScrollApp\\config.ini";
        
        // Create directory if it doesn't exist
        std::filesystem::path dirPath = std::filesystem::path(path).parent_path();
        std::filesystem::create_directories(dirPath);
        
        return path;
    }
    return L"config.ini";
}

bool SettingsManager::LoadSettings() {
    std::wstring configPath = GetConfigPath();
    std::ifstream file(configPath);
    
    if (!file.is_open()) {
        LOG_WARN("Config file not found, using defaults");
        ResetToDefaults();
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            settings[key] = value;
        }
    }
    
    LOG_INFO("Settings loaded from: " + std::string(configPath.begin(), configPath.end()));
    return true;
}

bool SettingsManager::SaveSettings() {
    std::wstring configPath = GetConfigPath();
    std::ofstream file(configPath);
    
    if (!file.is_open()) {
        LOG_ERROR("Failed to open config file for writing: " + 
                  std::string(configPath.begin(), configPath.end()));
        return false;
    }
    
    for (const auto& [key, value] : settings) {
        file << key << "=" << value << "\n";
    }
    
    LOG_INFO("Settings saved to: " + std::string(configPath.begin(), configPath.end()));
    return true;
}

double SettingsManager::GetDouble(const std::string& key, double defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        try {
            return std::stod(it->second);
        } catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

int SettingsManager::GetInt(const std::string& key, int defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        try {
            return std::stoi(it->second);
        } catch (...) {
            return defaultValue;
        }
    }
    return defaultValue;
}

bool SettingsManager::GetBool(const std::string& key, bool defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        return it->second == "true" || it->second == "1";
    }
    return defaultValue;
}

std::string SettingsManager::GetString(const std::string& key, const std::string& defaultValue) const {
    auto it = settings.find(key);
    if (it != settings.end()) {
        return it->second;
    }
    return defaultValue;
}

void SettingsManager::SetDouble(const std::string& key, double value) {
    settings[key] = std::to_string(value);
}

void SettingsManager::SetInt(const std::string& key, int value) {
    settings[key] = std::to_string(value);
}

void SettingsManager::SetBool(const std::string& key, bool value) {
    settings[key] = value ? "true" : "false";
}

void SettingsManager::SetString(const std::string& key, const std::string& value) {
    settings[key] = value;
}

void SettingsManager::ResetToDefaults() {
    settings.clear();
    
    // Default settings
    SetDouble("inertia", 0.92);
    SetDouble("friction", 0.95);
    SetDouble("acceleration", 1.5);
    SetDouble("maxVelocity", 50.0);
    SetInt("scrollSteps", 10);
    SetBool("enableHorizontal", true);
    SetBool("enableVertical", true);
    SetBool("startWithWindows", false);
    SetBool("startMinimized", true);
}