#pragma once


#include "types.hpp"


#include <juce_audio_basics/juce_audio_basics.h>


#include <random>


class GrooveEngine {


public:


  void setGroove(const GrooveParams& g){ g_ = g; reseed(); }


  void apply(juce::MidiBuffer& io, double bpm, double sampleRate, int samplesPerBlock);


private:


  void reseed(){ rng_.seed(g_.seed); }


  GrooveParams g_{0.0f,0.0f,0.0f,12345};


  std::minstd_rand rng_;


};





