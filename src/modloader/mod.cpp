#include "mod.hpp"
#include "plugin.hpp"
#include <exception>
#include <filesystem>

template<class T>
const T& min_func(const T& a, const T& b)
{
    return (b < a) ? b : a;
}

void Mod::SetLuaDirectory(std::string name, fs::path path) {
    lua_directories[name] = path;
}

void Mod::SetDirectory(std::string name, fs::path path) {
    directories[name] = path;
}

void Mod::SetDirectory(fs::path path) {
    directory = path;
}

void Mod::SetName(std::string value) {
    name = value;
    log.Open(value);
}

void Mod::SetDescription(std::string value) {
    description = value;
}

void Mod::SetVersion(std::string value) {
    version = value;
}

std::string Mod::GetName() {
    return name;
}

std::string Mod::GetDescription() {
    return description;
}

std::string Mod::GetVersion() {
    return version;
}

fs::path Mod::GetDirectory() {
    return directory;
}

fs::path Mod::GetDirectory(std::string name) {
    return directories[name];
}

fs::path Mod::GetLuaDirectory(std::string name) {
    auto find = lua_directories.find(name);
    if(find == lua_directories.end())
        return fs::path();

    return find->second;
}

PluginMetadata* Mod::GetPlugin() {
    return plugin;
}

const std::unordered_map<std::string, std::string>& Mod::GetFiles() {
    return files;
}

std::vector<fs::path> Mod::GetLuaFiles(std::string name) {
    std::vector<fs::path> files = {};

    fs::path lua_directory = GetLuaDirectory(name);

    log << "[*] Lua files:\n";
    for(const auto& entry : fs::recursive_directory_iterator(lua_directory))
        if(entry.is_regular_file()) {
            files.emplace_back(entry.path());
            log << entry.path().string() << std::endl;
        }

    return files;
}

bool Mod::BuildFiles() {
    if(name.empty())
        return false;

    fs::path content_directory = GetDirectory("replace");
    if(!fs::is_directory(content_directory))
        return false;

    log << "[*] Files:\n";
    for(const auto& entry : fs::recursive_directory_iterator(content_directory)) {
        auto path = entry.path();

        if(!entry.is_regular_file())
            continue;
        log << entry.path().string() << std::endl;
        files[entry.path().filename().string()] = entry.path().string();
    }

    return true;
};

const char* Mod::FindFile(const char* filename) {
    auto it = files.find(filename);
    if(it == files.end())
        return nullptr;

    return it->second.c_str();
};

bool Mod::TryLoadPlugin(fs::path path, call_func call_event, get_service_func get_service) {
    try {
        if(!fs::is_regular_file(path))
            return false;

        if(path.extension() != ".dll") {
            log << "[*] Skipping " << path << std::endl;
            return false;
        }

        ModulePtr dll(LoadLibraryW(path.c_str()));
        if(!dll) {
            log << "[!] Failed to load " << path << ": " << GetLastError() << std::endl;
            return false;
        }

        void* addr = (void*)GetProcAddress(dll.get(), "metadata");
        if(!addr)
            addr = (void*)GetProcAddress(dll.get(), "plugin");
        if(!addr) {
            log << "[!] " << path << " is missing a metadata/plugin struct.\n";
            return false;
        }

        Plugin* candidate = reinterpret_cast<Plugin*>(addr);

        size_t major_size = GetMajorSize(candidate);
        size_t copy_size = min_func(major_size, sizeof(Plugin));

        Plugin tmp {};
        std::memcpy(&tmp, candidate, copy_size);

        if(!tmp.name) {
            log << "[!] " << path << " is missing a name\n";
            return false;
        }

        tmp.call_event = call_event;
        tmp.get_service = get_service;

        std::memset(candidate, 0, major_size);
        std::memcpy(candidate, &tmp, copy_size);

        log << "[*] Plugin registered: " << candidate->name << std::endl;

        if(candidate->init) {
            auto start = chrono::high_resolution_clock::now();
            try {
                candidate->init();
                auto delta = chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now() - start);
                log << "\tTook " << delta.count() << "ms to run\n";
            } catch(const std::exception& e) {
                log << "[!] Init exception: " << e.what() << std::endl;
                return false;
            } catch(...) {
                log << "[!] Unknown init exception.\n";
                return false;
            }
        }

        plugin = candidate;
        plugin_module = dll.release();
        return true;
    } catch(const std::exception& e) {
        log << "[!] Plugin exception: " << e.what() << std::endl;
    } catch(...) {
        log << "[!] Unknown plugin exception.\n";
    }
    return false;
}

void Mod::LoadPlugin(call_func call_event, get_service_func get_service) {
    fs::path plugins_dir = GetDirectory("plugin");
    if(!fs::is_directory(plugins_dir))
        return;

    std::error_code err_code;
    fs::recursive_directory_iterator iter(plugins_dir, err_code), end;
    for(; !err_code && iter != end; iter.increment(err_code))
        if(TryLoadPlugin(iter->path(), call_event, get_service))
            break;

    if(err_code)
        log << "[!] Directory iteration exception: " << err_code.message() << std::endl; 
}
