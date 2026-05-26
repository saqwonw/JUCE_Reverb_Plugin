#include <juce_core/juce_core.h>

class ReverbSettings
{
public:

    void setRoomSize(float newRoomSize)
    {
        roomSize = newRoomSize;
    }

    void setDamping(float newDamping)
    {
        damping = newDamping;
    }

    void setWetLevel(float newWetLevel)
    {
        wetLevel = newWetLevel;
    }

    void printSettings()
    {
        juce::Logger::writeToLog("Reverb Settings:");
        juce::Logger::writeToLog("Room Size: " + juce::String(roomSize));
        juce::Logger::writeToLog("Damping: " + juce::String(damping));
        juce::Logger::writeToLog("Wet Level: " + juce::String(wetLevel));
    }

private:
    float roomSize = 0.5f;
    float damping = 0.5f;
    float wetLevel = 0.33f;

};



