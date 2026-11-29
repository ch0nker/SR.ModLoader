#pragma once

#include <string>
#include <cstdarg>
#include <cstddef>
#include <windows.h>

#define PLUGIN_VERSION 0x000011

using init_callback = int(*)();
using call_func = int(*)(std::string, void*, size_t);
using event_callback = int(*)(void*, size_t);

typedef struct {
    const char* name;
    const char* version;

    init_callback   init;
    event_callback  on_event;

    call_func       call_event;

    int plugin_version;
} PluginMetadata;


