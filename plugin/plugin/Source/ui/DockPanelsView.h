#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"
#include "LeftDockComponent.h"
#include "CenterTimelineComponent.h"
#include "RightDockComponent.h"

class DockPanelsView : public juce::Component
{
public:
    DockPanelsView()
    {
        addAndMakeVisible (left);
        addAndMakeVisible (center);
        addAndMakeVisible (right);
    }

    void paint (juce::Graphics& g) override
    {
        using namespace EchoGrooveTheme::Colours;
        g.fillAll (background);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (8);

        auto leftArea  = r.removeFromLeft (260);
        auto rightArea = r.removeFromRight (260);
        auto centerArea = r;

        left  .setBounds (leftArea);
        center.setBounds (centerArea);
        right .setBounds (rightArea);
    }

private:
    LeftDockComponent      left;
    CenterTimelineComponent center;
    RightDockComponent     right;
};
