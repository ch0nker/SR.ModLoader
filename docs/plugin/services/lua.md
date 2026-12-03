# Lua Service
For this service to work properly make sure that your project has lua 5.1 installed.

## Service Struct
The codeblock below describes the service struct for the "Lua" service.
```cpp
using on_create_callback = int(*)(void* lua_state);

struct LuaService {
    void(*on_create_state)(std::string name, on_create_callback callback);
};
```

## Functions
Below is a list of the service functions along with an example.

## on_create_state
This function adds a callback that'll run when a new state is created.

### Arguments
| Type | Name | Description |
| ---- | ---- | ----------- |
| const char\* | name | The state that you want your callback to be called on the creation of. |
| int(\*)(void\* state) | callback | The callback you want to be ran. |

### States
- `game`: This state is mostly what you'd want to use unless you want to add something to vint.
- `interface`: The vint state which is used for all of the ui stuff you see in game.

### Example
```cpp
extern "C" {
#include "lua.h"
#include "lauxlib.h"
}

int custom_function(lua_State* L) {
    const char* string = luaL_checkstring(L, 1);
    std::cout << string << std::endl;
    return 0;
}

int main() {
    LuaService* lua_service = reinterpret_cast<LuaService*>(
                                metadata.get_service("Lua"));
    if (!lua_service) {
        std::cout << "[!] Failed to get lua service.\n";
        return EXIT_FAILURE;
    }

    lua_service->on_create_state("game", [](void* state) -> int {
        lua_State* L = reinterpret_cast<lua_State*>(state);

        lua_pushcfunction(L, custom_function);
        lua_setglobal(L, "single_print");

        return 0;
    });

    return EXIT_SUCCESS;
}
```
