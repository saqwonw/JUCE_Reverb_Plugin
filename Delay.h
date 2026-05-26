#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_core/juce_core.h>

class Delay{

    int delaySamples;
    float feedback;

public:
    Delay(int d, float f)
        : delaySamples(d), feedback(f){} 
    void applyEffect(juce::AudioBuffer<float>& buffer); 
};
