#pragma once

#include <cstdint>
#include "pattern.h"

inline uintptr_t ResolveRip(uintptr_t base, const char* pattern,
                            int matchOffset = 0, int dispOffset = 3, int instrLen = 7)
{
    uintptr_t match = reinterpret_cast<uintptr_t>(PatternScan(reinterpret_cast<void*>(base), pattern));
    if (!match)
        return 0;
 
    uintptr_t instr = match + matchOffset;
    int32_t   disp  = *reinterpret_cast<int32_t*>(instr + dispOffset);
    return instr + instrLen + disp;
}

template <typename T>
inline T* ResolveRipAs(uintptr_t base, const char* pattern,
                       int matchOffset = 0, int dispOffset = 3, int instrLen = 7)
{
    return reinterpret_cast<T*>(ResolveRip(base, pattern, matchOffset, dispOffset, instrLen));
}
