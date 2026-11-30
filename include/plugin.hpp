#pragma once

#include <string>
#include <cstdarg>
#include <cstddef>
#include <unordered_map>
#include <windows.h>

#define PLUGIN_VERSION 0x000101

#define MAJOR_BIT_MASK 0xFFFF00
#define PLUGIN_MAJOR_VERSION (MAJOR_BIT_MASK & PLUGIN_VERSION)

inline static std::unordered_map<int, size_t> major_sizes = {
    {0x000000, 48},
};

using init_callback = int(*)();
using call_func = int(*)(std::string, void*, size_t);
using event_callback = int(*)(void*, size_t);
using get_service_func = void*(*)(std::string);

typedef struct {
    const char*      name;
    const char*      version;

    init_callback    init;
    event_callback   on_event;

    call_func        call_event;

    int              plugin_version;
    get_service_func get_service;
} PluginMetadata;

inline int GetPluginVersion(PluginMetadata* self) {
    return *(int*)(reinterpret_cast<uintptr_t>(self) + offsetof(PluginMetadata, plugin_version));
}

inline bool CheckVersion(PluginMetadata* self) {
    return (MAJOR_BIT_MASK & GetPluginVersion(self)) == PLUGIN_MAJOR_VERSION;
}

inline size_t GetMajorSize(PluginMetadata* self) {
    int major_version = (MAJOR_BIT_MASK & GetPluginVersion(self));
    auto found_size = major_sizes.find(major_version);
    if(found_size == major_sizes.end())
        return sizeof(PluginMetadata);
    return found_size->second;
}

//using create_state_callback = int(*)(void*);

//typedef struct {
//    void on_create_state(std::string name, create_state_callback callback);
//} LuaService;
