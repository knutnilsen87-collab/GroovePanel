#include <vector>
#include "MidiExport.h"
#include <juce_core/juce_core.h>
#include <array>

static std::array<int,3> triadFor(int root, int quality){
  // Return simple triad intervals (semis) for qualities
  switch(quality){
    case 0: return {0,4,7};   // maj
    case 1: return {0,3,7};   // min
    case 2: return {0,4,7};   // dom (treat as maj triad)
    case 3: return {0,3,6};   // dim
    case 4: return {0,3,6};   // half-dim (triad)
    default:return {0,4,7};
  }
}

bool MidiExport::writeChordSeq(const std::vector<ChordSymbol>& seq, double bpm, const juce::File& outFile){
  if (seq.empty()) return false;
  juce::MidiMessageSequence track;
  const double ppq = 960.0; // resolution
  double startPPQ = 0.0;
  for (const auto& c : seq){
    auto ints = triadFor(c.root, c.quality);
    int base = 48 + (c.root % 12); // C3 + root pc
    for (int i=0;i<3;i++){
      int note = base + ints[i];
      track.addEvent(juce::MidiMessage::noteOn (1, note, (juce::uint8)100), startPPQ);
      track.addEvent(juce::MidiMessage::noteOff(1, note),                      startPPQ + ppq*4 /*one bar*/);
    }
    startPPQ += ppq*4;
  }
  juce::MidiFile mf; mf.setTicksPerQuarterNote((int)ppq);
  juce::MidiMessageSequence tempo;
  // tempo meta (set-tempo microsec per quarter)
  double usPerQuarter = 60e6 / (bpm>0? bpm:120.0);
  tempo.addEvent(juce::MidiMessage::tempoMetaEvent((int)usPerQuarter), 0.0);
  mf.addTrack(tempo);
  mf.addTrack(track);

  juce::FileOutputStream os(outFile);
  if (!os.openedOk()) return false;
  mf.writeTo(os);
  return true;
}


