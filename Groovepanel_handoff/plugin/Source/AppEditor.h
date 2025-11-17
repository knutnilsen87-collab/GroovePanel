#include <memory>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
using SliderAttachment   = juce::AudioProcessorValueTreeState::SliderAttachment;
using ComboBoxAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
using ButtonAttachment   = juce::AudioProcessorValueTreeState::ButtonAttachment;


#include <vector>


#include <memory>


#include <vector>


#include "TheoryCore.h"
#pragma once


#include <juce_gui_extra/juce_gui_extra.h>


class AppProcessor;





class AppEditor : public juce::AudioProcessorEditor, private juce::Timer {


public:


  AppEditor(AppProcessor&);


  ~AppEditor() override = default;


  void paint(juce::Graphics&) override;


  void resized() override;


private:


  void timerCallback() override;


  void updateExplain();


  void refreshSuggestions();


  void applySuggestions();


  void exportMidi();





  AppProcessor& proc_;


  juce::Slider swing_, jitter_, micro_, seed_;


  juce::Label  stateLabel_, explainLabel_, suggestLabel_;


  std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> aSwing_, aJitter_, aMicro_, aSeed_;


  juce::TextButton explainBtn_ { "Explain" };


  juce::TextButton suggestBtn_ { "Suggest" };


  juce::TextButton applyBtn_   { "Apply" };


  juce::TextButton exportBtn_  { "Export MIDI" };





  std::vector<ChordSymbol> suggestions_;


};


































