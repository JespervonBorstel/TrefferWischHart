/*
  ==============================================================================

    Playhead.cpp
    Created: 27 Nov 2026 2:33:00pm
    Author:  jborstel

  ==============================================================================
*/

#include "Playhead.h"

void Playhead::setIsActive(bool activeBool) { isActive = activeBool; }
void Playhead::setSampleBufferIndex(double i) { sampleBufferIndex = i; }
void Playhead::setWavesetArrayIndex(int i) { wavesetArrayIndex = i; }
void Playhead::setReadChannel(int channel) { readChannel = channel; }


bool Playhead::getIsActive() { return isActive; };
double Playhead::getSampleBufferIndex() { return sampleBufferIndex; };
int Playhead::getWavesetArrayIndex() { return wavesetArrayIndex; };
int Playhead::getReadChannel() { return readChannel; }

void Playhead::receiveNoteOn(int note) {

  const auto& arrays = wavesets.getWavesetArrays();
  if (readChannel < 0 || readChannel >= static_cast<int>(arrays.size()))
    return;

  const auto& channelWavesets = arrays[static_cast<size_t>(readChannel)];

  isActive = true;
  markedForNoteOff = false;
  wavesetArrayIndex = channelWavesets.size() * (static_cast<float>(note) / 127);
  sampleBufferIndex = channelWavesets[wavesetArrayIndex].getStartSampleIndex();
}

void Playhead::receiveNoteOff() { markedForNoteOff = true;};

float Playhead::processSample() {

  const auto& arrays = wavesets.getWavesetArrays();
  if (readChannel < 0 || readChannel >= static_cast<int>(arrays.size()))
    return 0;

  const auto& channelWavesets = arrays[static_cast<size_t>(readChannel)];
  Waveset waveset = channelWavesets[wavesetArrayIndex];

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
    }
    sampleBufferIndex = waveset.getStartSampleIndex();
  }

  float sample = channelData[static_cast<int>(sampleBufferIndex)];
  sampleBufferIndex++;
  return sample;
}
