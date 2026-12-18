#include <Windows.h>

#include "ModMenu.hpp"


BOOL WINAPI DllMain(
    _In_ HINSTANCE hinstDLL,
    _In_ DWORD     fdwReason,
    _In_ LPVOID    lpvReserved
)
{
    switch (fdwReason)
    {
    case DLL_PROCESS_ATTACH:
        ModMenu::Get().Load();
        break;

    case DLL_PROCESS_DETACH:
        ModMenu::Get().Unload();
        break;
    }

    return TRUE;
}
