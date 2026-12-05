#pragma once


#include <core/Pointer.hpp>


class Misc
{
public:
    void HandleGameStateIO(Core::Pointer gameEventQueue, Core::Pointer gameActionQueue);
    void UpdateHUD();

    void RenderMenu();

private:
    bool m_PauseSimulation = false;
    bool m_UnpauseSimulation = false;

    bool m_HideHUD = false;
    bool m_ShowHUD = false;
};
