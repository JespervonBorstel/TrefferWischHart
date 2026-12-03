/*
  ==============================================================================

    Parameters.h
    Created: 3 Dec 2026 2:03:39pm
    Author:  jborstel

  ==============================================================================
*/

#pragma once

#include "juce_audio_basics/juce_audio_basics.h"
#include "juce_audio_processors_headless/juce_audio_processors_headless.h"
#include <JuceHeader.h>

const juce::ParameterID gainParamID { "gain", 1 };
const juce::ParameterID stepParamID { "step", 1 };

class Parameters
{
public:

  Parameters(juce::AudioProcessorValueTreeState& apvts);

  static juce::AudioProcessorValueTreeState::ParameterLayout
        createParameterLayout();

  void update() noexcept;

  float gain = 0.0f;
  float step = 1.0f;

  void prepareToPlay(double sampleRate) noexcept;
  void reset() noexcept;
  void smoothen() noexcept;

private:
  juce::AudioParameterFloat *gainParam;
  juce::LinearSmoothedValue<float> gainSmoother;

  juce::AudioParameterFloat *stepParam;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Parameters);
};
