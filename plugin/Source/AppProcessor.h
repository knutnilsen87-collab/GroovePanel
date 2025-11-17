#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_data_structures/juce_data_structures.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <vector>

#include "compat/JuceCompat.h"
#include "types.hpp"
#include "RtFifo.hpp"
#include "GrooveEngine.h"
#include "TheoryCore.h"
#include "KeyIntelligence.h"
#include "MidiWindow.hpp"
#include "ParamIDs.hpp"

// DSP-kommandokø: header + payload
struct DSPCommand
{
    CommandHeader h;
    std::array<uint8_t, 256> payload;
};

class AppProcessor : public juce::AudioProcessor
{
public:
    AppProcessor();

    // Identitet
    const juce::String getName() const override { return "GroovePanelPoC"; }

    // Livssyklus
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}

    // DSP
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    // APVTS (parametre)
    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    // Editor
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;

    // Bus/layout
    bool isBusesLayoutSupported (const BusesLayout&) const override { return true; }
    double getTailLengthSeconds() const override { return 0.0; }

    // Program-håndtering (enkelt oppsett)
    int getNumPrograms() override        { return 1; }
    int getCurrentProgram() override     { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    // MIDI-egenskaper
    bool acceptsMidi() const override;
    bool producesMidi() const override;

    // State (preset saving)
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Lesbar state for UI
    const EngineState& state() const noexcept { return state_; }
    TheoryCore& theory() noexcept            { return theory_; }

    // Meldingshjelpere (trygge på ikke-RT tråd)
    bool trySubmit (const DSPCommand& c)         { return cmdFifo_.push(c); }
    bool setChordSeq (const std::vector<ChordSymbol>& seq);

    // Transport
    double currentBpm() const noexcept { return bpm_; }

private:
    void handleCommandsRT();
    void updateKeyRT (const juce::MidiBuffer& midi);
    void pullParamsToDSP();
    void updateTransportFromHost(); // leser playhead

    GrooveEngine                 grooveEngine_;
    TheoryCore                   theory_;
    KeyIntelligence              keyAi_;
    MidiWindow                   midiWin_;
    RtFifo<DSPCommand, 512>      cmdFifo_;

    EngineState                  state_{ KeyEstimate{0,0,0.0f}, GrooveParams{0,0,0,12345}, {} };
    double                       sr_    { 44100.0 };
    int                          block_ { 64 };
    double                       bpm_   { 120.0 };
};
