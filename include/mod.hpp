#pragma once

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

class Mod {
private:
    std::string     name;
    std::string     version;
    std::string     description;
    fs::path        directory;
    PluginMetadata* plugin = nullptr;
    Logger          log;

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

    void SetLuaDirectory(std::string name, fs::path path) {
        lua_directories[name] = path;
    }

    void SetDirectory(std::string name, fs::path path) {
        directories[name] = path;
    }

    void SetDirectory(fs::path path) {
        directory = path;
    }

    void SetName(std::string value) {
        name = value;
        log.Open(value);
    }

    void SetDescription(std::string value) {
        description = value;
    }

    void SetVersion(std::string value) {
        version = value;
    }

    std::string GetName() {
        return name;
    }

    std::string GetDescription() {
        return description;
    }

    std::string GetVersion() {
        return version;
    }

    fs::path GetDirectory() {
        return directory;
    }

    fs::path GetDirectory(std::string name) {
        return directories[name];
    }

    fs::path GetLuaDirectory(std::string name) {
        auto find = lua_directories.find(name);
        if(find == lua_directories.end())
            return fs::path();

        return find->second;
    }

    PluginMetadata* GetPlugin() {
        return plugin;
    }

    const std::unordered_map<std::string, std::string>& GetFiles() {
        return files;
    }

    std::vector<fs::path> GetLuaFiles(std::string name) {
        std::vector<fs::path> files = {};

        fs::path lua_directory = GetLuaDirectory(name);

        for(const auto& entry : fs::recursive_directory_iterator(lua_directory))
            if(entry.is_regular_file())
                files.emplace_back(entry.path());

        return files;
    }
    
    bool BuildFiles() {
        if(name.empty())
            return false;

        fs::path content_directory = GetDirectory("replace");
        if(!fs::is_directory(content_directory))
            return false;

        for(const auto& entry : fs::recursive_directory_iterator(content_directory)) {
            auto path = entry.path();

            if(!entry.is_regular_file())
                continue;

            files[entry.path().filename().string()] = entry.path().string();
        }

        return true;
    };

    const char* FindFile(const char* filename) {
        auto it = files.find(filename);
        if(it == files.end())
            return nullptr;

        return it->second.c_str();
    };

    void LoadPlugin(call_func call_event) {
        fs::path plugins_dir = GetDirectory("plugin");
        if(!fs::is_directory(plugins_dir))
            return;

        for(const auto& entry : fs::recursive_directory_iterator(plugins_dir)) {
            fs::path path = entry.path();
            if(path.extension().string() != ".dll") {
                log << "[*] Skipping " << path.extension() << std::endl;
                continue;
            }

            HINSTANCE pluginDLL = LoadLibrary(path.string().c_str());
            if(!pluginDLL) {
                log << "[!] Failed to load " << path.string() << std::endl;
                continue;
            }

            PluginMetadata* metadata = (PluginMetadata*)GetProcAddress(pluginDLL, "metadata");
            if(!metadata) {
                log << "[!] Plugin is missing a metadata struct.\n";
                continue;
            }
            if(metadata->plugin_version != PLUGIN_VERSION) {
                log << "[!] " << pluginDLL << " version mismatch, please update.\n";
                continue;
            }
            if(!metadata->name) {
                log << "[!] " << pluginDLL << " is missing a name\n";
                continue;
            }

            plugin = metadata;
            metadata->call_event = call_event;

            if(metadata->init)
                metadata->init();

            break;
        }
    }
};
