#include <juce_core/juce_core.h>
#include "ReverbSettings.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_formats/juce_audio_formats.h>

int main()
{
    ReverbSettings settings;
    settings.setDamping(0.3f);
    settings.setDamping(0.3f);
    settings.setWetLevel(0.6f);
    settings.printSettings();

    const int sampleRate = 44100;
    const int lengthInSeconds = 3;
    const int totalSamples = sampleRate * lengthInSeconds;
    const int numChannels = 2;

    juce::AudioBuffer<float> buffer(numChannels, totalSamples);
    buffer.clear();

    //create a short click at the beginning
    buffer.setSample(0,0,1.0f);
    buffer.setSample(1, 0, 1.0f);

    const int delaySamples = sampleRate / 2; //half-second delay
    const float feedback = 0.5f;


    //Simple delay effect
    for (int channel = 0; channel < numChannels; channel++)
    {
        auto* samples = buffer.getWritePointer(channel);

        for (int i = delaySamples; i < totalSamples; i++)
        {
            samples[i] += samples[i - delaySamples] * feedback;
        }
    }

    juce::WavAudioFormat wavFormat;

    juce::File outputFile = juce::File::getCurrentWorkingDirectory().getChildFile("delay_test.wav");

    outputFile.deleteFile();
    
    std::unique_ptr<juce::FileOutputStream> outputStream(outputFile.createOutputStream());


    if(outputStream == nullptr)
    {
        return 1;
    }

    std::unique_ptr<juce::AudioFormatWriter> writer(
            wavFormat.createWriterFor(
                outputStream.get(),
                sampleRate,
                numChannels,
                16,
                {},
                0
                )
            );

    if (writer == nullptr)
    {
        return 1;
    }

    outputStream.release();

    writer->writeFromAudioSampleBuffer(buffer, 0, totalSamples);

    return 0;
}
