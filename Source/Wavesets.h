/*
  ==============================================================================

    Wavesets.h
    Created: 26 Nov 2026 2:11:38pm
    Author:  jespervonborstel

    class for handling waveset analysis
  ==============================================================================
*/

#pragma once


#include <vector>
#include "Waveset.h"
#include <JuceHeader.h>

class Wavesets {
public:

  bool loadFile(const juce::File &file);

  std::shared_ptr<const juce::AudioBuffer<float>> passSampleBuffer() const;
  double passFileSampleRate() const;
  juce::AudioFormatManager &passFormatManager();
  void registerFormats();
  const std::vector<std::vector<Waveset>> &getWavesetArrays() const noexcept;

private:
        juce::AudioFormatManager formatManager;
        std::shared_ptr<juce::AudioBuffer<float>> sampleBuffer;
        double fileSampleRate = 0.0;

        void analyseSampleBuffer();

        std::vector<std::vector<Waveset>> wavesetArrays;


        // functions for analysing

        bool isZeroCrossing (float a, float b);
        int countZeroCrossings(int numChannel);
        std::vector<int> getZeroCrossingsArray(const int numZeroCrossings, const int numChannel);
        void reserveInArray(int numZeroCrossings, const int numChannel);

        // only for later Features maybe
        // void set_waveset_sizes (t_wavesetbuffer* x);
        // void get_extreme_wavesets(t_waveset* waveset_array, int num_wavesets, int* result);
        // void set_waveset_filt(t_waveset* waveset_array, int num_wavesets);
        // void set_waveset_peak_val(t_waveset* waveset, const t_word* buf);
        // void set_wavesets_loudness(t_waveset* waveset_array, int num_wavesets, const t_word* buf);

};
