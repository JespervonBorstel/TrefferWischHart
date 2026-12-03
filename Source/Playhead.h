/*
  ==============================================================================

    Playhead.h
    Created: 27 Nov 2026 2:33:00pm
    Author:  jborstel

    class to handle multiple Voices
    every note on creates a new Playhead
    When a note off of the same Notevalue is triggered it is disabled.
    its note value is its position in the playhead array
  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Wavesets.h"

class Playhead {
    public:
        explicit Playhead(const Wavesets& source) : wavesets(source) {};
        void setIsActive(bool activeBool);
        void setSampleBufferIndex(double i);
        void setWavesetArrayIndex(float i);
        void setReadChannel(int channel);


        bool getIsActive();
        double getSampleBufferIndex();
        float getWavesetArrayIndex();
        int getReadChannel();

        void receiveNoteOn(int note);
        void receiveNoteOff();

        float processSample(float step);

      private:
        bool isActive = false;

        // bool for making shure the last waveset is finished after NoteOff is received
        bool markedForNoteOff = false;
        double sampleBufferIndex = 0;

        // if Stereo at somepoint I need to find a logic for setting this
        int readChannel = 0;
        float rootWavesetArrayIndex = 0;

  float currentWavesetArrayIndex = 0;

        const Wavesets &wavesets;


};
