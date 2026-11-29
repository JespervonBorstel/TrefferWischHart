/*
  ==============================================================================

    Waveset.h
    Created: 26 Nov 2026 4:07:40pm
    Author:  jespervonborstel

  ==============================================================================
*/

#pragma once

class Waveset {
    public:
        Waveset(const int startSampleIndex, const int endSampleIndex);
        int getStartSampleIndex() const;
        int getEndSampleIndex() const;
        int getSize() const;
        void setStartSampleIndex(int i);
        void setEndSampleIndex(int i);

    private:
        int startSampleIndex;
        int endSampleIndex;
};
