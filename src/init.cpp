#include <cstdio>
#include <iostream>
#include <windows.h>
#include <MinHook.h>

#include "modloader.hpp"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch(ul_reason_for_call) {
        case DLL_PROCESS_ATTACH:
        {
            FILE* pFile = nullptr;
            AllocConsole();
            freopen_s(&pFile, "CONOUT$", "w", stdout);

            uintptr_t base = (uintptr_t)GetModuleHandle(NULL);
            if(MH_Initialize() != MH_OK) {
                std::cout << "[!] Failed to initialize minhook.\n";
                break;
            }

            static ModLoader mod_loader = ModLoader(base);

            if(!mod_loader.IdentifyGame()) {
                mod_loader << "[!] Failed to identify game.\n";
                break;
            }

            if(!mod_loader.BuildFiles()) {
                mod_loader << "[!] Failed to build files\n";
                break;
            }

            if(!mod_loader.InstallHooks()) {
                mod_loader << "[!] Failed to install hooks.\n";
                break;
            }

            mod_loader << "[*] ModLoader initialized.\n";

            break;
        }
        default:
            break;
    }
    return TRUE;
}
