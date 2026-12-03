#pragma once

#include <cstdint>
#include <cstdarg>
#include <cstddef>
#include <unordered_map>
#include <windows.h>

#define PLUGIN_VERSION 0x000102

#define MAJOR_BIT_MASK 0xFFFF00
#define PLUGIN_MAJOR_VERSION (MAJOR_BIT_MASK & PLUGIN_VERSION)

inline static std::unordered_map<int, size_t> major_sizes = {
    {0x000000, 48},
};

using init_callback = int(*)();
using call_func = int(*)(const char*, void*, size_t);
using event_callback = int(*)(void*, size_t);
using get_service_func = void*(*)(const char*);

typedef struct {
    const char*      name;
    const char*      version;

    init_callback    init;
    event_callback   on_event;

    call_func        call_event;

    int              plugin_version;
    get_service_func get_service;
} PluginMetadata;

using Plugin = PluginMetadata;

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
    auto test = []() -> int {
        return 0;
    };
    return found_size->second;
}

////////////////////////////////////////
///            Lua Service           ///
////////////////////////////////////////
using create_state_callback = int(*)(void*);
using create_state_func = void(*)(const char*, create_state_callback); 

typedef struct LuaService {
    create_state_func on_create_state;
} LuaService;

////////////////////////////////////////
///           File Service           ///
////////////////////////////////////////

// SRTTR File
//typedef struct file_3r_t {
//    char     name[65];
//    char     path[257];
//    char     pad0[2];
//    int32_t  search_type;
//    int32_t  access_type;
//    char     pad1[4];
//    void*    handle;
//    int32_t  media_type;
//    int32_t  mode;
//    int32_t  error_code;
//    char     pad2[4];
//    uint64_t pos;
//    uint64_t size;
//    int64_t  max_write_size;
//    uint32_t flags;
//    char     pad3[4];
//} file_3r_t;
//
//// SRIV File
//typedef struct file_iv_t {
//    char     name[257];
//    char     path[257];
//    char     pad0[2];
//    int32_t  search_type;
//    int32_t  access_type;
//    char     pad1[4];
//    void*    handle;
//    int32_t  media_type;
//    int32_t  error_code;
//    uint64_t pos;
//    uint64_t size;
//    int64_t  max_write_size;
//    uint32_t flags;
//    char     pad2[4];
//    uint64_t base_offset;
//} file_iv_t;
//
//typedef struct file_t {
//    file_3r_t* file1;
//    file_iv_t* file2;
//
//    void* get() {
//        if(file1)
//            return reinterpret_cast<void*>(file1);
//        return reinterpret_cast<void*>(file2);
//    }
//
//    uint64_t size() {
//        if(file1)
//            return file1->size;
//        return file2->size;
//    }
//
//    uint64_t pos() {
//        if(file1)
//            return file1->pos;
//        return file2->pos;
//    }
//
//    char* name() {
//        if(file1)
//            return file1->name;
//        return file2->name;
//    }
//
//    char* path() {
//        if(file1)
//            return file1->path;
//        return file2->path;
//    }
//} file_t;
//
//enum file_seek_mode {
//    FILE_SEEK_SET,
//    FILE_SEEK_CURRENT,
//    FILE_SEEK_END
//};
//
//using on_open_callback = int(*)(const char*, std::function<int(void*)>);
//using open_func = file_t*(*)(const char*);
//using write_func = size_t(*)(file_t*, void*, size_t);
//using base_file_func = uint64_t(*)(file_t*);
//using seek_func = bool(*)(file_t*, int64_t, file_seek_mode);
//
//typedef struct FileService {
//    on_open_callback on_open;
//    on_open_callback on_open_extension;
//
//    open_func       open;
//    base_file_func  close;
//    write_func      write;
//    base_file_func  tell;
//    base_file_func  size;
//    seek_func       seek;
//} FileService;

