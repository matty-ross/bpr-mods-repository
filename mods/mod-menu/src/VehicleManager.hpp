#pragma once


#include <cstdint>
#include <string>
#include <vector>
#include <DirectXMath.h>

#include <core/Pointer.hpp>

#include "CustomColorsFile.hpp"


class VehicleManager
{
public:
    VehicleManager(CustomColorsFile& customColorsFile);

public:
    void Load();

    void HandleGameStateIO(Core::Pointer gameEventQueue, Core::Pointer gameActionQueue);

    void RenderMenu();

    void LoadVehicles();
    void LoadWheels();

private:
    struct Vehicle
    {
        uint64_t ID;
        std::string Name;
    };

    struct Wheel
    {
        uint64_t ID;
        std::string Name;
    };

private:
    void OverrideHoverMode();
    void OverrideColor();
    void SetOverriddenColorFromCustomColor(const CustomColorsFile::CustomColor& customColor);
    void AddOverriddenColorToCustomColorsFile(const char* name);

private:
    CustomColorsFile& m_CustomColorsFile;

    std::vector<Vehicle> m_Vehicles;
    bool m_ChangeVehicle = false;
    uint64_t m_NewVehicleID = 0;

    std::vector<Wheel> m_Wheels;
    bool m_ChangeWheel = false;
    uint64_t m_NewWheelID = 0;

    bool m_ReloadVehicle = false;

    bool m_ChangeVehicleDriver = false;

    bool m_OverrideSwitchableBoost = false;
    bool m_OverrideHoverMode = false;

    bool m_OverrideColor = false;
    DirectX::XMFLOAT3A m_OverridenPaintColor = { 0.0f, 0.0f, 0.0f };
    DirectX::XMFLOAT3A m_OverridenPaintColorIntensity = { 1.0f, 1.0f, 1.0f };
    DirectX::XMFLOAT3A m_OverridenPearlColor = { 0.0f, 0.0f, 0.0f };
    DirectX::XMFLOAT3A m_OverridenPearlColorIntensity = { 1.0f, 1.0f, 1.0f };

    bool m_ChangeBoost = false;
};
