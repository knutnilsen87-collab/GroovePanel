#include <juce_gui_basics/juce_gui_basics.h>
#include "AppProcessor.h"
#include "AppEditor.h"
juce::AudioProcessorEditor* createEditorFor(AppProcessor& p){ return new AppEditor(p); }


