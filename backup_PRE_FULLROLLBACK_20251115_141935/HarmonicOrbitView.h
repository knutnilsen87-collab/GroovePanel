#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Theme.h"

class HarmonicOrbitView : public juce::Component
{
public:
    HarmonicOrbitView() = default;

    void paint (juce::Graphics& g) override
    {
        using namespace EchoGrooveTheme::Colours;

        auto r = getLocalBounds().toFloat();
        g.setColour (background);
        g.fillAll ();

        auto centre = r.getCentre();
        float radiusOuter = juce::jmin (r.getWidth(), r.getHeight()) * 0.4f;
        float radiusInner = radiusOuter * 0.35f;

        // tonic-sirkel
        g.setColour (accentPrimary);
        g.fillEllipse (centre.x - radiusInner * 0.5f,
                       centre.y - radiusInner * 0.5f,
                       radiusInner, radiusInner);

        g.setColour (textMain);
        g.setFont (juce::Font (18.0f, juce::Font::bold));
        g.drawFittedText ("Tonic",
                          juce::Rectangle<int> ((int)(centre.x - 60), (int)(centre.y - 12), 120, 24),
                          juce::Justification::centred, 1);

        // chord-noder på ring
        int chordCount = 8;
        for (int i = 0; i < chordCount; ++i)
        {
            float angle = juce::MathConstants<float>::twoPi * (float) i / (float) chordCount - juce::MathConstants<float>::halfPi;
            float x = centre.x + std::cos (angle) * radiusOuter;
            float y = centre.y + std::sin (angle) * radiusOuter;

            juce::Rectangle<float> node (x - 18.0f, y - 12.0f, 36.0f, 24.0f);
            g.setColour (accentSecondary.withAlpha (0.8f));
            g.fillRoundedRectangle (node, 6.0f);

            g.setColour (textMain);
            g.setFont (12.0f);
            juce::String label = "Chord " + juce::String (i + 1);
            g.drawFittedText (label, node.toNearestInt(), juce::Justification::centred, 1);
        }
    }

    void resized() override {}
};
