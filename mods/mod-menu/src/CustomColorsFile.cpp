#include <exception>
#include <span>
#include <string>
#include <array>

#include <vendor/yaml-cpp.hpp>

#include <core/Path.hpp>
#include <core/Logger.hpp>
#include <core/File.hpp>

#include "CustomColorsFile.hpp"


CustomColorsFile::CustomColorsFile(Core::Path configDirectoryPath, const Core::Logger& logger)
    :
    m_FilePath(configDirectoryPath.Append("custom-colors.yaml")),
    m_Logger(logger)
{
}

std::span<CustomColorsFile::CustomColor> CustomColorsFile::GetCustomColors()
{
    return m_CustomColors;
}

void CustomColorsFile::AddCustomColor(const CustomColor& customColor)
{
    m_CustomColors.push_back(customColor);
}

void CustomColorsFile::Load()
{
    try
    {
        YAML::Node yaml = YAML::Load(
            Core::File(m_FilePath, Core::File::Mode::Read, m_Logger).ReadAsText()
        );

        m_CustomColors.clear();
        for (YAML::Node customColorNode : yaml["CustomColors"])
        {
            CustomColor customColor = {};
            customColor.Name = customColorNode["Name"].as<std::string>(customColor.Name);
            customColor.PaintColor = customColorNode["PaintColor"].as<std::array<float, 3>>(customColor.PaintColor);
            customColor.PaintColorIntensity = customColorNode["PaintColorIntensity"].as<std::array<float, 3>>(customColor.PaintColorIntensity);
            customColor.PearlColor = customColorNode["PearlColor"].as<std::array<float, 3>>(customColor.PearlColor);
            customColor.PearlColorIntensity = customColorNode["PearlColorIntensity"].as<std::array<float, 3>>(customColor.PearlColorIntensity);
            m_CustomColors.push_back(customColor);
        }

        m_Logger.Info("Loaded %s.", k_Name);
    }
    catch (const std::exception& ex)
    {
        m_Logger.Warning("Failed to load %s. exception: %s", k_Name, ex.what());
    }
}

void CustomColorsFile::Save() const
{
    try
    {
        YAML::Node yaml;

        for (const CustomColor& customColor : m_CustomColors)
        {
            YAML::Node customColorNode;
            customColorNode["Name"] = customColor.Name;
            customColorNode["PaintColor"] = customColor.PaintColor;
            customColorNode["PaintColorIntensity"] = customColor.PaintColorIntensity;
            customColorNode["PearlColor"] = customColor.PearlColor;
            customColorNode["PearlColorIntensity"] = customColor.PearlColorIntensity;
            yaml["CustomColors"].push_back(customColorNode);
        }

        Core::File(m_FilePath, Core::File::Mode::Write, m_Logger).WriteAsText(
            YAML::Dump(yaml)
        );

        m_Logger.Info("Saved %s.", k_Name);
    }
    catch (const std::exception& ex)
    {
        m_Logger.Warning("Failed to save %s. exception: %s", k_Name, ex.what());
    }
}
