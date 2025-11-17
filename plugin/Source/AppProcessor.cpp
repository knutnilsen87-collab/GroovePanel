#include "compat/JuceCompat.h"
#include <memory>
#include <vector>
#include <cstring>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_data_structures/juce_data_structures.h>

#include "AppProcessor.h"
#include "ParamIDs.hpp"

using juce::AudioProcessorValueTreeState;

static auto range01 = juce::NormalisableRange<float> (0.f, 1.f);

// Oppretter alle parametre
AudioProcessorValueTreeState::ParameterLayout AppProcessor::createLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    p.emplace_back (std::make_unique<juce::AudioParameterFloat>(
        ParamIDs::Swing, "Swing", range01, 0.0f));

    p.emplace_back (std::make_unique<juce::AudioParameterFloat>(
        ParamIDs::Jitter, "Jitter", range01, 0.0f));

    p.emplace_back (std::make_unique<juce::AudioParameterFloat>(
        ParamIDs::MicroMs, "MicroDelay (ms)",
        juce::NormalisableRange<float> (0.f, 15.f), 0.0f));

    p.emplace_back (std::make_unique<juce::AudioParameterInt>(
        ParamIDs::Seed, "Seed", 1, 999999, 12345));

    return { p.begin(), p.end() };
}

AppProcessor::AppProcessor()
    : apvts (*this, nullptr, "STATE", createLayout())
{
}

void AppProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    sr_    = sampleRate;
    block_ = samplesPerBlock;
}

// Leser kommandokøen fra UI-tråd
void AppProcessor::handleCommandsRT()
{
    DSPCommand c;
    int guard = 0;

    while (cmdFifo_.pop(c) && guard++ < 32)
    {
        switch (c.h.type)
        {
            case kSetGroove:
            {
                const auto* g = reinterpret_cast<const GrooveParams*> (c.payload.data());
                state_.groove = *g;
                grooveEngine_.setGroove (state_.groove);
            }
            break;

            case kSetKey:
            {
                const auto* k = reinterpret_cast<const KeyEstimate*> (c.payload.data());
                state_.key = *k;
            }
            break;

            case kSetChordSeq:
            {
                const auto* n = reinterpret_cast<const uint32_t*> (c.payload.data());
                state_.chords.clear();

                const auto* arr = reinterpret_cast<const ChordSymbol*> (
                    c.payload.data() + sizeof(uint32_t));

                for (uint32_t i = 0; i < *n && i < 32; ++i)
                    state_.chords.push_back (arr[i]);
            }
            break;

            default:
                break;
        }
    }
}

void AppProcessor::updateKeyRT (const juce::MidiBuffer& midi)
{
    midiWin_.clear();
    midiWin_.ingest (midi);
    state_.key = keyAi_.estimate (midiWin_.pcHist, 0.65f);
}

void AppProcessor::pullParamsToDSP()
{
    GrooveParams g;
    g.swing        = *apvts.getRawParameterValue (ParamIDs::Swing);
    g.jitter       = *apvts.getRawParameterValue (ParamIDs::Jitter);
    g.microDelayMs = *apvts.getRawParameterValue (ParamIDs::MicroMs);
    g.seed         = (uint32_t) (*apvts.getRawParameterValue (ParamIDs::Seed));

    if (std::memcmp (&g, &state_.groove, sizeof(GrooveParams)) != 0)
    {
        state_.groove = g;
        grooveEngine_.setGroove (state_.groove);
    }
}

void AppProcessor::updateTransportFromHost()
{
    if (auto* ph = getPlayHead())
    {
        juce::AudioPlayHead::CurrentPositionInfo pos;

        if (ph->getCurrentPosition (pos))
        {
            if (pos.bpm > 0.0)
                bpm_ = pos.bpm;
        }
    }
}

// Bygger og pusher SetChordSeq-kommando til RT-køen
bool AppProcessor::setChordSeq (const std::vector<ChordSymbol>& seq)
{
    DSPCommand c {};
    c.h.type = kSetChordSeq;

    const auto maxPayloadChords =
        (sizeof(c.payload) - sizeof(uint32_t)) / sizeof(ChordSymbol);

    uint32_t n = (uint32_t) std::min<size_t> (seq.size(), maxPayloadChords);

    std::memcpy (c.payload.data(), &n, sizeof(uint32_t));
    std::memcpy (c.payload.data() + sizeof(uint32_t),
                 seq.data(), n * sizeof(ChordSymbol));

    return cmdFifo_.push (c);
}

// Editor-fabrikk (definert i CreateEditor.cpp / EditorFactory.cpp)
juce::AudioProcessorEditor* AppProcessor::createEditor()
{
    extern juce::AudioProcessorEditor* createEditorFor (AppProcessor&);
    return createEditorFor (*this);
}

// Hoved-DSP
void AppProcessor::processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer& midi)
{
    handleCommandsRT();
    pullParamsToDSP();
    updateTransportFromHost();
    updateKeyRT (midi);

    grooveEngine_.apply (midi, bpm_, sr_, block_);
}

// MIDI-egenskaper (dette er en MIDI-effekt, så vi vil ta imot MIDI)
bool AppProcessor::acceptsMidi() const
{
    return true;
}

bool AppProcessor::producesMidi() const
{
    // Foreløpig: ikke generere nye MIDI events (kun modifisere innkommende)
    return false;
}

// State-serialisering via APVTS
void AppProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    destData   = ValueTree_copyToBinary (state);
}

void AppProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Trygg stub: ignorerer innkommende state inntil vi vil støtte full preset-lagring.
    juce::ignoreUnused (data, sizeInBytes);
}
