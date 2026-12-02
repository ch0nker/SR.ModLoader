#pragma once

#include "plugin.hpp"

void OnCreateState(const char* name, create_state_callback callback);

inline LuaService lua_service = {
    .on_create_state = OnCreateState,
};
