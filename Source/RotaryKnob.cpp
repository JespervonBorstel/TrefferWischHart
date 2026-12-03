/*
  ==============================================================================

    RotaryKnob.cpp
    Created: 3 Dec 2026 2:50:29pm
    Author:  jborstel

  ==============================================================================
*/

#include "RotaryKnob.h"
#include <JuceHeader.h>
#include "juce_audio_processors/juce_audio_processors.h"

//==============================================================================
RotaryKnob::RotaryKnob(const juce::String &text,
                       juce::AudioProcessorValueTreeState &apvts,
                       const juce::ParameterID &parameterID)
: attachment(apvts, parameterID.getParamID(), slider)
{
  // In your constructor, you should add any child components, and
  // initialise any special settings that your component needs.
  slider.setSliderStyle(juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
  slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 16);
  slider.setBounds(0, 0, 70, 86);

  addAndMakeVisible(slider);

  label.setText(text, juce::NotificationType::dontSendNotification);
  label.setJustificationType(juce::Justification::horizontallyCentred);
  label.setBorderSize(juce::BorderSize<int>{ 0, 0, 2, 0 });
  label.attachToComponent(&slider, false);
  addAndMakeVisible(label);

  setSize(70, 110);
}

RotaryKnob::~RotaryKnob()
{
}

void RotaryKnob::paint (juce::Graphics& g)
{
    /* This demo code just fills the component's background and
       draws some placeholder text to get you started.

       You should replace everything in this method with your own
       drawing code..
    */
}

void RotaryKnob::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
  slider.setTopLeftPosition(0, 24);
}
