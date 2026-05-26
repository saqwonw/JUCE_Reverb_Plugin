#include "Delay.h"

Delay::void applyEffect(juce::AudioBuffer<float>& buffer, int delaySamples, float feedback) 
{
    for(int channel = 0; channel < buffer.getNumChannels(); channel++)
    {

        float* samples = buffer.getWritePointer(channel);

        for(int i = delaySamples; i < buffer.getNumSamples(); i++)
        {
            samples[i] += samples[i - delaySamples] * feedback;
        }
    }
}
