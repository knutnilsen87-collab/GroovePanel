#include <juce_gui_basics/juce_gui_basics.h>
#include ""AppProcessor.h""
#include ""AppEditor.h""
juce::AudioProcessorEditor* AppProcessor::createEditor(){ return new AppEditor(*this); }


