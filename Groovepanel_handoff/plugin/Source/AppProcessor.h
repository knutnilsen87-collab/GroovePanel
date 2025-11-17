#include <juce_data_structures/juce_data_structures.h>
#include <vector>
#include <juce_gui_basics/juce_gui_basics.h>
#include "compat/JuceCompat.h"


#pragma once


#include <juce_audio_processors/juce_audio_processors.h>


#include "types.hpp"


#include "RtFifo.hpp"


#include "GrooveEngine.h"


#include "TheoryCore.h"


#include "KeyIntelligence.h"


#include "MidiWindow.hpp"


#include "ParamIDs.hpp"





struct DSPCommand { CommandHeader h; std::array<uint8_t, 256> payload; };





class AppProcessor : public juce::AudioProcessor {


public:


  AppProcessor();


  const juce::String getName() const override { return "GroovePanelPoC"; }


  void prepareToPlay (double sampleRate, int samplesPerBlock) override;


  void releaseResources() override {}


  void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;





  // APVTS


  juce::AudioProcessorValueTreeState apvts;


  static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();





  // Editor


  bool hasEditor() const override { return true; }


  juce::AudioProcessorEditor* createEditor() override;





  // Bus/layout


  bool isBusesLayoutSupported (const BusesLayout&) const override { return true; }


  double getTailLengthSeconds() const override { return 0.0; }


  int getNumPrograms() override { return 1; }


  int getCurrentProgram() override { return 0; }


  void setCurrentProgram (int) override {}


  const juce::String getProgramName (int) override { return {
/* FBL: removed stray decl: bool acceptsMidi() const override; */
/* FBL: removed stray decl: bool producesMidi() const override; */
/* FBL: removed stray decl: void getStateInformation(juce::MemoryBlock& destData) override; */
/* FBL: removed stray decl: void setStateInformation(const void* data, int sizeInBytes) override; */
}; }


  void changeProgramName (int, const juce::String&) override {}





// REMOVED: ValueTree_copyToBinary(void getStateInformation (juce::MemoryBlock& destData) override { apvts.state); }


  void setStateInformation (const void* data, int sizeInBytes) override {


    juce::ValueTree t = juce::ValueTree::readFromData (data, (size_t) sizeInBytes);


    if (t.isValid()) apvts.replaceState (t);


  }





  // State


  const EngineState& state() const noexcept { return state_; }


  TheoryCore& theory() noexcept { return theory_; }





  // Messaging helpers (safe on non-RT thread)


  bool trySubmit(const DSPCommand& c){ return cmdFifo_.push(c); }


  bool setChordSeq(const std::vector<ChordSymbol>& seq); // builds SetChordSeqCmd





  // Transport


  double currentBpm() const noexcept { return bpm_; }





private:


  void handleCommandsRT();


  void updateKeyRT(const juce::MidiBuffer& midi);


  void pullParamsToDSP();


  void updateTransportFromHost(); // reads playhead





  GrooveEngine grooveEngine_;


  TheoryCore theory_;


  KeyIntelligence keyAi_;


  MidiWindow midiWin_;


  RtFifo<DSPCommand, 512> cmdFifo_;





  EngineState state_{ KeyEstimate{0,0,0.0f}, GrooveParams{0,0,0,12345}, {} };


  double sr_{44100.0};


  int block_{64};


  double bpm_{120.0};


};











