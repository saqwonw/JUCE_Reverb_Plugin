#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_core/juce_core.h>

class Delay{

    int delaySamples;
    float feedback;
    juce::AudioBuffer<float> delayBuffer;
    int writePosition = 0;

public:
    Delay(int d, float f)
        : delaySamples(d), feedback(f){} 
    void applyEffect(juce::AudioBuffer<float>& buffer); 
    void prepare(double sampleRate, int numChannels);
};
