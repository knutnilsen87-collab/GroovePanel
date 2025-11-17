#include <vector>
#pragma once


#include <juce_audio_basics/juce_audio_basics.h>


#include "types.hpp"





// Very simple exporter: renders each ChordSymbol as a block triad over 1 bar.


struct MidiExport {


  static bool writeChordSeq(const std::vector<ChordSymbol>& seq, double bpm, const juce::File& outFile);


};






