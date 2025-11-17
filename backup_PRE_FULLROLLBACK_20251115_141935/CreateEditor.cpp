#include "AppProcessor.h"
#include "AppEditor.h"

juce::AudioProcessorEditor* AppProcessor::createEditor()
{
    return new AppEditor(*this);
}
