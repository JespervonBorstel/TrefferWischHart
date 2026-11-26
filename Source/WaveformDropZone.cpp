/*
  ==============================================================================

    WaveformDropZone.cpp
    Created: 25 Nov 2026 2:22:43pm
    Author:  jespervonborstel

  ==============================================================================
*/

#include "WaveformDropZone.h"

WaveformDropZone::WaveformDropZone (juce::AudioFormatManager& fm)
    : formatManager (fm),
      thumbCache (1),
      thumbnail (512, fm, thumbCache)
{
}

void WaveformDropZone::setBuffer (const juce::AudioBuffer<float>& buffer, double sampleRate)
{
    thumbnail.reset (buffer.getNumChannels(), sampleRate, buffer.getNumSamples());
    thumbnail.addBlock (0, buffer, 0, buffer.getNumSamples());
    hasFile = true;
    repaint();
}

bool WaveformDropZone::isInterestedInFileDrag (const juce::StringArray& files)
{
    for (auto& f : files)
        if (formatManager.findFormatForFileExtension (juce::File (f).getFileExtension()) != nullptr)
            return true;
    return false;
}

void WaveformDropZone::fileDragEnter (const juce::StringArray&, int, int) { dragging = true;  repaint(); }
void WaveformDropZone::fileDragExit  (const juce::StringArray&)           { dragging = false; repaint(); }

void WaveformDropZone::filesDropped (const juce::StringArray& files, int, int)
{
    dragging = false;
    if (onFileDropped != nullptr && files.size() > 0)
        onFileDropped (juce::File (files[0]));
    repaint();
}

void WaveformDropZone::paint (juce::Graphics& g)
{
    // ... same paint code as before ...
    auto area = getLocalBounds().reduced (4);

    g.setColour (dragging ? juce::Colours::darkorange.withAlpha (0.25f)
                 : juce::Colours::black.withAlpha (0.4f));
    g.fillRoundedRectangle (area.toFloat(), 6.0f);
    g.setColour (dragging ? juce::Colours::orange : juce::Colours::grey);
    g.drawRoundedRectangle (area.toFloat(), 6.0f, dragging ? 2.0f : 1.0f);

    if (hasFile && thumbnail.getTotalLength() > 0.0)
    {
        g.setColour (juce::Colours::lightgreen);
            thumbnail.drawChannels (g, area.reduced (6), 0.0, thumbnail.getTotalLength(), 1.0f);
    }
    else
    {
        g.setColour (juce::Colours::lightgrey);
        g.drawText ("Drop audio file here", area, juce::Justification::centred);
    }
}
