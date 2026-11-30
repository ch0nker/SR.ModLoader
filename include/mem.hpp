#pragma once

#include <cstdint>

uintptr_t ResolveRip(uintptr_t base, const char* pattern,
                     int matchOffset = 0, int dispOffset = 3, int instrLen = 7);

template <typename T>
T* ResolveRipAs(uintptr_t base, const char* pattern,
                int matchOffset = 0, int dispOffset = 3, int instrLen = 7) {
    return reinterpret_cast<T*>(ResolveRip(base, pattern, matchOffset, dispOffset, instrLen));
}
