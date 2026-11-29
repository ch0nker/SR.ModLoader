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

            std::cout << "[*] Initialized minhook.\n";

            static ModLoader mod_loader = ModLoader(base);

            if(!mod_loader.IdentifyGame()) {
                std::cout << "[!] Failed to identify game.\n";
                break;
            }

            if(!mod_loader.BuildFiles()) {
                std::cout << "[!] Failed to build files\n";
                break;
            }

            if(!mod_loader.InstallHooks()) {
                std::cout << "[!] Failed to install hooks.\n";
                break;
            }

            std::cout << "[*] ModLoader initialized." << std::endl;


            break;
        }
        default:
            break;
    }
    return TRUE;
}
