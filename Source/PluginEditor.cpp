/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TrefferWischHartAudioProcessorEditor::TrefferWischHartAudioProcessorEditor (TrefferWischHartAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p), dropZone (p.getFormatManager())
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    addAndMakeVisible (dropZone);

    dropZone.onFileDropped = [this] (const juce::File& f)
    {
        if (! audioProcessor.updateWavesetData(f))
            return false;

        if (auto buf = audioProcessor.getSampleBuffer())
            dropZone.setBuffer (*buf, audioProcessor.getFileSampleRate());
        return true;
    };

    // restore the display if the editor is reopened with a file already loaded
    if (auto buf = audioProcessor.getSampleBuffer())
        dropZone.setBuffer (*buf, audioProcessor.getFileSampleRate());

    setSize (600, 250);
}

TrefferWischHartAudioProcessorEditor::~TrefferWischHartAudioProcessorEditor()
{
}

//==============================================================================
void TrefferWischHartAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
}

void TrefferWischHartAudioProcessorEditor::resized()
{
  // This is generally where you'll want to lay out the positions of any
  // subcomponents in your editor..
    dropZone.setBounds (getLocalBounds().reduced (10));
}
