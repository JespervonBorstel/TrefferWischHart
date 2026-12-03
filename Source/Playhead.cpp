/*
  ==============================================================================

    Playhead.cpp
    Created: 27 Nov 2026 2:33:00pm
    Author:  jborstel

  ==============================================================================
*/

#include "Playhead.h"
#include "juce_core/juce_core.h"

void Playhead::setIsActive(bool activeBool) { isActive = activeBool; }
void Playhead::setSampleBufferIndex(double i) { sampleBufferIndex = i; }
void Playhead::setWavesetArrayIndex(float i) { rootWavesetArrayIndex = i; }
void Playhead::setReadChannel(int channel) { readChannel = channel; }


bool Playhead::getIsActive() { return isActive; };
double Playhead::getSampleBufferIndex() { return sampleBufferIndex; };
float Playhead::getWavesetArrayIndex() { return rootWavesetArrayIndex; };
int Playhead::getReadChannel() { return readChannel; }

void Playhead::receiveNoteOn(int note) {

  const auto& arrays = wavesets.getWavesetArrays();
  if (readChannel < 0 || readChannel >= static_cast<int>(arrays.size()))
    return;

  const auto& channelWavesets = arrays[static_cast<size_t>(readChannel)];

  isActive = true;
  markedForNoteOff = false;

  // safety if wavesets dont exist
  const int count = static_cast<int>(channelWavesets.size());
  if (count == 0)
    return;

  // safety when Note is out of bounds
  const int noteClamped = juce::jlimit(0, 127, note);

  rootWavesetArrayIndex = noteClamped * (count - 1) / 127.0f;

  currentWavesetArrayIndex = rootWavesetArrayIndex;

  sampleBufferIndex = channelWavesets[rootWavesetArrayIndex].getStartSampleIndex();
}

void Playhead::receiveNoteOff() { markedForNoteOff = true;};

float Playhead::processSample(float step) {

  const auto& arrays = wavesets.getWavesetArrays();
  if (readChannel < 0 || readChannel >= static_cast<int>(arrays.size()))
    return 0;

  const auto& channelWavesets = arrays[static_cast<size_t>(readChannel)];
  Waveset waveset = channelWavesets[juce::truncatePositiveToUnsignedInt(currentWavesetArrayIndex) % channelWavesets.size()];

  auto bufferPointer = wavesets.passSampleBuffer();

  auto* channelData = bufferPointer->getReadPointer(readChannel);

  if (sampleBufferIndex < 0 || sampleBufferIndex > bufferPointer->getNumSamples())
    return 0;

  // what happens when a waveset is finished playing
  if (sampleBufferIndex > waveset.getEndSampleIndex() ||
      sampleBufferIndex < waveset.getStartSampleIndex()) {
    if (markedForNoteOff){
      markedForNoteOff = false;
      isActive = false;
      return 0;
    }

    currentWavesetArrayIndex += step;
    waveset = channelWavesets[juce::truncatePositiveToUnsignedInt(currentWavesetArrayIndex) % channelWavesets.size()];
    sampleBufferIndex = waveset.getStartSampleIndex();
  }

  float sample = channelData[static_cast<int>(sampleBufferIndex)];
  sampleBufferIndex++;
  return sample;
}
