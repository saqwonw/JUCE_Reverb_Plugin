#include "Delay.h"
bool writeToFile(
    juce::AudioBuffer<float>& buffer,
    int sampleRate, 
    const juce::File& outputFile = juce::File::getCurrentWorkingDirectory().getChildFile("delay_test.wav"), 
    int bitsPerSample = 16, 
    juce::StringPairArray metaData = {}, 
    int quality = 0)
{
    juce::WavAudioFormat wavFormat;

    outputFile.deleteFile();

    std::unique_ptr<juce::FileOutputStream> os(outputFile.createOutputStream());

    if(os == nullptr)
        return false;

    std::unique_ptr<juce::AudioFormatWriter> writer(
            wavFormat.createWriterFor(
                os.get(),
                sampleRate,
                buffer.getNumChannels(),
                bitsPerSample,
                metaData,
                quality)
            );

    if(writer == nullptr)
        return false;

    os.release();
    
    writer->writeFromAudioSampleBuffer(buffer, 0, buffer.getNumSamples());

    return true;
}


int main()
{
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
    
    Delay delay(delaySamples, feedback);

    delay.applyEffect(buffer);
    
    if(writeToFile(buffer, sampleRate))
    {
        std::cout << "Successfully wrote to wave file" << std::endl;
    }
    else
    {
        std::cout << "Rejected write to wave file" << std::endl;
    }
 }





