#include "mod.hpp"
#include "plugin.hpp"
#include "pugixml.hpp"
#include "modloader.hpp"

#include "plugin/service.h"

#include <cstdlib>
#include <windows.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>

bool ModLoader::Init() {
    log.Open("ModLoader"); 
 
    if(!fs::exists(mods_directory))
        fs::create_directory(mods_directory);

    base = (uintptr_t)GetModuleHandle(NULL);
    if(MH_Initialize() != MH_OK) {
        log << "[!] Failed to initialize minhook.\n";
        return false;
    }

    if(!IdentifyGame()) {
        log << "[!] Failed to identify game.\n";
        return false;
    }
    log << "[*] Identified game: " << game << std::endl;

    if(!BuildFiles()) {
        log << "[!] Failed to build files\n";
        return false;
    }

    if(!InstallHooks()) {
        log << "[!] Failed to install hooks.\n";
        return false;
    }

    log << "[*] ModLoader initialized.\n";
    return true;
}

void ModLoader::AddCallback(std::string name, void* callback) {
    event_callbacks[name].emplace_back(callback);
}

const std::vector<void*> ModLoader::GetCallbacks(std::string name) {
    auto found = event_callbacks.find(name);
    if(found == event_callbacks.end())
        return {};

    return found->second;
}

void ModLoader::SetBase(uintptr_t new_base) {
    base = new_base;
}

std::string ModLoader::GetGame() {
    return game;
}

bool ModLoader::IdentifyGame() {
    // lazy check please don't add a file named srttr.exe to anywhere it isn't supposed to be :(
    if(fs::is_regular_file("SRTTR.exe")) {
        game = "SRTTR";
        return true;
    }

    if(fs::is_regular_file("SaintsRowIV.exe")) {
        game = "SRIV:RE";
        return true;
    }

    return false;
}

std::vector<fs::path> ModLoader::GetLuaFiles(std::string name) {
    std::vector<fs::path> result = {};
    for(const auto& [dir, mod] : mod_names) {
        fs::path directory = mod->GetLuaDirectory(name);
        if(!fs::is_directory(directory))
            continue;

        for(auto entry : fs::recursive_directory_iterator(directory)) {
            if(entry.path().extension() != ".lua")
                continue;

            result.emplace_back(entry.path());
        }
    }

    return result;
}

Mod ModLoader::ParseMod(fs::path path) {
    Mod result = {};

    pugi::xml_document doc;

    result.SetDirectory(path);

    fs::path manifest_path = path / "manifest.xml";

    if(!fs::is_regular_file(manifest_path)) {
        *this << "[*] Failed to find manifest. Treating the root directory as a replace directory.\n";
        result.SetName(path.filename().string());
        result.SetDirectory("replace", path);
        goto finish;
    }
    
    {
        pugi::xml_parse_result success = doc.load_file(manifest_path.c_str());
        if(!success) {
            *this << "[!] Failed to load " << path.string().c_str() << ": " << success.description() << " (offset " << success.offset << ")\n";
            result.SetDirectory("replace", path);
            goto finish;
        }
    }
    
    {
        pugi::xml_node mod = doc.child("Mod");
        pugi::xml_node name = mod.child("Name");
        pugi::xml_node version = mod.child("Version");
        pugi::xml_node description = mod.child("Description");

        result.SetName(name.text().as_string());
        result.SetDescription(description.text().as_string());
        result.SetVersion(version.text().as_string());

        for(pugi::xml_node directory : mod.child("Directories").children("Directory")) {
            std::string type = directory.attribute("type").as_string();
            fs::path dir_path = path / directory.text().as_string();

            if(type == "lua") {
                std::string state = directory.attribute("state").as_string();
                result.SetLuaDirectory(state, dir_path);
            } else result.SetDirectory(type, dir_path);
        };
    }

finish:
    result.BuildFiles();
    return result;
}

std::string ModLoader::GetFile(std::string filename) {
    auto it = files.find(filename);
    if(it == files.end())
        return filename;

    return it->second;
}

void ModLoader::AddModToLoadOrder(Mod& mod) { 
    std::ofstream order_file;
    order_file.open(load_order, std::ios::app);
    order_file << mod.GetDirectory().string() << std::endl;
}

const std::map<std::string, Mod*> ModLoader::GetMods() {
    return mod_names;
}

int CallFunction(const char* name, void* buf, size_t size);

bool ModLoader::ReadLoadOrder() {
    std::ifstream file(load_order);
    if(!file)
        return false;

    std::string line;
    while(std::getline(file, line)) {
        fs::path mod_path(line);
        if(mods.find(mod_path) != mods.end())
            continue;

        auto [it, inserted] = mods.try_emplace(mod_path, ParseMod(line));
        Mod& mod = it->second;
        mod_names[mod.GetName()] = &mod;

        const auto& mod_files = mod.GetFiles();
        for(const auto& [key, value] : mod_files)
            files[key] = value;

        mod.LoadPlugin(CallFunction, GetService);
    }

    log << "[*] Finished load order\n";

    return true;
}

bool ModLoader::BuildFiles() {
    ReadLoadOrder();

    std::ofstream order_file;
    order_file.open(load_order, std::ios::app);

    for(fs::directory_entry entry : fs::directory_iterator(mods_directory)) {
        if(!entry.is_directory())
            continue;

        fs::path path = entry.path();

        auto found_mod = mods.find(path);
        if(found_mod != mods.end())
            continue;

        auto [it, inserted] = mods.try_emplace(path, ParseMod(path));
        Mod& mod = it->second;
        mod_names[mod.GetName()] = &mod;

        const auto& mod_files = mod.GetFiles();
        for(const auto& [key, value] : mod_files)
            files[key] = value;

        mod.LoadPlugin(CallFunction, GetService);

        if(!order_file.is_open())
            continue;

        order_file << mod.GetDirectory().string() << std::endl;
    }

    log << "[*] Finished building file list\n";

    return true;
}

 int CallFunction(const char* name, void* buf, size_t size) {
    auto mods = loader.GetMods();
    auto found_mod = mods.find(name);
    if(found_mod == mods.end())
        return EXIT_FAILURE;

    Mod* mod = found_mod->second;
    if(!mod)
        return EXIT_FAILURE;

    PluginMetadata* plugin = mod->GetPlugin();
    if(!plugin)
        return EXIT_FAILURE;

    if(!plugin->on_event)
        return EXIT_FAILURE;
 
    return plugin->on_event(buf, size);
}


