#include <memory>
#include <vector>
#include <memory>
#include <vector>
#include "TheoryCore.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "AppEditor.h"
#include "AppProcessor.h"
#include "ParamIDs.hpp"
#include "NameUtils.hpp"
#include "MidiExport.h"

AppEditor::AppEditor(AppProcessor& p): AudioProcessorEditor(&p), proc_(p){
  setSize (520, 280);
  auto& ap = proc_.apvts;

  addAndMakeVisible (swing_); swing_.setTextValueSuffix(" swing");
  addAndMakeVisible (jitter_); jitter_.setTextValueSuffix(" jitter");
  addAndMakeVisible (micro_);  micro_.setTextValueSuffix(" ms");
  addAndMakeVisible (seed_);   seed_.setRange(1,999999,1);
  aSwing_.reset (new juce::AudioProcessorValueTreeState::SliderAttachment(ap, ParamIDs::Swing, swing_));
  aJitter_.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(ap, ParamIDs::Jitter, jitter_));
  aMicro_.reset (new juce::AudioProcessorValueTreeState::SliderAttachment(ap, ParamIDs::MicroMs, micro_));
  aSeed_.reset  (new juce::AudioProcessorValueTreeState::SliderAttachment(ap, ParamIDs::Seed, seed_));

  addAndMakeVisible(stateLabel_);
  addAndMakeVisible(explainLabel_);
  addAndMakeVisible(suggestLabel_);

  addAndMakeVisible(explainBtn_);  explainBtn_.onClick = [this]{ updateExplain(); };
  addAndMakeVisible(suggestBtn_);  suggestBtn_.onClick = [this]{ refreshSuggestions(); };
  addAndMakeVisible(applyBtn_);    applyBtn_.onClick   = [this]{ applySuggestions(); };
  addAndMakeVisible(exportBtn_);   exportBtn_.onClick  = [this]{ exportMidi(); };

  startTimerHz(10);
}
void AppEditor::paint(juce::Graphics& g){
  g.fillAll(juce::Colour::fromString("FF0B061A"));
  g.setColour(juce::Colours::whitesmoke);
  g.setFont(16.0f);
  g.drawFittedText("Groove Panel â€“ MVP+", getLocalBounds().removeFromTop(24), juce::Justification::centredTop, 1);
}
void AppEditor::resized(){
  auto r = getLocalBounds().reduced(12);
  r.removeFromTop(24);
  auto row1 = r.removeFromTop(30);
  swing_.setBounds(row1.removeFromLeft(120));
  jitter_.setBounds(row1.removeFromLeft(120));
  micro_.setBounds (row1.removeFromLeft(120));
  seed_.setBounds  (row1.removeFromLeft(120));

  auto row2 = r.removeFromTop(30);
  explainBtn_.setBounds(row2.removeFromLeft(110));
  suggestBtn_.setBounds(row2.removeFromLeft(110));
  applyBtn_.setBounds  (row2.removeFromLeft(110));
  exportBtn_.setBounds (row2.removeFromLeft(110));

  stateLabel_.setBounds(r.removeFromTop(30));
  suggestLabel_.setBounds(r.removeFromTop(40));
  explainLabel_.setBounds(r);
}
void AppEditor::timerCallback(){
  auto st = proc_.state();
  juce::String mode = st.key.mode==0 ? "maj" : "min";
  stateLabel_.setText("Key: "+juce::String(st.key.tonic)+" "+mode+
                      " ("+juce::String((int)(st.key.confidence*100))+"%)  BPM: "+
                      juce::String(proc_.currentBpm(),2), juce::dontSendNotification);
}
void AppEditor::updateExplain(){
  auto st = proc_.state();
  if (!st.chords.empty()){
    auto text = proc_.theory().explain(st.key, st.chords.front());
    explainLabel_.setText(text, juce::dontSendNotification);
  } else {
    explainLabel_.setText("No chord suggestion yet.", juce::dontSendNotification);
  }
}
void AppEditor::refreshSuggestions(){
  auto st = proc_.state();
  suggestions_ = proc_.theory().suggestBorrowed(st.key);
  juce::String s = "Suggestions: ";
  int shown = 0;
  for (auto& c : suggestions_){
    if (shown++>=3) break;
    s += juce::String(pcName(c.root)) + " " + juce::String(qName(c.quality)) + "   ";
  }
  suggestLabel_.setText(s, juce::dontSendNotification);
}
void AppEditor::applySuggestions(){
  if (suggestions_.empty()) refreshSuggestions();
  std::vector<ChordSymbol> pick;
  for (size_t i=0;i<suggestions_.size() && i<3;i++) pick.push_back(suggestions_[i]);
  if (!pick.empty()) proc_.setChordSeq(pick);
}
void AppEditor::exportMidi(){
  auto st = proc_.state();
  juce::File dir = juce::File::getSpecialLocation(juce::File::userHomeDirectory);
  // Prefer project exports folder if it exists (matches scaffolding)
  juce::File proj (juce::File::getSpecialLocation(juce::File::currentApplicationFile).getParentDirectory());
  for (int i=0;i<4;i++) proj = proj.getParentDirectory();
  juce::File fallback = proj.getChildFile("exports");
  if (fallback.exists() && fallback.isDirectory()) dir = fallback;
  auto ts = juce::Time::getCurrentTime().formatted("%Y%m%d_%H%M%S");
  juce::File out = dir.getChildFile("groovepanel_"+ts+".mid");
  if (MidiExport::writeChordSeq(st.chords.empty()? proc_.theory().suggestBorrowed(st.key) : st.chords,
                                proc_.currentBpm(), out)){
    explainLabel_.setText("Exported: "+out.getFullPathName(), juce::dontSendNotification);
  } else {
    explainLabel_.setText("Export failed (no chords?)", juce::dontSendNotification);
  }
}













