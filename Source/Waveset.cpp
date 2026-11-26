/*
  ==============================================================================

    Waveset.cpp
    Created: 26 Nov 2026 4:07:40pm
    Author:  jespervonborstel

  ==============================================================================
*/

#include "Waveset.h"

Waveset::Waveset(const int startSampleIdx, const int endSampleIdx) {
    startSampleIndex = startSampleIdx;
    endSampleIndex = endSampleIdx;
}

int Waveset::getStartSampleIndex() { return startSampleIndex; }
int Waveset::getEndSampleIndex() { return endSampleIndex; }
int Waveset::getSize() {return endSampleIndex - startSampleIndex; }
void Waveset::setStartSampleIndex(int i) { startSampleIndex = i; }
void Waveset::setEndSampleIndex(int i) { endSampleIndex = i; }
