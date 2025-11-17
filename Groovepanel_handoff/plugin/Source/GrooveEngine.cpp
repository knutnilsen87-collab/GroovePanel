#include "GrooveEngine.h"
#include <cmath>
void GrooveEngine::apply(juce::MidiBuffer& io, double bpm, double sr, int block){
  if (io.isEmpty()) return;
  juce::MidiBuffer out;
  const double secPerBeat = 60.0 / (bpm>0? bpm:120.0);
  const int micro = (int)std::lround((g_.microDelayMs/1000.0)*sr);
  std::normal_distribution<float> jitter(0.0f, g_.jitter * 5.0f);
  for (const auto meta : io){
    auto msg = meta.getMessage();
    int pos = meta.samplePosition + micro;
    int swingShift = 0;
    if (g_.swing > 0.0001f){
      double samplesPer8th = (secPerBeat/2.0) * sr;
      int phase = (int)std::fmod(std::max(pos,0), samplesPer8th*2.0);
      bool isOff = phase >= samplesPer8th;
      if (isOff){ swingShift = (int)std::lround(g_.swing * 0.5 * samplesPer8th); }
    }
    int j = (int)std::lround(jitter(rng_));
    int newPos = std::max(0, pos + swingShift + j);
    out.addEvent(msg, newPos);
  }
  io.swapWith(out);
}

