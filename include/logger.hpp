#pragma once

#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

inline fs::path log_directory = "logs";

class Logger {
private:
    std::ofstream file;
public:
    Logger() = default;

    explicit Logger(std::string name) {
        Open(name);
    }

    void Open(const std::string& name) {
        if (file.is_open())
            file.close();
    
        std::error_code ec;
        fs::create_directories(log_directory, ec);
    
        fs::path log_path = log_directory / (name + ".log");
    
        file.clear();
        file.open(log_path, std::ios::out | std::ios::trunc);
    }

    bool IsOpen() {
        return file.is_open();
    }

    template <typename T>
    Logger& operator<<(const T& value) {
        file << value;
        file.flush();
        return *this;
    }

    Logger& operator<<(std::ostream& (*manip)(std::ostream&)) {
        file << manip;
        file.flush();
        return *this;
    }
};
