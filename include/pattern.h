#pragma once

#define frame_hook_pattern "40 56 48 83 EC ? 48 89 5C 24 30 48 8D 35 ? ? ? ?"

#define SRIV_find_file              "48 89 5C 24 18 55 56 57 41 54 41 55 41 56 41 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 20 03 00 00"
#define SRIV_search_register_count  "39 2D ? ? ? ? 0F 86 ? ? ? ? 4D 63 C7"
#define SRIV_search_registery       "48 8D 15 ? ? ? ? 80 7C 8A 08 ?"
#define SRIV_create_lua_state       "48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 83 EC ? 83 3D ? ? ? ? ? 49 8B E9 49 8B F0"
#define SRIV_load_game_script       "40 53 48 83 EC ? B1 ? C6 05 ? ? ? ? ?"
#define SRIV_get_locale_string      "48 89 5C 24 18 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 20 02 00 00 48 8B FA 48 8B D9 48 85 C9 74 ? 33 D2 E8 ? ? ? ? 8B C8 E8 ? ? ? ? 48 85 C0 75 ? 8B 05 ? ? ? ? 48 8D 4C 24 26 89 44 24 20 33 D2 0F B7 05 ? ? ? ? 41 B8 ? ? ? ? 66 89 44 24 24 E8 ? ? ? ? 48 8D 4C 24 24 41 B8 ? ? ? ? 48 85 FF 74 ? 48 8B D7 FF 15 ? ? ? ?"
#define SRIV_load_script            "48 89 5C 24 08 57 48 83 EC ? 49 8B D8 48 8B FA E8 ? ? ? ? 84 C0 75 ?"

#define SRTTR_find_file             "40 57 41 54 41 55 41 56 41 57 48 83 EC ? 48 C7 44 24 20 ? ? ? ? 48 89 5C 24 68 48 89 6C 24 70 48 89 74 24 78 45 8B F9"
#define SRTTR_search_register_count "39 35 ? ? ? ? 0F 86 ? ? ? ? 4D 63 E7"
#define SRTTR_search_registery      "48 8D 15 ? ? ? ? 8B C5 48 8D 0C 40"
#define SRTTR_create_lua_state      "48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 83 EC ? 83 3D ? ? ? ? ?"
#define SRTTR_load_game_script      "48 89 5C 24 10 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 30 01 00 00 48 8B D9"
#define SRTTR_get_locale_string     "48 89 5C 24 18 57 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 33 C4 48 89 84 24 20 02 00 00 48 8B FA 48 8B D9 48 85 C9 74 ? 33 D2 E8 ? ? ? ? 8B C8 E8 ? ? ? ? 48 85 C0 75 ? 8B 05 ? ? ? ? 48 8D 4C 24 26 89 44 24 20 33 D2 0F B7 05 ? ? ? ? 41 B8 ? ? ? ? 66 89 44 24 24 E8 ? ? ? ? 48 8D 4C 24 24 41 B8 ? ? ? ? 48 85 FF 74 ? 48 8B D7 E8 ? ? ? ? 33 C0"
#define SRTTR_load_script           "48 89 5C 24 08 57 48 83 EC ? 49 8B D8 48 8B FA E8 ? ? ? ? 84 C0"

#include <cstdint>

uint8_t* PatternScan(void* module, const char* signature);
uint8_t* PatternScan(void* module, const char* signature, uintptr_t offset);
