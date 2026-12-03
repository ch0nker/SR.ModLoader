#include "mod.hpp"
#include "plugin.hpp"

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

void Mod::LoadPlugin(call_func call_event, get_service_func get_service) {
    fs::path plugins_dir = GetDirectory("plugin");
    if(!fs::is_directory(plugins_dir))
        return;

    for(const auto& entry : fs::recursive_directory_iterator(plugins_dir)) {
        fs::path path = entry.path();
        if(path.extension().string() != ".dll") {
            log << "[*] Skipping " << path.extension() << std::endl;
            continue;
        }

        const char* plugin_path = path.string().c_str();
        HINSTANCE pluginDLL = LoadLibraryA(plugin_path);
        if(!pluginDLL) {
            log << "[!] Failed to load " << path.string() << std::endl;
            FreeLibrary(pluginDLL);
            continue;
        }

        void* metadata_addr = (void*)GetProcAddress(pluginDLL, "metadata");
        if(!metadata_addr) {
            log << "[!] " << path << "is missing a metadata struct.\n";
            FreeLibrary(pluginDLL);
            continue;
        }

        PluginMetadata metadata{};
        size_t major_size = GetMajorSize((PluginMetadata*)metadata_addr);
        size_t target_size = sizeof(PluginMetadata);
        size_t copy_size = min_func(major_size, target_size);
        std::memcpy(&metadata, metadata_addr, copy_size);
        std::memset(metadata_addr, 0, major_size);

        if(!metadata.name) {
            log << "[!] " << path << " is missing a name\n";
            FreeLibrary(pluginDLL);
            continue;
        }

        metadata.call_event = call_event;
        metadata.get_service = get_service;

        std::memcpy(metadata_addr, &metadata, copy_size);

        plugin = reinterpret_cast<PluginMetadata*>(metadata_addr);

        log << "[*] Major size: " << major_size << std::endl;
        log << "[*] Plugin size: " << target_size << std::endl;
        log << "[*] Plugin registered: " << metadata.name << std::endl;

        if(metadata.init) {
            auto start = chrono::high_resolution_clock::now();
            metadata.init();
            auto delta = chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now() - start);
            log << "\tTook " << delta.count() << "ms to run.\n";
        }

        break;
    }
}
