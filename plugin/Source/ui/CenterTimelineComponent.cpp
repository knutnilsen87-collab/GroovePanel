#include "CenterTimelineComponent.h"

CenterTimelineComponent::CenterTimelineComponent()
{
    // tom konstruktør – ingen arguments
}

CenterTimelineComponent::~CenterTimelineComponent() {}

void CenterTimelineComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black.withAlpha(0.2f));
}

void CenterTimelineComponent::resized()
{
}
