#pragma once
#ifndef SETTINGS_MANAGER_H
#define SETTINGS_MANAGER_H

#include <string>
#include <unordered_map>
#include <windows.h>

class SettingsManager {
public:
    SettingsManager();
    ~SettingsManager();

    bool LoadSettings();
    bool SaveSettings();
    
    // Getters
    double GetDouble(const std::string& key, double defaultValue = 0.0) const;
    int GetInt(const std::string& key, int defaultValue = 0) const;
    bool GetBool(const std::string& key, bool defaultValue = false) const;
    std::string GetString(const std::string& key, const std::string& defaultValue = "") const;
    
    // Setters
    void SetDouble(const std::string& key, double value);
    void SetInt(const std::string& key, int value);
    void SetBool(const std::string& key, bool value);
    void SetString(const std::string& key, const std::string& value);
    
    void ResetToDefaults();

private:
    std::wstring GetConfigPath() const;
    std::unordered_map<std::string, std::string> settings;
};

#endif // SETTINGS_MANAGER_H