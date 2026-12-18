#pragma once


#include <core/Path.hpp>
#include <core/Logger.hpp>

#include "CustomColorsFile.hpp"
#include "Misc.hpp"
#include "Environment.hpp"
#include "VehicleManager.hpp"


class ModMenu
{
private:
    ModMenu();

public:
    static ModMenu& Get();

public:
    void Load();
    void Unload();

private:
    void DeferredLoad();

    void RenderMenu();

private:
    static constexpr char k_Name[] = "Mod Menu";
    static constexpr char k_Version[] = "2.0.0";
    static constexpr char k_Author[] = "PISros0724 (Matty)";
    static constexpr char k_DirectoryPath[] = "mod-menu\\";

    static ModMenu s_Instance;

private:
    Core::Logger m_Logger;

    Core::Path m_ConfigDirectoryPath;

    CustomColorsFile m_CustomColorsFile;

    Misc m_Misc;
    Environment m_Environment;
    VehicleManager m_VehicleManager;
};
