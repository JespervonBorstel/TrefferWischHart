/*
  ==============================================================================

    Wavesets.cpp
    Created: 26 Nov 2026 2:11:38pm
    Author:  jespervonborstel

  ==============================================================================
*/

#include "Wavesets.h"

void Wavesets::registerFormats() {
    formatManager.registerBasicFormats();
}

bool Wavesets::loadFile (const juce::File& file)
{
    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));
    if (reader == nullptr)
        return false;

    auto newBuffer = std::make_shared<juce::AudioBuffer<float>> ((int) reader->numChannels,
                                                                 (int) reader->lengthInSamples);
    reader->read (newBuffer.get(), 0, (int) reader->lengthInSamples, 0, true, true);

    fileSampleRate = reader->sampleRate;
    std::atomic_store(
        &sampleBuffer,
        newBuffer); // swap; audio thread keeps its old copy until done

    Wavesets::analyseSampleBuffer();

    return true;
}


std::shared_ptr<const juce::AudioBuffer<float>> Wavesets::passSampleBuffer() const
{
    return std::atomic_load (&sampleBuffer);
}

double Wavesets::passFileSampleRate() const { return fileSampleRate; }

juce::AudioFormatManager& Wavesets::passFormatManager() { return formatManager; }

const std::vector<std::vector<Waveset>>& Wavesets::getWavesetArrays() const noexcept
{
    return wavesetArrays;
}

//===========================================================================


bool Wavesets::isZeroCrossing(float a, float b) {
    if((a * b) < 0)
        return true;
    else
        return false;
}

int Wavesets::countZeroCrossings(const int numChannel) {

    int counter = 0;
    int i = 1;
    bool isFirstZeroCrossing = true;
    const float *readPointer = sampleBuffer->getReadPointer(numChannel);
    const int numSamples = sampleBuffer->getNumSamples();

    while (i < numSamples) {
        if(isZeroCrossing(readPointer[i - 1], readPointer[i]) && isFirstZeroCrossing) {
            isFirstZeroCrossing = false;
            counter++;
            i++;
        }
        if(isZeroCrossing(readPointer[i - 1], readPointer[i]) && !isFirstZeroCrossing) {
            isFirstZeroCrossing = true;
            i++;
        }
        else i++;
    }
    return counter;
}

std::vector<int>
Wavesets::getZeroCrossingsArray(const int numZeroCossings,
                                const int numChannel) {

    std::vector<int> zeroCrossingsArray;
    zeroCrossingsArray.reserve(numZeroCossings);

    const float *readPointer = sampleBuffer->getReadPointer(numChannel);
    const int numSamples = sampleBuffer->getNumSamples();

    int i = 1;
    bool isFirstZeroCrossing = true;
    int index = 0;

    while (i < numSamples) {
      if (isZeroCrossing(readPointer[i - 1], readPointer[i]) &&
          isFirstZeroCrossing) {
          zeroCrossingsArray.push_back(i - 1);
          isFirstZeroCrossing = false;
          i++;
      }
      if(isZeroCrossing(readPointer[i - 1], readPointer[i]) && !isFirstZeroCrossing) {
          isFirstZeroCrossing = true;
          i++;
      }
      else i++;
    }
    return zeroCrossingsArray;
}

void Wavesets::reserveInArray(const int numZeroCrossings, const int numChannel) {
    if(numZeroCrossings > 1)
        wavesetArrays[numChannel].reserve(numZeroCrossings - 1);
}


void Wavesets::analyseSampleBuffer() {
  if (wavesetArrays.size() > 0) {
      wavesetArrays.clear();
        };

  wavesetArrays.reserve(sampleBuffer->getNumChannels());

  for (int i = 0; i < sampleBuffer->getNumChannels(); i++) {

      wavesetArrays.push_back(std::vector<Waveset>());
      int numZeroCrossings = countZeroCrossings(i);
      std::vector<int> zeroCrossingsArray =
          getZeroCrossingsArray(numZeroCrossings, i);

      reserveInArray(numZeroCrossings, i);

      for(int j = 0; j < (numZeroCrossings - 1); j++) {
          int k = j + 1;
          wavesetArrays[i].push_back(Waveset(zeroCrossingsArray[j] + 1, zeroCrossingsArray[k]));
      }
  }
}
