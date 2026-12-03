#pragma once

#include <chrono>
#include <vector>
#include <string>
#include <cstdarg>
#include <cstddef>
#include <iostream>
#include <windows.h>
#include <filesystem>
#include <unordered_map>

#include "plugin.hpp"
#include "logger.hpp"

namespace fs = std::filesystem;
namespace chrono = std::chrono;

struct ModuleDeleter {
    void operator()(HMODULE m) const { if(m) FreeLibrary(m); }
};
using ModulePtr = std::unique_ptr<std::remove_pointer_t<HMODULE>, ModuleDeleter>;

class Mod {
private:
    std::string name;
    std::string version;
    std::string description;
    fs::path    directory;
    Plugin*     plugin = nullptr;
    HMODULE     plugin_module = nullptr;
    Logger      log;

    std::unordered_map<std::string, std::string>    files = {};
    std::unordered_map<std::string, fs::path>       directories = {};
    std::unordered_map<std::string, fs::path>       lua_directories = {};

public:
    Mod(std::string name = "Unknown",
        std::string description = "No description given.",
        std::string version = "1.0.0")
        : name(std::move(name)),
          version(std::move(version)),
          description(std::move(description)) {
        if(this->name != "Unknown")
            log.Open(this->name);
    }

    Mod(const Mod&) = delete;
    Mod& operator=(const Mod&) = delete;
    Mod(Mod&&) = default;
    Mod& operator=(Mod&&) = default;

    void SetLuaDirectory(std::string name, fs::path path);
    void SetDirectory(std::string name, fs::path path);
    void SetDirectory(fs::path path);

    void SetName(std::string value);
    void SetDescription(std::string value);
    void SetVersion(std::string value);

    std::string GetName();
    std::string GetDescription();
    std::string GetVersion();

    fs::path GetDirectory();
    fs::path GetDirectory(std::string name);
    fs::path GetLuaDirectory(std::string name);

    PluginMetadata* GetPlugin();

    const std::unordered_map<std::string, std::string>& GetFiles();
    std::vector<fs::path> GetLuaFiles(std::string name);
    bool BuildFiles();
    const char* FindFile(const char* filename);

    bool TryLoadPlugin(fs::path path, call_func call_event, get_service_func get_service);
    void LoadPlugin(call_func call_event, get_service_func get_service); 
};
