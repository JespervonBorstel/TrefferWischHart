/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TrefferWischHartAudioProcessorEditor::TrefferWischHartAudioProcessorEditor (TrefferWischHartAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p), dropZone (p.getFormatManager()), keyboard (p.getKeyboardState(), juce::MidiKeyboardComponent::horizontalKeyboard)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    //
    // Drag&Drop Fenster
    addAndMakeVisible(dropZone);

    // Knobs
    addAndMakeVisible(gainKnob);
    addAndMakeVisible(stepKnob);

    // Midi-Keyboard
    keyboard.setAvailableRange (21, 108);
    addAndMakeVisible(keyboard);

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

    setSize (600, 500);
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
    auto bounds = getLocalBounds().reduced(10);  // outer margin

    dropZone.setBounds(bounds.removeFromTop(200)); // waveform area
    bounds.removeFromTop(8);                     // gap

    auto keyboardArea = bounds.removeFromBottom(50); // keyboard height
    bounds.removeFromBottom(8);                       // gap

    keyboard.setBounds(keyboardArea);

    keyboard.setKeyWidth(static_cast<float>(keyboardArea.getWidth()) / 52.0f);

    gainKnob.setBounds(bounds.removeFromLeft(gainKnob.getWidth() + 2));
    stepKnob.setBounds(bounds.removeFromLeft(stepKnob.getWidth() + 2));
}
