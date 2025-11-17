#include "TokensDemoComponent.h"
#include "ui/Theme.h"

TokensDemoComponent::TokensDemoComponent()
{
}

void TokensDemoComponent::paint(juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    g.fillAll (EchoGrooveTheme::Colours::background);

    auto panel = area.reduced (4.0f);
    g.setColour (EchoGrooveTheme::Colours::panelStart);
    g.fillRoundedRectangle (panel, 8.0f);
}

void TokensDemoComponent::resized()
{
}

