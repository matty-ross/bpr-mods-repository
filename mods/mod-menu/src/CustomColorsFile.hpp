#pragma once


#include <span>
#include <string>
#include <array>
#include <vector>

#include <core/Path.hpp>
#include <core/Logger.hpp>


class CustomColorsFile
{
public:
    struct CustomColor
    {
        std::string Name;
        std::array<float, 3> PaintColor;
        std::array<float, 3> PaintColorIntensity;
        std::array<float, 3> PearlColor;
        std::array<float, 3> PearlColorIntensity;
    };

public:
    CustomColorsFile(Core::Path configDirectoryPath, const Core::Logger& logger);

public:
    std::span<CustomColor> GetCustomColors();
    void AddCustomColor(const CustomColor& customColor);

    void Load();
    void Save() const;

private:
    static constexpr char k_Name[] = "custom colors";

private:
    Core::Path m_FilePath;

    std::vector<CustomColor> m_CustomColors;

    const Core::Logger& m_Logger;
};
