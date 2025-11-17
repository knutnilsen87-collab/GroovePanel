#include "AppProcessor.h"
#include "AppEditor.h"

// Enkel editor-factory: kobler AppProcessor til AppEditor
juce::AudioProcessorEditor* AppProcessor::createEditor()
{
    return new AppEditor (*this);
}
