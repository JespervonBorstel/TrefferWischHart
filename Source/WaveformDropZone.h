/*
  ==============================================================================

    WaveformDropZone.h
    Created: 25 Nov 2026 2:22:43pm
    Author:  jespervonborstel

  ==============================================================================
*/

#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_utils/juce_audio_utils.h>

class WaveformDropZone : public juce::Component,
                         public juce::FileDragAndDropTarget
{
public:
    explicit WaveformDropZone (juce::AudioFormatManager& fm);

    std::function<bool (const juce::File&)> onFileDropped;

    void setBuffer (const juce::AudioBuffer<float>& buffer, double sampleRate);

    // FileDragAndDropTarget
    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void fileDragEnter (const juce::StringArray& files, int x, int y) override;
    void fileDragExit  (const juce::StringArray& files) override;
    void filesDropped  (const juce::StringArray& files, int x, int y) override;

    // Component
    void paint (juce::Graphics& g) override;

private:
    juce::AudioFormatManager& formatManager;
    juce::AudioThumbnailCache thumbCache;
    juce::AudioThumbnail thumbnail;
    bool dragging = false, hasFile = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WaveformDropZone)
};
