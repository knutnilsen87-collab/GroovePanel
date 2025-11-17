#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

// Minimal stub – kan utvides senere
class TokensDemoComponent : public juce::Component
{
public:
    TokensDemoComponent();

    void paint(juce::Graphics&) override;
    void resized() override;
};
