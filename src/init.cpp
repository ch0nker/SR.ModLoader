#include <cstdio>
#include <string>
#include <windows.h>

#include "modloader.hpp"

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    if(ul_reason_for_call == DLL_PROCESS_ATTACH) {
        std::wstring cmd = GetCommandLineW();
        if(cmd.find(L"-debug") != std::wstring::npos) {
            FILE* pFile = nullptr;
            AllocConsole();
            freopen_s(&pFile, "CONOUT$", "w", stdout);
        }

        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, [](LPVOID) -> DWORD {
                loader.Init();
                return 0;
        }, nullptr, 0, nullptr); 
    }
    return TRUE;
}
