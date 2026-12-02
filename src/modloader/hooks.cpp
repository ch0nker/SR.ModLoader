#include <cstddef>
#include <filesystem>
#include <iostream>

#include <MinHook.h>
#include <lua.h>

#include "modloader.hpp"
#include "mem.hpp"
#include "pattern.h"
#include "plugin.hpp"

typedef void*(__fastcall* FindFile_t)(void*, const char* filename,
                                    bool, unsigned int media_type);
FindFile_t OFFile = nullptr;
FindFile_t TFFile = nullptr;

typedef bool(__fastcall* LoadScript_t)(const char* filename, lua_State* L, void*);
LoadScript_t OLScript = nullptr;
LoadScript_t TLScript = nullptr;

typedef lua_State*(__fastcall* CreateLuaState_t)(const char* name, bool, void*, void*);
CreateLuaState_t OCLState = nullptr;
CreateLuaState_t TCLState = nullptr;

typedef struct registered_search {
    int32_t search_type;
    int32_t media_type;
    uint8_t enabled;
} registered_search;

uintptr_t game_base = 0;
bool loose_loaded = false;

lua_State* CreateLuaStateHook(const char* name, bool unk1, void* unk2, void* unk3) {
    lua_State* L = TCLState(name, unk1, unk2, unk3);
    if(!L) {
        loader << "[!] Failed to create lua state " << name << std::endl;
        goto finish;
    }

    {
        if(!strcmp(name, "game play"))
            name = "game";

        for(auto callback : loader.GetCallbacks(name)) {
            create_state_callback func = reinterpret_cast<create_state_callback>(callback);

            if(func)
                func(L);
        }
    }

    loader << "[*] Lua state \"" << name << "\" created.\n";

finish:
    return L;
}

void LoadScripts(std::string type, lua_State* L, void* unk1) {
    for(const auto path : loader.GetLuaFiles(type)) {
        std::string str_path = path.string();
        bool success = TLScript(str_path.c_str(), L, unk1);
        if(!success)
            loader << "[!] Failed to load " << str_path << std::endl;
    }
}

bool __fastcall LoadScriptHook(const char* filename, lua_State* L, void* unk1) {
    bool result = TLScript(filename, L, unk1);

    if(!strcmp(filename, "sr3_city.lua"))
        LoadScripts("game", L, unk1);
    else if(!strcmp(filename, "vdo_input_tracker.lua"))
        LoadScripts("interface", L, unk1);

    return result;
}

void* __fastcall FindFileHook(void* unk, const char* filename,
                             bool unk1, unsigned int media_type) {

    if(!loose_loaded) {
        const char* search_registery = loader.GetPattern("SearchRegistery");
        const char* search_register_count = loader.GetPattern("SearchRegisterCount");

        registered_search* searches = ResolveRipAs<registered_search>(game_base, search_registery);
        int* searches_count_ptr = ResolveRipAs<int>(game_base, search_register_count, 0, 2, 6);

        loader << "[*] Search Registery: " << std::hex << searches << ", " << std::hex << searches_count_ptr << std::endl;

        int searches_count = *searches_count_ptr;
        
        registered_search* hdd_search = nullptr;
        registered_search* first_search = &searches[searches_count - 1];

        for(int i = 0; i < searches_count; ++i) {
            registered_search* search = &searches[i];

            if(search->media_type != 0)
                continue;

            hdd_search = search;
            break;
        }

        loader << "[*] HDD Search:\n\tmedia: " << hdd_search->media_type << "\n\tsearch: " << hdd_search->search_type << std::endl;

        if(hdd_search) {
            if(hdd_search->search_type != 1)
                first_search = &searches[0];
            int old_m_type = hdd_search->media_type;
            int old_s_type = hdd_search->search_type;
            int old_enabled = hdd_search->enabled;

            hdd_search->media_type = first_search->media_type;
            hdd_search->search_type = first_search->search_type;
            hdd_search->enabled = first_search->enabled;

            first_search->media_type = old_m_type;
            first_search->search_type = old_s_type;
            first_search->enabled = old_enabled;

            loader << "[*] Applied loose file patch.\n";
        }
        loose_loaded = true;
    }

    std::string mod_file = loader.GetFile(filename);

    if(mod_file == filename)
        return TFFile(unk, filename, unk1, media_type);

    return TFFile(unk, mod_file.c_str(), unk1, 0);
}

const char* ModLoader::GetPattern(std::string name) {
    auto it = patterns.find(name);
    if(it == patterns.end())
        return NULL;

    std::tuple<const char*, const char*> game_patterns = it->second;

    if(game == "SRTTR")
        return std::get<0>(game_patterns);
    else if(game == "SRIV:RE")
        return std::get<1>(game_patterns);

    return NULL;
}

bool ModLoader::CreateHook(const char* name, void** original, void** detour, void** target) {
    const char* pattern = GetPattern(name);
    if(!pattern) {
        loader << "[!] Failed to find pattern " << name << std::endl;
        return false;
    }
    
    uintptr_t ptr = (uintptr_t)PatternScan((void*)base, pattern);
    if(!ptr) {
        loader << "[!] Failed to find " << name << std::endl;
        return false;
    }

    *original = (void*)ptr;

    if(MH_CreateHook(reinterpret_cast<LPVOID>(*original), reinterpret_cast<LPVOID*>(detour), reinterpret_cast<LPVOID*>(target)) != MH_OK) {
        loader << "[!] Failed to hook " << name << std::endl;
        return false;
    }

    if(MH_EnableHook(reinterpret_cast<LPVOID>(*original)) != MH_OK) {
        loader << "[!] Failed to enable " << name << " hook\n";
        return false;
    } else loader << "[*] Hooked " << name << std::endl;

    return true;
}

bool ModLoader::InstallHooks() {
    game_base = base;

    return CreateHook("FindFile", (void**)&OFFile, (void**)&FindFileHook, (void**)&TFFile) &&
        CreateHook("CreateLuaState", (void**)&OCLState, (void**)&CreateLuaStateHook, (void**)&TCLState) &&
        CreateHook("LoadScript", (void**)&OLScript, (void**)&LoadScriptHook, (void**)&TLScript);
}
