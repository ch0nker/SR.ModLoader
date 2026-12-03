#include "mem.hpp"
#include "pattern.h"

uintptr_t ResolveRip(uintptr_t base, const char* pattern,
                     int matchOffset, int dispOffset, int instrLen) {
    uintptr_t match = reinterpret_cast<uintptr_t>(PatternScan(reinterpret_cast<void*>(base), pattern));
    if (!match)
        return 0;
 
    uintptr_t instr = match + matchOffset;
    int32_t   disp  = *reinterpret_cast<int32_t*>(instr + dispOffset);
    return instr + instrLen + disp;
}
