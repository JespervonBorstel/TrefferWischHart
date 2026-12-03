/*
  ==============================================================================

    Parameters.cpp
    Created: 3 Dec 2026 2:03:39pm
    Author:  jborstel

  ==============================================================================
*/

#include "Parameters.h"

template <typename T>
static void castParameter(juce::AudioProcessorValueTreeState &apvts,
                          const juce::ParameterID &id, T &destination) {
    destination = dynamic_cast<T>(apvts.getParameter(id.getParamID()));
    jassert(destination);
}

Parameters::Parameters(juce::AudioProcessorValueTreeState& apvts)
{
  castParameter(apvts, gainParamID, gainParam);
  castParameter(apvts, stepParamID, stepParam);
}


juce::AudioProcessorValueTreeState::ParameterLayout Parameters::createParameterLayout()
{
  juce::AudioProcessorValueTreeState::ParameterLayout layout;


  layout.add(std::make_unique<juce::AudioParameterFloat>(
      gainParamID, "Output Gain", juce::NormalisableRange<float>{-12.0f, 12.0f},
      0.0f));
  layout.add(std::make_unique<juce::AudioParameterFloat>(
                                                         stepParamID,
                 "Step Size",
                 juce::NormalisableRange<float>{0.0f, 4.0f},
                 1.0f));

  return layout;
}

void Parameters::update() noexcept {
    float gainInDecibels = gainParam->get();
    float newGain = juce::Decibels::decibelsToGain(gainParam->get());
    gainSmoother.setTargetValue(newGain);

  step = stepParam->get();
}

void Parameters::prepareToPlay(double sampleRate) noexcept {
    double duration = 0.02;
    gainSmoother.reset(sampleRate, duration);
}

void Parameters::reset() noexcept {
  gain = 0.0f;
  gainSmoother.setCurrentAndTargetValue(
                                        juce::Decibels::decibelsToGain(gainParam->get()));

  step = 1.0f;
}

void Parameters::smoothen() noexcept {
  gain = gainSmoother.getNextValue();
}
