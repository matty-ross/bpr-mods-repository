#include <cstdint>
#include <exception>
#include <Windows.h>

#include <vendor/imgui.hpp>

#include <core/Pointer.hpp>
#include <mod-manager/ModManager.hpp>

#include "ModMenu.hpp"


ModMenu ModMenu::s_Instance;


ModMenu::ModMenu()
    :
    m_Logger(k_Name),
    m_ConfigDirectoryPath(ModManager::Get().GetConfigDirectoryPath().Append(k_DirectoryPath)),
    m_CustomColorsFile(m_ConfigDirectoryPath, m_Logger),
    m_VehicleManager(m_CustomColorsFile)
    //m_PatchOnEventUpdateWeather(Core::Pointer(0x00A290DC).GetAddress(), 4),
    //m_DetourDoUpdate
    //{
    //    .Target = Core::Pointer(0x00A41B95).GetAddress(),
    //    .Detour = &ModMenu::DetourDoUpdate,
    //},
    //m_DetourPreWorldUpdate
    //{
    //    .Target = Core::Pointer(0x00A2A512).GetAddress(),
    //    .Detour = &ModMenu::DetourPreWorldUpdate,
    //},
    //m_DetourUpdateHudFlow
    //{
    //    .Target = Core::Pointer(0x066ECB48).GetAddress(),
    //    .Detour = &ModMenu::DetourUpdateHudFlow,
    //},
    //m_DetourUpdateActiveRaceVehicleColors
    //{
    //    .Target = Core::Pointer(0x06A6DFFD).GetAddress(),
    //    .Detour = &ModMenu::DetourUpdateActiveRaceVehicleColors,
    //},
    //m_DetourCheckSwitchableBoost
    //{
    //    .Target = Core::Pointer(0x0099CF04).GetAddress(),
    //    .Detour = &ModMenu::DetourCheckSwitchableBoost,
    //},
{
}

ModMenu& ModMenu::Get()
{
    return s_Instance;
}

void ModMenu::Load()
{
    try
    {
        if (!ModManager::Get().CheckVersion(k_Version))
        {
            throw std::exception("Mod Manager and Mod versions mismatch.");
        }

        if (!m_ConfigDirectoryPath.Exists())
        {
            m_ConfigDirectoryPath.CreateDirectoryTree();
            m_Logger.Info("Created config directory. path: '%s'", m_ConfigDirectoryPath.GetPath());
        }

        m_CustomColorsFile.Load();

        auto deferredLoadThreadProc = [](LPVOID) -> DWORD
        {
            s_Instance.DeferredLoad();
            return 0;
        };
        HANDLE deferredLoadThreadHandle = CreateThread(nullptr, 0, deferredLoadThreadProc, nullptr, 0, nullptr);
        if (deferredLoadThreadHandle != NULL)
        {
            CloseHandle(deferredLoadThreadHandle);
        }

        //// Apply OnEventUpdateWeather patch.
        //{
        //    m_Logger.Info("Applying OnEventUpdateWeather patch...");

        //    m_PatchOnEventUpdateWeather.Apply("\xAC\x8D\xA2\x00");

        //    m_Logger.Info("Applied OnEventUpdateWeather patch.");
        //}

        //// Attach DoUpdate detour.
        //{
        //    m_Logger.Info("Attaching DoUpdate detour...");

        //    ModManager::Get().GetDetourHookManager().Attach(m_DetourDoUpdate);

        //    m_Logger.Info("Attached DoUpdate detour.");
        //}

        //// Attach PreWorldUpdate detour.
        //{
        //    m_Logger.Info("Attaching PreWorldUpdate detour...");

        //    ModManager::Get().GetDetourHookManager().Attach(m_DetourPreWorldUpdate);

        //    m_Logger.Info("Attached PreWorldUpdate detour.");
        //}

        //// Attach UpdateHudFlow detour.
        //{
        //    m_Logger.Info("Attaching UpdateHudFlow detour...");

        //    ModManager::Get().GetDetourHookManager().Attach(m_DetourUpdateHudFlow);

        //    m_Logger.Info("Attached UpdateHudFlow detour.");
        //}

        //// Attach UpdateActiveRaceVehicleColors detour.
        //{
        //    m_Logger.Info("Attaching UpdateActiveRaceVehicleColors detour...");

        //    ModManager::Get().GetDetourHookManager().Attach(m_DetourUpdateActiveRaceVehicleColors);

        //    m_Logger.Info("Attached UpdateActiveRaceVehicleColors detour.");
        //}

        //// Attach CheckSwitchableBoost detour.
        //{
        //    m_Logger.Info("Attaching CheckSwitchableBoost detour...");

        //    ModManager::Get().GetDetourHookManager().Attach(m_DetourCheckSwitchableBoost);

        //    m_Logger.Info("Attached CheckSwitchableBoost detour.");
        //}
    }
    catch (const std::exception& ex)
    {
        m_Logger.Error("%s", ex.what());
        MessageBoxA(NULL, ex.what(), k_Name, MB_ICONERROR);
    }
}

