#include "Delay.h"

// Delay::void applyEffect(juce::AudioBuffer<float>& buffer, int delaySamples, float feedback) 
// {
//     for(int channel = 0; channel < buffer.getNumChannels(); channel++)
//     {

//         float* samples = buffer.getWritePointer(channel);

//         for(int i = delaySamples; i < buffer.getNumSamples(); i++)
//         {
//             samples[i] += samples[i - delaySamples] * feedback;
//         }
//     }
// }
void Delay::applyEffect(juce::AudioBuffer<float>& buffer)
{
    for (int sample = 0; sample < buffer.getNumSamples(); sample++)
    {
        int readPosition = writePosition - delaySamples;

        //wrap readPosition if needed
        
        if(readPosition < 0)
        {
            readPosition += delayBuffer.getNumSamples(); 
        }
        for(int channel = 0; channel < buffer.getNumChannels(); channel++)
        {
            //get input sample
            float inputSample = buffer.getSample(channel, sample);
            //get delayed sample
            float delaySample = delayBuffer.getSample(channel, readPosition);
            //
            //create output sample
            float outputSample = inputSample + delaySample;
            //
            //save into delayBuffer
            delayBuffer.setSample(channel, writePosition, inputSample + (delaySample * feedback));
            //
            //write output back to buffer
            buffer.setSample(channel, sample, outputSample);
        }

        writePosition += 1;
        if(writePosition >= delayBuffer.getNumSamples())
        {
            writePosition = 0;
        }
        //move write position forward
        //
        //wrap writePosition if needed
    }
}


void Delay::prepare(double sampleRate, int numChannels)
{
    //Choose the delay time
    double maxDelayTimeSeconds = 2.0;

    //Convert it to samples
    int maxDelaySamples = static_cast<int>(sampleRate * maxDelayTimeSeconds);
    
    //Set the size of the buffer
    delayBuffer.setSize(numChannels, maxDelaySamples);

    //Ensure buffer is empty at start. So old mem doesnt get used in audio
    delayBuffer.clear();

    //Start writing from the beginning of the buffer
    writePosition = 0;

}
