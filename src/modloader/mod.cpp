#include "mod.hpp"
#include "plugin.hpp"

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
    log.Clear();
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

    for(const auto& entry : fs::recursive_directory_iterator(lua_directory))
        if(entry.is_regular_file())
            files.emplace_back(entry.path());

    return files;
}

bool Mod::BuildFiles() {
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

const char* Mod::FindFile(const char* filename) {
    auto it = files.find(filename);
    if(it == files.end())
        return nullptr;

    return it->second.c_str();
};

void Mod::LoadPlugin(call_func call_event) {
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
            FreeLibrary(pluginDLL);
            continue;
        }

        void* metadata_addr = (void*)GetProcAddress(pluginDLL, "metadata");
        if(!metadata_addr) {
            log << "[!] Plugin is missing a metadata struct.\n";
            FreeLibrary(pluginDLL);
            continue;
        }

        PluginMetadata* metadata = new PluginMetadata {};
        size_t major_size = GetMajorSize((PluginMetadata*)metadata_addr);
        std::memcpy(metadata, metadata_addr, major_size); 

        if(!metadata->name) {
            log << "[!] " << pluginDLL << " is missing a name\n";
            FreeLibrary(pluginDLL);
            continue;
        }

        plugin = metadata;
        metadata->call_event = call_event;

        std::memcpy(metadata_addr, metadata, major_size);

        log << "[*] Major size: " << major_size << std::endl;
        log << "[*] Plugin size: " << sizeof(PluginMetadata) << std::endl;
        log << "[*] Plugin registered: " << metadata->name << std::endl;

        if(metadata->init) {
            auto start = chrono::high_resolution_clock::now();
            metadata->init();
            auto delta = chrono::duration_cast<chrono::milliseconds>(chrono::high_resolution_clock::now() - start);
            log << "\tTook " << delta.count() << "ms to run.\n";
        }

        free(metadata);

        break;
    }
}
