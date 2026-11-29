#pragma once

#include <cstdint>

class allocator {
public:
    virtual void _slot00() = 0;
    virtual void _slot01() = 0;
    virtual void _slot02() = 0;
    virtual void _slot03() = 0;
    virtual void _slot04() = 0;
    virtual void _slot05() = 0;
    virtual void _slot06() = 0;
    virtual void _slot07() = 0;
    virtual void _slot08() = 0;
    virtual void _slot09() = 0;
    virtual void _slot10() = 0;
    virtual void _slot11() = 0;
    virtual void _slot12() = 0;
    virtual void _slot13() = 0;
    virtual void _slot14() = 0;
    virtual void _slot15() = 0;
    virtual void _slot16() = 0;

    virtual void* alloc(std::uint64_t, std::uint64_t, const char*, int) = 0;

    virtual void _slot18() = 0;
    virtual void _slot19() = 0;
    virtual void _slot20() = 0;
    virtual void _slot21() = 0;
    virtual void _slot22() = 0;
    virtual void _slot23() = 0;
    virtual void _slot24() = 0;
    virtual void _slot25() = 0;
    virtual void _slot26() = 0;
    virtual void _slot27() = 0;
    virtual void _slot28() = 0;
    virtual void _slot29() = 0;

    virtual void free(void*, const char*, int) = 0;

    volatile bool m_locked;
    std::uint8_t _pad[3];
    volatile std::uint32_t m_lock_id;
    std::uint32_t m_flags;
    char m_name[32];
    volatile std::uint32_t m_thread_id;
};

static_assert(sizeof(allocator) == 0x38);

