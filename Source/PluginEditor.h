/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "WaveformDropZone.h"
#include "Parameters.h"
#include "RotaryKnob.h"

//==============================================================================
/**
*/
class TrefferWischHartAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    TrefferWischHartAudioProcessorEditor (TrefferWischHartAudioProcessor&);
    ~TrefferWischHartAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
  TrefferWischHartAudioProcessor& audioProcessor;
  WaveformDropZone dropZone;
  juce::MidiKeyboardComponent keyboard;

  RotaryKnob gainKnob{"Gain", audioProcessor.apvts, gainParamID};
  RotaryKnob stepKnob {"Step", audioProcessor.apvts, stepParamID};

  juce::AudioProcessorValueTreeState::SliderAttachment attachment{
      audioProcessor.apvts, gainParamID.getParamID(), gainKnob.slider};

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrefferWischHartAudioProcessorEditor)
};
