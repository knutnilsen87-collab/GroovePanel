#include "compat/JuceCompat.h"
#include <memory>
#include <vector>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_data_structures/juce_data_structures.h>
#include "AppProcessor.h"
#include "ParamIDs.hpp"
#include <cstring>

using juce::AudioProcessorValueTreeState;
static auto range01 = juce::NormalisableRange<float>(0.f, 1.f);

AudioProcessorValueTreeState::ParameterLayout AppProcessor::createLayout(){
  std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
  p.emplace_back (std::make_unique<juce::AudioParameterFloat>(ParamIDs::Swing, "Swing", range01, 0.0f));
  p.emplace_back (std::make_unique<juce::AudioParameterFloat>(ParamIDs::Jitter, "Jitter", range01, 0.0f));
  p.emplace_back (std::make_unique<juce::AudioParameterFloat>(ParamIDs::MicroMs, "MicroDelay (ms)", juce::NormalisableRange<float>(0.f, 15.f), 0.0f));
  p.emplace_back (std::make_unique<juce::AudioParameterInt>  (ParamIDs::Seed, "Seed", 1, 999999, 12345));
  return { p.begin(), p.end() };
}

AppProcessor::AppProcessor() : apvts(*this, nullptr, "STATE", createLayout()) {}

void AppProcessor::prepareToPlay (double sampleRate, int samplesPerBlock){
  sr_ = sampleRate; block_ = samplesPerBlock;
}

void AppProcessor::handleCommandsRT(){
  DSPCommand c; int guard=0;
  while (cmdFifo_.pop(c) && guard++<32){
    switch (c.h.type){
      case kSetGroove:{
        const GrooveParams* g = reinterpret_cast<const GrooveParams*>(c.payload.data());
        state_.groove = *g; grooveEngine_.setGroove(state_.groove);
      }break;
      case kSetKey:{
        const KeyEstimate* k = reinterpret_cast<const KeyEstimate*>(c.payload.data());
        state_.key = *k;
      }break;
      case kSetChordSeq:{
        const uint32_t* n = reinterpret_cast<const uint32_t*>(c.payload.data());
        state_.chords.clear();
        const ChordSymbol* arr = reinterpret_cast<const ChordSymbol*>(c.payload.data()+sizeof(uint32_t));
        for (uint32_t i=0;i<*n && i<32;i++) state_.chords.push_back(arr[i]);
      }break;
      default: break;
    }
  }
}

void AppProcessor::updateKeyRT(const juce::MidiBuffer& midi){
  midiWin_.clear(); midiWin_.ingest(midi);
  state_.key = keyAi_.estimate(midiWin_.pcHist, 0.65f);
}

void AppProcessor::pullParamsToDSP(){
  GrooveParams g;
  g.swing        = *apvts.getRawParameterValue(ParamIDs::Swing);
  g.jitter       = *apvts.getRawParameterValue(ParamIDs::Jitter);
  g.microDelayMs = *apvts.getRawParameterValue(ParamIDs::MicroMs);
  g.seed         = (uint32_t)(*apvts.getRawParameterValue(ParamIDs::Seed));
  if (std::memcmp(&g, &state_.groove, sizeof(GrooveParams))!=0){
    state_.groove = g; grooveEngine_.setGroove(state_.groove);
  }
}

void AppProcessor::updateTransportFromHost(){
  if (auto* ph = getPlayHead()){
    juce::AudioPlayHead::CurrentPositionInfo pos;
    if (ph->getCurrentPosition(pos)){
      if (pos.bpm > 0.0) bpm_ = pos.bpm;
    }
  }
}

bool AppProcessor::setChordSeq(const std::vector<ChordSymbol>& seq){
  DSPCommand c{};
  c.h.type = kSetChordSeq;
  uint32_t n = (uint32_t)std::min<size_t>(seq.size(), (sizeof(c.payload)-sizeof(uint32_t))/sizeof(ChordSymbol));
  std::memcpy(c.payload.data(), &n, sizeof(uint32_t));
  std::memcpy(c.payload.data()+sizeof(uint32_t), seq.data(), n*sizeof(ChordSymbol));
  return cmdFifo_.push(c);
}


void AppProcessor::processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer& midi){
  handleCommandsRT();
  pullParamsToDSP();
  updateTransportFromHost();          // host BPM
  updateKeyRT(midi);
  grooveEngine_.apply(midi, bpm_, sr_, block_);
}

bool AppProcessor::acceptsMidi() const
{
    return true;    // MIDI-effekt: vi vil ta imot MIDI
}

bool AppProcessor::producesMidi() const
{
    return false;   // For nå: vi produserer ikke nye MIDI-events ut
}

void AppProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    // Serialiserer plugin-state via APVTS
    auto state = apvts.copyState();
    destData = ValueTree_copyToBinary(state);
}

void AppProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    // Foreløpig "trygg stub": ignorerer innkommende state.
    // TODO: Implementer deserialisering hvis du vil støtte preset-recall.
    juce::ignoreUnused(data, sizeInBytes);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AppProcessor();
}



void AppProcessor::renderTimelineToMidiBuffer(juce::MidiBuffer& out, int numSamples)
{
    const double ppq = lastPPQ.load();
    const double spb = 60.0 / lastBpm.load();
    const double samplesPerBeat = getSampleRate() * spb;

    for (auto& c : timelineClips)
    {
        for (int i = 0; i < c.sequence.getNumEvents(); i++)
        {
            auto* ev = c.sequence.getEventPointer(i);
            double beat = c.startBeat + ev->message.getTimeStamp();
            int sample = int(beat * samplesPerBeat);

            if (sample >= 0 && sample < numSamples)
                out.addEvent(ev->message, sample);
        }
    }
}
