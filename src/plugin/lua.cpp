#include "plugin/lua.h"
#include "modloader.hpp"

void OnCreateState(const char* name, create_state_callback callback) {
    loader.AddCallback(name, reinterpret_cast<void*>(callback));
}
