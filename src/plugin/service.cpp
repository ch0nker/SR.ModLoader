//#include "plugin.hpp"

#include "plugin/service.h"
//#include "plugin/file.h"
#include "plugin/lua.h"

#include <map>

std::map<std::string, void*> services = {
    {"Lua", (void*)&lua_service},
    //{"File", (void*)&file_service}
};

void* GetService(const char* name) {
    auto found = services.find(name);
    if(found == services.end())
        return nullptr;

    return found->second;
}
