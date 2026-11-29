#pragma once

#include "allocator.hpp"

class mempool : public allocator {
public:
    std::uint8_t* last_alloc;
    std::uint8_t* pool;
    std::uint64_t max_size;
    std::uint64_t def_align;
    volatile std::uint64_t current_pos;
    volatile std::uint64_t mark_pos;
    volatile std::uint64_t peak_usage;
};

static_assert(sizeof(mempool) == 0x70);
