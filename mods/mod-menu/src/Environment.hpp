#pragma once


class Environment
{
public:
    void RenderMenu();

private:
    void ChangeTimeOfDay(int seconds, int duration) const;
    void ResetTimeOfDay() const;
    void ChangeWeather() const;
    void ResetWeather() const;

private:
    int m_TimeOfDayHours = 0;
    int m_TimeOfDayMinutes = 0;
    int m_TimeOfDayInSeconds = 0;
};