void ModMenu::Unload()
{
    try
    {
        m_CustomColorsFile.Save();
    }
    catch (const std::exception& ex)
    {
        m_Logger.Error("%s", ex.what());
        MessageBoxA(NULL, ex.what(), k_Name, MB_ICONERROR);
    }
}

//void ModMenu::OnDoUpdate()
//{
//    m_VehicleManager.OnDoUpdate();
//}
//
//void ModMenu::OnPreWorldUpdate(void* gameEventQueue, void* gameActionQueue)
//{
//    m_Misc.OnPreWorldUpdate(gameEventQueue, gameActionQueue);
//    m_VehicleManager.OnPreWorldUpdate(gameEventQueue, gameActionQueue);
//}
//
//void ModMenu::OnUpdateHudFlow()
//{
//    m_Misc.OnUpdateHudFlow();
//}
//
//void ModMenu::OnUpdateActiveRaceVehicleColors()
//{
//    m_VehicleManager.OnUpdateActiveRaceVehicleColors();
//}

void ModMenu::DeferredLoad()
{
    try
    {
        while (true)
        {
            Core::Pointer gameModule = 0x013FC8E0;
            if (gameModule.as<void*>() != nullptr)
            {
                int32_t mainGameFlowState = gameModule.deref().at(0xB6D4C8).as<int32_t>();
                if (mainGameFlowState == 6) // BrnGameMainFlowController::EMainGameFlowState::E_MGS_IN_GAME
                {
                    break;
                }
            }

            Sleep(1000);
        }

        m_VehicleManager.LoadVehicles();
        m_VehicleManager.LoadWheels();

        ModManager::Get().GetImGuiManager().AddMenu([]() { s_Instance.RenderMenu(); });
    }
    catch (const std::exception& ex)
    {
        m_Logger.Error("%s", ex.what());
        MessageBoxA(NULL, ex.what(), k_Name, MB_ICONERROR);
    }
}

void ModMenu::RenderMenu()
{
    if (ImGui::Begin(k_Name, nullptr, ImGuiWindowFlags_NoFocusOnAppearing))
    {
        ImGui::PushItemWidth(ImGui::GetWindowWidth() / 2.0f);

        ImGuiIO& io = ImGui::GetIO();
        ImGui::Text("Version     %s", k_Version);
        ImGui::Text("Author      %s", k_Author);
        ImGui::Text("Framerate   %.1f", io.Framerate);

        m_Misc.RenderMenu();
        m_Environment.RenderMenu();
        m_VehicleManager.RenderMenu();

        ImGui::PopItemWidth();
    }
    ImGui::End();
}

//__declspec(naked) void ModMenu::DetourDoUpdate()
//{
//    __asm
//    {
//        pushfd
//        pushad
//
//        mov ecx, offset s_Instance
//        call ModMenu::OnDoUpdate
//
//        popad
//        popfd
//
//        jmp dword ptr [s_Instance.m_DetourDoUpdate.Target]
//    }
//}
//
//__declspec(naked) void ModMenu::DetourPreWorldUpdate()
//{
//    __asm
//    {
//        pushfd
//        pushad
//
//        push esi // BrnGameState::GameStateModuleIO::BaseGameActionQueue<13312>*
//        push eax // BrnGameState::GameStateModuleIO::GameEventQueue*
//        mov ecx, offset s_Instance
//        call ModMenu::OnPreWorldUpdate
//
//        popad
//        popfd
//
//        jmp dword ptr [s_Instance.m_DetourPreWorldUpdate.Target]
//    }
//}
//
//__declspec(naked) void ModMenu::DetourUpdateHudFlow()
//{
//    __asm
//    {
//        pushfd
//        pushad
//
//        mov ecx, offset s_Instance
//        call ModMenu::OnUpdateHudFlow
//
//        popad
//        popfd
//
//        jmp dword ptr [s_Instance.m_DetourUpdateHudFlow.Target]
//    }
//}
//
//__declspec(naked) void ModMenu::DetourUpdateActiveRaceVehicleColors()
//{
//    __asm
//    {
//        pushfd
//        pushad
//
//        mov ecx, offset s_Instance
//        call ModMenu::OnUpdateActiveRaceVehicleColors
//
//        popad
//        popfd
//
//        jmp dword ptr [s_Instance.m_DetourUpdateActiveRaceVehicleColors.Target]
//    }
//}
//
//__declspec(naked) void ModMenu::DetourCheckSwitchableBoost()
//{
//    __asm
//    {
//        cmp byte ptr [s_Instance.m_VehicleManager.m_OverrideSwitchableBoost], 0
//        je _continue
//
//        // Set switchable boost flag.
//        or ecx, 0x100
//
//    _continue:
//        jmp dword ptr [s_Instance.m_DetourCheckSwitchableBoost.Target]
//    }
//}
