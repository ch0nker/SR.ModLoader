#pragma once

#include "mod.hpp"
#include "pattern.h"
#include "logger.hpp"

#include <map>
#include <tuple>
#include <string>
#include <vector>
#include <cstdint>
#include <filesystem>

#include <MinHook.h>

namespace fs = std::filesystem;

class ModLoader {
private:
    uintptr_t base = 0;
    std::string game = "Unknown";

    fs::path mods_directory = "mods";
    fs::path load_order = mods_directory / "order.txt";

    std::map<std::string, std::vector<void*>> event_callbacks = {};

    std::map<fs::path, Mod> mods = {};
    std::map<std::string, Mod*> mod_names = {};
    std::map<std::string, std::string> files = {};

    std::map<std::string, std::tuple<const char*, const char*>> patterns = {
        {"FindFile", {SRTTR_find_file, SRIV_find_file}},
        {"SearchRegistery", {SRTTR_search_registery, SRIV_search_registery}},
        {"SearchRegisterCount", {SRTTR_search_register_count, SRIV_search_register_count}},
        {"LoadScript", {SRTTR_load_script, SRIV_load_script}},
        {"CreateLuaState", {SRTTR_create_lua_state, SRIV_create_lua_state}},
        {"GetLocaleString", {SRTTR_get_locale_string, SRIV_get_locale_string}},
    };

    Logger log;
public:
    ModLoader() {};

    bool Init();

    const char* GetPattern(std::string name);
    bool CreateHook(const char* name, void** original, void** detour, void** target);

    void SetBase(uintptr_t new_base);

    bool InstallHooks();
    bool IdentifyGame();
    std::string GetGame();

    const std::vector<void*> GetCallbacks(std::string name);
    void AddCallback(std::string name, void* callback);

    Mod ParseMod(fs::path path);

    bool ReadLoadOrder();
    void AddModToLoadOrder(Mod& mod);
    bool BuildFiles();

    const std::map<std::string, Mod*> GetMods();

    std::string GetFile(std::string filename);
    std::vector<fs::path> GetLuaFiles(std::string name);

    template <typename T>
    ModLoader& operator<<(const T& value) {
        log << value;
        return *this;
    }

    ModLoader& operator<<(std::ostream& (*manip)(std::ostream&)) {
        log << manip;
        return *this;
    }
};

inline ModLoader loader;
